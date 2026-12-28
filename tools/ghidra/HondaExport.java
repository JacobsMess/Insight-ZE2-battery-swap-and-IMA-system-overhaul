// Applies a label file to a Honda RBJ program and writes its decompiled C.
// Run by export_c.py: postScript <labels.tsv> <cal start> <cal end> <out folder>.
//@category Honda
import java.io.*;
import java.nio.file.*;
import java.util.*;
import java.util.concurrent.*;

import ghidra.app.decompiler.*;
import ghidra.app.cmd.function.ApplyFunctionSignatureCmd;
import ghidra.app.script.GhidraScript;
import ghidra.app.util.parser.FunctionSignatureParser;
import ghidra.program.database.SpecExtension;
import ghidra.program.model.address.*;
import ghidra.program.model.data.*;
import ghidra.program.model.lang.CompilerSpecID;
import ghidra.program.model.listing.*;
import ghidra.program.model.mem.MemoryBlock;
import ghidra.program.model.symbol.*;

public class HondaExport extends GhidraScript {

	private static final CategoryPath TYPES = new CategoryPath("/Honda");

	// The SH compiler's divide and shift helpers take their operands in r1 and r0, which the normal
	// calling convention doesn't know, so describe what each one does and show it as an operator.
	private static final Map<String, String> HELPERS = Map.of(
		"div_s32", "r0 = r1 s/ r0;", "div_u32", "r0 = r1 / r0;",
		"mod_s32", "r0 = r1 s% r0;", "mod_u32", "r0 = r1 % r0;",
		"div_s16", "a:2 = r1:2; b:2 = r0:2; r0 = sext(a s/ b);",
		"shl_u32", "r0 = r0 << r1;", "shr_u32", "r0 = r0 >> r1;", "sar_s32", "r0 = r0 s>> r1;");

	private Address calStart;
	private Address calEnd; // exclusive

	@Override
	public void run() throws Exception {
		String[] args = getScriptArgs();
		calStart = toAddr(args[1]);
		calEnd = toAddr(args[2]);
		File out = new File(args[3]);
		useCc32r();
		prepareCalibration();
		label(Files.readAllLines(Path.of(args[0])));
		typeCalibrationScalars(new File(out, "scalars.tsv"));
		end(true); // the decompiler threads read the committed program
		start();
		decompile(out);
	}

	// Honda built the battery ECU with a compiler that passes arguments in R4 to R7. Projects made before
	// import_all.py chose it have the M32R module's default (R0 to R3), which loses every argument.
	private void useCc32r() throws Exception {
		CompilerSpecID cc32r = new CompilerSpecID("cc32r");
		if (currentProgram.getLanguageID().toString().startsWith("m32r:") &&
			!currentProgram.getCompilerSpec().getCompilerSpecID().equals(cc32r)) {
			currentProgram.setLanguage(currentProgram.getLanguage(), cc32r, false, monitor);
		}
	}

	// Calibration is data: undo code found there, and make it writable so that the C names each
	// calibration address instead of showing its value as a bare number.
	private void prepareCalibration() throws Exception {
		MemoryBlock b = getMemoryBlock(calStart);
		if (!b.getStart().equals(calStart)) {
			currentProgram.getMemory().split(b, calStart);
			b = getMemoryBlock(calStart);
		}
		if (b.contains(calEnd)) {
			currentProgram.getMemory().split(b, calEnd);
			getMemoryBlock(calEnd).setName("code");
			b = getMemoryBlock(calStart);
		}
		b.setName("calibration");
		b.setPermissions(true, true, false);
		AddressSet cal = new AddressSet(calStart, calEnd.subtract(1));
		FunctionManager fm = currentProgram.getFunctionManager();
		List<Address> bogus = new ArrayList<>();
		fm.getFunctions(cal, true).forEach(f -> bogus.add(f.getEntryPoint()));
		bogus.forEach(fm::removeFunction);
		InstructionIterator it = currentProgram.getListing().getInstructions(cal, true);
		if (it.hasNext()) {
			clearListing(cal);
			currentProgram.getBookmarkManager().removeBookmarks(cal, monitor);
		}
	}

	private void label(List<String> lines) throws Exception {
		map(1);
		map(2);
		for (String line : lines) {
			if (line.startsWith("#") || line.isBlank()) {
				continue;
			}
			String[] f = line.split("\t", -1);
			Address a = toAddr(Long.parseLong(f[0], 16));
			String note = (f[3].equals("V") ? "[verified] " : f[3].equals("I") ? "[inferred] " : "") +
				(f.length > 4 ? f[4] : "");
			if (f[1].equals("note")) {
				setPreComment(a, note);
				continue;
			}
			String name = f[3].equals("I") ? f[2] + "_inf" : f[2];
			if (f[1].startsWith("func") || f[1].equals("helper")) {
				Function fn = getFunctionAt(a);
				if (fn == null) {
					throw new IllegalStateException("no function at " + a + " for " + name);
				}
				if (mayRename(fn.getSymbol(), name)) {
					fn.setName(name, SourceType.USER_DEFINED);
				}
				fn.setComment(note);
				if (f[1].equals("helper")) {
					addHelper(fn, f[2]);
				}
				else if (f[1].startsWith("func:")) { // func:int(map1d *map, int x)
					String signature = f[1].substring(5).replaceFirst("\\(", " " + fn.getName() + "(");
					new ApplyFunctionSignatureCmd(a,
						new FunctionSignatureParser(currentProgram.getDataTypeManager(), null).parse(null, signature),
						SourceType.USER_DEFINED).applyTo(currentProgram, monitor);
				}
				continue;
			}
			if (f[3].equals("A") && !currentProgram.getReferenceManager().hasReferencesTo(a)) {
				continue; // found by its shape only
			}
			DataType type = type(f[1]);
			clearListing(a, a.add(type.getLength() - 1));
			createData(a, type);
			Symbol s = getSymbolAt(a);
			if (s == null || mayRename(s, name)) {
				createLabel(a, name, true, SourceType.USER_DEFINED);
			}
			setEOLComment(a, note);
		}
	}

	private void addHelper(Function fn, String name) throws Exception {
		// sar7 to sar13 are shifts by a fixed count
		String body = HELPERS.containsKey(name) ? HELPERS.get(name) : "r0 = r0 s>> " + name.substring(3) + ";";
		new SpecExtension(currentProgram).addReplaceCompilerSpecExtension("<callfixup name=\"" + name +
			"\"><pcode><body><![CDATA[" + body + "]]></body></pcode></callfixup>", monitor);
		fn.setCallFixup(name);
	}

	// Never replace a name somebody typed in Ghidra.
	private boolean mayRename(Symbol s, String name) {
		return s.getSource() != SourceType.USER_DEFINED && !s.getName().equals(name);
	}

	private DataType type(String t) {
		int bracket = t.indexOf('[');
		if (bracket > 0) {
			int n = Integer.parseInt(t.substring(bracket + 1, t.length() - 1));
			DataType e = type(t.substring(0, bracket));
			return new ArrayDataType(e, n, e.getLength());
		}
		switch (t) {
			case "u8": return ByteDataType.dataType;
			case "s8": return SignedByteDataType.dataType;
			case "u16": return UnsignedShortDataType.dataType;
			case "s16": return ShortDataType.dataType;
			case "u32": return UnsignedIntegerDataType.dataType;
			case "s32": return IntegerDataType.dataType;
			case "ptr": return PointerDataType.dataType;
			case "map1d": return map(1);
			case "map2d": return map(2);
			default: throw new IllegalArgumentException("unknown type " + t);
		}
	}

	private DataType map(int dims) {
		StructureDataType s = new StructureDataType(TYPES, "map" + dims + "d", 0);
		DataType u8 = ByteDataType.dataType;
		DataType p = new PointerDataType(VoidDataType.dataType, 4);
		s.add(u8, "nx", null);
		s.add(u8, "type_x", null);
		if (dims == 2) {
			s.add(u8, "ny", null);
			s.add(u8, "type_y", null);
			s.add(u8, "type_z", null);
			s.add(new ArrayDataType(u8, 3, 1), "pad", null);
		}
		else {
			s.add(u8, dims == 1 ? "type_y" : "ny", null);
			s.add(u8, "pad", null);
		}
		s.add(p, "x", null);
		s.add(p, "y", null);
		if (dims == 2) {
			s.add(p, "z", null);
		}
		return currentProgram.getDataTypeManager().addDataType(s, DataTypeConflictHandler.REPLACE_HANDLER);
	}

	// Gives every calibration word the code reads directly a size and a name, and lists them.
	private void typeCalibrationScalars(File file) throws Exception {
		Listing listing = currentProgram.getListing();
		ReferenceManager refs = currentProgram.getReferenceManager();
		AddressSet cal = new AddressSet(calStart, calEnd.subtract(1));
		try (PrintWriter w = new PrintWriter(file, "UTF-8")) {
			AddressIterator it = refs.getReferenceDestinationIterator(cal, true);
			while (it.hasNext()) {
				Address a = it.next();
				Data d = listing.getDefinedDataContaining(a);
				if (d != null && !(d.getLength() <= 4 && d.getNumComponents() == 0 && d.getAddress().equals(a))) {
					continue; // part of a labelled table
				}
				String t = null;
				for (Reference r : refs.getReferencesTo(a)) {
					Instruction i = getInstructionAt(r.getFromAddress());
					if (i != null && r.getReferenceType().isRead()) {
						t = wider(t, readType(i.getMnemonicString()));
					}
				}
				if (t == null) {
					continue;
				}
				if (d == null || d.getDataType() instanceof Undefined || getSymbolAt(a).getSource() != SourceType.USER_DEFINED) {
					DataType type = type(t);
					if (a.getOffset() % type.getLength() != 0 || a.add(type.getLength() - 1).compareTo(calEnd) >= 0) {
						continue;
					}
					clearListing(a, a.add(type.getLength() - 1));
					createData(a, type);
					createLabel(a, String.format("cal_%05x", a.getOffset()), true, SourceType.ANALYSIS);
				}
				w.printf("%x\t%s\t%s%n", a.getOffset(), t, getSymbolAt(a).getName());
			}
		}
	}

	private static String readType(String mnemonic) {
		String m = mnemonic.toLowerCase().replace("_", "");
		switch (m) {
			case "mov.b": case "ld.b": case "sld.b": case "ldb": return "s8";
			case "ld.bu": case "sld.bu": case "ldub": return "u8";
			case "mov.w": case "ld.h": case "sld.h": case "ldh": return "s16";
			case "ld.hu": case "sld.hu": case "lduh": return "u16";
			case "mov.l": case "ld.w": case "sld.w": case "ld": return "s32";
			default: return null;
		}
	}

	private static String wider(String a, String b) {
		return a == null || b != null && b.substring(1).compareTo(a.substring(1)) > 0 && !(a.equals("s16") && b.endsWith("8")) &&
			!(a.equals("u16") && b.endsWith("8")) && !(a.equals("s32") && b.endsWith("8")) ? b : a;
	}

	// Drops the notices about HELPERS, and the call target where the decompiler took the register
	// holding it for a last argument: f(a, f) is f(a).
	private static String tidy(String c) {
		return c.replaceAll("/\\* WARNING: Function: \\w+ replaced with injection: \\w+ \\*/\\R", "")
				.replaceAll("\\b(\\w+)(\\((?:[^;{}]*?[^;{},\\s])?),?\\s*\\1\\)", "$1$2)").strip();
	}

	private void decompile(File out) throws Exception {
		List<Function> functions = new ArrayList<>();
		currentProgram.getFunctionManager().getFunctions(true).forEach(functions::add);
		int threads = Math.max(1, Math.min(8, Runtime.getRuntime().availableProcessors()));
		ThreadLocal<DecompInterface> decompiler = ThreadLocal.withInitial(() -> {
			DecompInterface d = new DecompInterface();
			DecompileOptions o = new DecompileOptions();
			o.setMaxInstructions(400000);
			d.setOptions(o);
			d.openProgram(currentProgram);
			return d;
		});
		ExecutorService pool = Executors.newFixedThreadPool(threads);
		List<Future<String[]>> results = new ArrayList<>();
		for (Function f : functions) {
			results.add(pool.submit(() -> {
				DecompileResults r = decompiler.get().decompileFunction(f, 180, monitor);
				DecompiledFunction c = r.getDecompiledFunction();
				return c == null ? new String[] { null, r.getErrorMessage() }
						: new String[] { c.getSignature(), c.getC() };
			}));
		}
		int failed = 0;
		try (PrintWriter bodies = new PrintWriter(new File(out, "functions.c"), "UTF-8");
				PrintWriter list = new PrintWriter(new File(out, "functions.tsv"), "UTF-8")) {
			for (int n = 0; n < functions.size(); n++) {
				Function f = functions.get(n);
				String[] c = results.get(n).get();
				long at = f.getEntryPoint().getOffset();
				Set<String> callers = new TreeSet<>();
				for (Function g : f.getCallingFunctions(monitor)) {
					callers.add(g.getName());
				}
				Set<String> callees = new TreeSet<>();
				for (Function g : f.getCalledFunctions(monitor)) {
					callees.add(g.getName());
				}
				list.printf("%x\t%s\t%d\t%s\t%s\t%s%n", at, f.getName(), f.getBody().getNumAddresses(),
					c[0] == null ? "" : c[0], String.join(",", callers), String.join(",", callees));
				bodies.printf("//@@ %x%n", at);
				if (c[0] == null) {
					failed++;
					bodies.printf("/* not decompiled: %s */%n", c[1].trim());
				}
				else {
					bodies.println(tidy(c[1]));
				}
			}
		}
		pool.shutdown();
		// Every named global, for the declarations
		try (PrintWriter w = new PrintWriter(new File(out, "globals.tsv"), "UTF-8")) {
			for (Symbol s : currentProgram.getSymbolTable().getAllSymbols(true)) {
				if (s.getSymbolType() != SymbolType.LABEL || !s.getAddress().isMemoryAddress() || !s.isPrimary()) {
					continue;
				}
				Data d = getDataAt(s.getAddress());
				if (d == null) {
					continue;
				}
				String note = getEOLComment(s.getAddress());
				w.printf("%x\t%s\t%s\t%s%n", s.getAddress().getOffset(), s.getName(),
					d.getDataType().getDisplayName(), note == null ? "" : note);
			}
		}
		println("RESULT functions=" + functions.size() + " failed=" + failed);
	}
}
