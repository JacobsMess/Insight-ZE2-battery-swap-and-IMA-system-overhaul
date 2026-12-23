// Sets up a raw Honda RBJ firmware image (memory map, registers, vectors), then finds the functions
// nothing calls directly. Run by import_all.py: preScript "setup <chip>", postScript "finish <chip> <out.gzf>".
//@category Honda
import java.io.File;
import java.util.*;

import ghidra.app.script.GhidraScript;
import ghidra.app.util.PseudoDisassembler;
import ghidra.program.model.address.*;
import ghidra.program.model.data.PointerDataType;
import ghidra.program.model.lang.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.mem.*;
import ghidra.program.model.symbol.SourceType;

public class HondaFirmware extends GhidraScript {

	private static final int MAX_PASSES = 6;
	private static final int NEAR = 0x400;

	private MemoryBlock image;
	private boolean sh;
	private boolean v850;

	@Override
	public void run() throws Exception {
		String[] args = getScriptArgs();
		String chip = args[1];
		sh = chip.startsWith("SH");
		v850 = chip.startsWith("V850");
		image = currentProgram.getMemory().getBlocks()[0];
		for (MemoryBlock b : currentProgram.getMemory().getBlocks()) {
			if (b.isInitialized() && b.getSize() > image.getSize()) {
				image = b;
			}
		}
		if (args[0].equals("setup")) {
			setup(chip);
		}
		else {
			finish(new File(args[2]));
		}
	}

	private void setup(String chip) throws Exception {
		image.setName("flash");
		image.setPermissions(true, false, true);
		switch (chip) {
			case "SH7058":
				ram(0xFFFF0000L, 0xC000);
				io(0xFFFFC000L, 0x4000);
				break;
			case "SH72543":
				ram(0xFFF80000L, 0x20000);
				io(0xFFFC0000L, 0x40000);
				break;
			case "SH7055":
				ram(0xFFFF6000L, 0x8000);
				io(0xFFFFE000L, 0x2000);
				break;
			case "V850E_PG2":
				ram(0x03FF4000L, 0x8000);
				io(0x03FEC000L, 0x4000);  // CAN
				io(0x03FFF000L, 0x1000);
				io(0xFFFFF000L, 0x1000);  // the same registers through sign-extended addresses
				// gp is loaded by the bootloader, which is not in the file. The stack, RAM pointers and
				// gp offsets of the image only fit together with gp = start of RAM.
				Register gp = currentProgram.getRegister("gp");
				currentProgram.getProgramContext().setRegisterValue(image.getStart(), image.getEnd(),
					new RegisterValue(gp, java.math.BigInteger.valueOf(0x03FF4000L)));
				break;
			default: // M32176: the language brings its own RAM and register blocks
		}
		if (sh) {
			seedSuperH();
		}
		else if (v850) {
			seed(image.getStart().add(4), "app_start");
			pointerTable(u32(image.getStart()), "vector");
		}
		else {
			pointerTable(image.getStart().getOffset(), "vector");
		}
	}

	// base+4 -> vector table, base+8 -> application start stub
	private void seedSuperH() throws Exception {
		long table = u32(image.getStart().add(4));
		seed(image.getStart().add(8), "app_start");
		for (int n = 0; n < 256; n++) {
			Address slot = toAddr(table + 4L * n);
			if (n == 1 || n == 3) { // initial stack pointers
				createLabel(slot, "vector_sp_" + n, true);
				continue;
			}
			long target = u32(slot);
			if (target != 0 && !isCode(target)) {
				break;
			}
			if (target != 0) {
				createData(slot, PointerDataType.dataType);
				seed(toAddr(target), String.format("vector_%03d", n));
			}
		}
	}

	private void pointerTable(long table, String prefix) throws Exception {
		for (int n = 0; n < 256; n++) {
			Address slot = toAddr(table + 4L * n);
			if (!isCode(u32(slot))) {
				break;
			}
			createData(slot, PointerDataType.dataType);
			seed(toAddr(u32(slot)), String.format("%s_%03d", prefix, n));
		}
	}

	private void seed(Address a, String name) throws Exception {
		if (getSymbolAt(a) == null) { // several vectors share the default handler: keep the first name
			createLabel(a, name, true, SourceType.ANALYSIS);
		}
		addEntryPoint(a);
		disassemble(a);
		createFunction(a, null);
	}

	private void finish(File out) throws Exception {
		int before = currentProgram.getFunctionManager().getFunctionCount();
		int pass = 0;
		int made;
		while (pass++ < MAX_PASSES && (made = sweep()) > 0) {
			println("pass " + pass + ": " + made + " new functions");
			analyzeChanges(currentProgram);
		}
		long code = 0;
		InstructionIterator it = currentProgram.getListing().getInstructions(new AddressSet(image.getAddressRange()), true);
		while (it.hasNext()) {
			code += it.next().getLength();
		}
		println(String.format("RESULT functions=%d (auto %d) code=%d badinstr=%d",
			currentProgram.getFunctionManager().getFunctionCount(), before, code,
			currentProgram.getBookmarkManager().getBookmarkCount("Error")));
		end(true); // a program cannot be packed while the script's own transaction is open
		out.delete();
		currentProgram.saveToPackedFile(out, monitor);
	}

	// Creates functions at undefined places that a stored pointer or a prologue marks as a start.
	private int sweep() throws Exception {
		TreeSet<Address> starts = new TreeSet<>();
		int step = sh || v850 ? 2 : 4;
		Address last = image.getEnd().subtract(8);
		for (Address a = image.getStart(); a.compareTo(last) < 0; a = a.add(step)) {
			monitor.checkCancelled();
			if (a.getOffset() % 4 == 0 && isCode(u32(a))) {
				Address t = toAddr(u32(a));
				if (isFree(t) && afterReturn(t)) {
					starts.add(t);
				}
			}
			if (isPrologue(a) && isFree(a) && afterReturn(a)) {
				starts.add(a);
			}
		}
		PseudoDisassembler pseudo = new PseudoDisassembler(currentProgram);
		int made = 0;
		for (Address a : starts) {
			if (isFree(a) && pseudo.isValidSubroutine(a, true) && disassemble(a) &&
				createFunction(a, null) != null) {
				made++;
			}
		}
		return made;
	}

	// Undefined and close to known code: calibration tables hold words that look like prologues.
	private boolean isFree(Address a) {
		if (getUndefinedDataAt(a) == null) {
			return false;
		}
		Instruction before = getInstructionBefore(a);
		Instruction after = getInstructionAfter(a);
		return before != null && a.subtract(before.getAddress()) < NEAR ||
			after != null && after.getAddress().subtract(a) < NEAR;
	}

	private boolean isPrologue(Address a) throws Exception {
		int w = getShort(a) & 0xFFFF;
		if (sh) { // mov.l r8..r14,@-r15 | sts.l pr,@-r15
			return (w & 0xFF0F) == 0x2F06 && (w >> 4 & 0xF) >= 8 || w == 0x4F22;
		}
		if (v850) { // prepare
			return (w & 0xFFC0) == 0x0780 && (getShort(a.add(2)) & 0x1F) == 1;
		}
		return false; // the M32R module searches for its own function starts
	}

	// The bytes before a are the end of other code, a constant pool or padding, not a running function.
	private boolean afterReturn(Address a) {
		Instruction prev = getInstructionContaining(a.subtract(1));
		if (prev == null) {
			return true;
		}
		if (prev.isInDelaySlot()) {
			prev = getInstructionBefore(prev);
		}
		return prev != null && !prev.hasFallthrough();
	}

	private boolean isCode(long v) {
		return (v & (sh || v850 ? 1 : 3)) == 0 && image.contains(toAddr(v)) &&
			v >= image.getStart().getOffset() + 0x100;
	}

	private long u32(Address a) throws MemoryAccessException {
		return getInt(a) & 0xFFFFFFFFL;
	}

	private void ram(long start, long size) throws Exception {
		block("ram", start, size, false);
	}

	private void io(long start, long size) throws Exception {
		block("io", start, size, true);
	}

	private void block(String name, long start, long size, boolean isVolatile) throws Exception {
		MemoryBlock b = currentProgram.getMemory().createUninitializedBlock(name, toAddr(start), size, false);
		b.setPermissions(true, true, false);
		b.setVolatile(isVolatile);
	}
}
