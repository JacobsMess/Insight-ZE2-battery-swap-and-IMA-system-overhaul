#!/usr/bin/env python3
"""Label what we know in the PCM, CVT, motor ECU and battery ECU programs, then write their decompiled C.

    python3 tools/ghidra/export_c.py            # needs the project made by import_all.py, closed in Ghidra

The names and notes come from labels/<program>.tsv and are saved in the project too. Names typed by hand in
Ghidra are kept. Output: ~/ghidra-insight/c-export, see its README.md.
"""
from __future__ import annotations

import argparse
import re
import struct
import sys
import tempfile
from collections import namedtuple
from pathlib import Path

from import_all import HERE, REPO, find_ghidra, headless, honda_rwd

Target = namedtuple("Target", "about cal_start cal_end order")
TARGETS = {
    "37805-RBJ-3150": Target("engine ECU (PCM), SH7058, big-endian", 0x9A00, 0x24500, ">"),
    "37806-RBJ-3150": Target("CVT gearbox ECU, SH7055, big-endian", 0x96A0, 0x1C890, ">"),
    "1K001-RBJ-J040": Target("motor ECU (MCM / DMCM), V850E, little-endian", 0x106D0, 0x264F8, "<"),
    "1K101-RBJ-J060": Target("battery ECU (MCM / BECM), M32R, big-endian", 0x100E0, 0x15520, ">"),
}
# Map type codes. 0x67 (32 bit) was only seen twice and is inferred.
CODES = {0x01: "u8", 0x65: "s8", 0x06: "s8", 0x02: "u16", 0x66: "s16", 0x67: "s32"}
PADS = (0, 0xFF)  # the battery ECU fills with FF
FORMAT = {"u8": "B", "s8": "b", "u16": "H", "s16": "h", "u32": "I", "s32": "i"}
C_TYPE = {"u8": "uint8_t", "s8": "int8_t", "u16": "uint16_t", "s16": "int16_t", "u32": "uint32_t",
          "s32": "int32_t"}

HEADER = """#include <stdbool.h>
#include <stdint.h>
typedef uint8_t byte, undefined, undefined1;
typedef uint16_t ushort, undefined2;
typedef uint32_t uint, undefined4;
typedef uint64_t ulonglong, undefined8;
typedef int64_t longlong;
typedef int8_t sbyte;
typedef void code();
/* Look-up tables. The data and axis values are in the _calibration.c file. */
typedef struct { byte nx, type_x, type_y, pad; void *x, *y; } map1d;
typedef struct { byte nx, type_x, ny, type_y, type_z, pad[3]; void *x, *y, *z; } map2d;
/* Ghidra helpers: CONCATab(hi, lo) joins an a-byte and a b-byte value. */
#define CONCAT11(h, l) ((ushort)((byte)(h) << 8 | (byte)(l)))
#define CONCAT12(h, l) ((uint)(byte)(h) << 16 | (ushort)(l))
#define CONCAT21(h, l) ((uint)(ushort)(h) << 8 | (byte)(l))
#define CONCAT22(h, l) ((uint)(ushort)(h) << 16 | (ushort)(l))
#define CONCAT44(h, l) ((ulonglong)(uint)(h) << 32 | (uint)(l))
"""


class Image:
    def __init__(self, rwd: Path, target: Target):
        r = honda_rwd.load(rwd)
        self.data, self.base, self.t = bytes(r.image), r.start, target

    def read(self, addr: int, kind: str, n: int = 1) -> tuple:
        return struct.unpack_from(f"{self.t.order}{n}{FORMAT[kind]}", self.data, addr - self.base)

    def maps(self) -> dict[int, dict]:
        """Every table descriptor in the calibration: address -> its axes and values."""
        def array(ptr, code, n):
            kind = CODES[code]
            size = struct.calcsize(FORMAT[kind])
            inside = self.t.cal_start <= ptr and ptr + n * size <= self.t.cal_end
            return (kind, ptr, self.read(ptr, kind, n)) if inside and ptr % min(size, 2) == 0 else None

        found, step = {}, 4 if self.t.order == ">" else 2
        for a in range(self.t.cal_start, self.t.cal_end - 20, step):
            nx, tx, b2, b3, tz, p1, p2, p3 = self.read(a, "u8", 8)
            if not 2 <= nx <= 60 or tx not in CODES:
                continue
            if 2 <= b2 <= 60 and b3 in CODES and tz in CODES and p1 == p2 == p3 in PADS:
                px, py, pz = self.read(a + 8, "u32", 3)
                parts = {"x": array(px, tx, nx), "y": array(py, b3, b2), "z": array(pz, tz, nx * b2)}
            elif b2 in CODES and b3 in PADS:
                px, py = self.read(a + 4, "u32", 2)
                parts = {"x": array(px, tx, nx), "y": array(py, b2, nx)}
            else:
                continue
            axes = [parts["x"], parts["y"]] if "z" in parts else [parts["x"]]
            if all(parts.values()) and all(list(v[2]) == sorted(v[2]) for v in axes):
                found[a] = {"nx": nx, "ny": b2 if "z" in parts else 0, **parts}
        return found


def rows(path: Path) -> list[list[str]]:
    return [(line.split("\t") + [""])[:max(5, line.count("\t") + 1)] for line in path.read_text().splitlines() if line and not line.startswith("#")]


def check(labels: list[list[str]], image: Image, maps: dict) -> None:
    """Stop if a label's expected value (note starting with =) or map isn't what the image holds."""
    for addr, kind, name, _, note in labels:
        a, m = int(addr, 16), re.match(r"=(-?\d+(?:,-?\d+)*)", note)
        if m:
            want = tuple(map(int, m[1].split(",")))
            if image.read(a, kind.split("[")[0], len(want)) != want:
                sys.exit(f"{name} at {addr}: the image doesn't hold {m[1]}, wrong firmware version?")
        if kind.startswith("map") and kind[-1] != "]" and a not in maps:
            sys.exit(f"{name} at {addr}: no map there")


def numbers(values, width=16) -> str:
    if len(values) <= width:
        return "{ " + ", ".join(map(str, values)) + " }"
    return "{\n" + "".join("    " + ", ".join(map(str, values[i:i + width])) + ",\n"
                           for i in range(0, len(values), width)) + "}"


def calibration_c(image: Image, maps: dict, names: dict, scalars: list, labels: list) -> str:
    out = ["/* Tables. 1-D: y[i] at x[i]. 2-D: z[iy][ix] at x[ix], y[iy]. The code interpolates between points. */\n"]
    noted = {int(r[0], 16): r for r in labels}
    for a, m in maps.items():
        name = names.get(a, f"map{2 if m['ny'] else 1}d_{a:05x}")
        used = "" if a in names else " (no direct reference found in the code)"
        r = noted.get(a)
        note = f" [{'verified' if r[3] == 'V' else 'inferred'}] {r[4]}" if r else ""
        out.append(f"/* {name} at 0x{a:05x}{used}{note} */")
        for part in "xyz" if m["ny"] else "xy":
            kind, ptr, v = m[part]
            if part == "z":
                body = "{\n" + "".join("    " + numbers(v[i:i + m["nx"]], 99) + f", /* y = {y} */\n"
                                       for i, y in zip(range(0, len(v), m["nx"]), m["y"][2])) + "}"
                size = f"[{m['ny']}][{m['nx']}]"
            else:
                body, size = numbers(v, 99), f"[{len(v)}]"
            out.append(f"const {C_TYPE[kind]} {name}_{part}{size} = {body}; /* 0x{ptr:05x} */")
        out.append("")
    out.append("\n/* Single values and plain arrays the code reads directly. */\n")
    arrays = {int(r[0], 16): (r[1], names[int(r[0], 16)]) for r in labels
              if "[" in r[1] and not r[1].startswith("ptr") and image.t.cal_start <= int(r[0], 16) < image.t.cal_end}
    single = {int(a, 16): (kind, name) for a, kind, name, *_ in scalars if int(a, 16) not in maps}
    for a, (kind, name) in sorted({**single, **arrays}.items()):
        base, n = (kind.rstrip("]").split("[") + ["1"])[:2]
        r = noted.get(a)
        note = ""
        if r:
            text = re.sub(r"^=[-\d,]+ ?", "", r[4])
            note = f" [{'verified' if r[3] == 'V' else 'inferred'}] {text}".rstrip()
        if int(n) > 1000:
            out.append(f"extern const {C_TYPE[base]} {name}[{n}]; /* 0x{a:05x}{note} */")
            continue
        v = image.read(a, base, int(n))
        out.append(f"const {C_TYPE[base]} {name}{f'[{n}]' if '[' in kind else ''} = "
                   f"{numbers(v) if '[' in kind else v[0]}; /* 0x{a:05x}{note} */")
    return "\n".join(out) + "\n"


def c_declaration(kind: str, name: str) -> str:
    base, _, size = kind.partition("[")
    base = base.replace("pointer", "void *").strip()
    if not re.fullmatch(r"(u?short|u?int|s?byte|undefined[1248]?|map[12]d|void \*|float|double|u?longlong)", base):
        base = "undefined"
    return f"extern {base} {name}{'[' + size if size else ''};"


def assemble(raw: Path, title: str, only_labelled: bool) -> str:
    info = {r[0]: r for r in rows(raw / "functions.tsv")}
    bodies = dict(b.split("\n", 1) for b in (raw / "functions.c").read_text().split("//@@ ")[1:])
    if only_labelled:
        bodies = {a: b for a, b in bodies.items() if not info[a][1].startswith(("FUN_", "thunk_"))}
    used = set(re.findall(r"[A-Za-z_]\w*", "\n".join(bodies.values())))
    out = [f"/* {title} */", HEADER, "/* Globals. RAM unless the name starts with cal_, map or table_. */"]
    known = set()
    for r in rows(raw / "globals.tsv"):
        addr, name, kind, note = (r + [""])[:4]
        if name in used and name not in known:
            known.add(name)
            note = re.sub(r"\] =[-\d,]+ ?", "] ", note).strip()
            out.append(f"{c_declaration(kind, name)} /* 0x{addr}{' ' + note if note else ''} */")
    functions = {r[1] for r in info.values()}
    out += [f"extern undefined {n};" for n in sorted(used - known - functions)
            if re.match(r"(_?DAT_|_?[A-Z]\w*_[0-9a-f]{8}$|[a-z]+Ram[0-9a-f]{8})", n)]
    out.append("\n/* Functions */")
    out += [r[3] or f"undefined {r[1]}();" for r in info.values() if r[1] in used]
    for a, body in bodies.items():
        callers = info[a][4].split(",") if info[a][4] else []
        more = f" and {len(callers) - 12} more" if len(callers) > 12 else ""
        out.append(f"\n/* ---- {info[a][1]} at 0x{a}, called by: {', '.join(callers[:12]) or 'nothing found'}{more} */")
        out.append(body.rstrip())
    return "\n".join(out) + "\n"


def export(name: str, t: Target, ghidra: Path, project: Path, rwds: Path, out: Path) -> str:
    rwd = next((p for p in rwds.rglob("*") if p.name.lower() == f"{name}-M1.rwd".lower()), None)
    gzf = next((project / "gzf").rglob(f"{name}.gzf"), None)
    if not rwd or not gzf:
        sys.exit(f"{name} isn't there yet, run import_all.py first")
    image = Image(rwd, t)
    maps, labels = image.maps(), rows(HERE / "labels" / f"{name}.tsv")
    check(labels, image, maps)
    done = {int(r[0], 16) for r in labels}
    with tempfile.TemporaryDirectory(prefix="ghidra-c-") as tmp:
        raw = Path(tmp)
        auto = [f"{a:x}\tmap{2 if m['ny'] else 1}d\tmap{2 if m['ny'] else 1}d_{a:05x}\tA\t"
                for a, m in maps.items() if a not in done]
        (raw / "labels.tsv").write_text("\n".join(["\t".join(r) for r in labels] + auto) + "\n")
        log = project / "logs" / f"{name}-c.log"
        log.parent.mkdir(exist_ok=True)
        folder = gzf.parent.relative_to(project).as_posix()
        text = headless(ghidra, project, f"Honda_Insight/{folder}", "-process", name, "-noanalysis",
                        "-scriptPath", HERE, "-postScript", "HondaExport.java", raw / "labels.tsv",
                        hex(t.cal_start), hex(t.cal_end), raw, log=log)
        if "LockException" in text or "Unable to lock project" in text:
            sys.exit("The project is open in Ghidra. Close it and run this again.")
        result = re.search(r"RESULT (.*?)(?: \(|$)", text, re.M)
        if not result:
            sys.exit(f"Ghidra failed, see {log}")
        for f in raw.glob("*.[ct]*"):
            f.write_text(f.read_text().replace("_ram_", "_"))
        names = {int(r[0], 16): r[1] for r in rows(raw / "globals.tsv")}
        code = (raw / "functions.c").read_text()
        for kind, addr in sorted(set(re.findall(r"\((map[12]d) \*\)0x([0-9a-f]+)", code))):  # maps Ghidra has no reference to
            if (at := int(addr, 16)) in maps and at not in names:
                names[at] = f"{kind}_{at:05x}"
                code = re.sub(rf"\({kind} \*\)0x{addr}\b", f"&{names[at]}", code)
                with (raw / "globals.tsv").open("a") as f:
                    f.write(f"{addr}\t{names[at]}\t{kind}\t\n")
        (raw / "functions.c").write_text(code)
        title = f"{name}, {t.about}"
        (out / f"{name}.c").write_text(assemble(raw, f"{title}: all functions", False))
        (out / f"{name}_key.c").write_text(assemble(raw, f"{title}: only the functions we have identified", True))
        (out / f"{name}_calibration.c").write_text(
            f"/* {title}: calibration values */\n#include <stdint.h>\n\n"
            + calibration_c(image, maps, names, rows(raw / "scalars.tsv"), labels))
    return result[1]


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--project", type=Path, default=Path.home() / "ghidra-insight", help="import_all.py's --out")
    ap.add_argument("--rwd", type=Path, default=REPO / "firmware" / "stock-rwd", help="folder with RWD files")
    ap.add_argument("--ghidra", help="Ghidra folder (default: ~/opt/ghidra_*_PUBLIC)")
    a = ap.parse_args()
    project = a.project.expanduser().resolve()
    out = project / "c-export"
    out.mkdir(parents=True, exist_ok=True)
    for name, t in TARGETS.items():
        print(f"{name}: {export(name, t, find_ghidra(a.ghidra), project, a.rwd.resolve(), out)}", flush=True)
    (out / "README.md").write_text((HERE / "c-export-readme.md").read_text())
    print(f"C is in {out}")


if __name__ == "__main__":
    main()
