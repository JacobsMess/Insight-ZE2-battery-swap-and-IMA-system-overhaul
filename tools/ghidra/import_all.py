#!/usr/bin/env python3
"""Decrypt every stock RWD and build one analysed Ghidra project from them.

    python3 tools/ghidra/import_all.py                 # all of firmware/stock-rwd
    python3 tools/ghidra/import_all.py --only 3150     # just the files with 3150 in the name

Needs Ghidra 12.2 and the JDK it already runs on. Each file is analysed in its own Ghidra process and
kept as a .gzf, so a stopped run carries on where it left off. Programs already in the project are never
overwritten.
"""
from __future__ import annotations

import argparse
import hashlib
import io
import os
import shutil
import subprocess
import sys
import tempfile
import time
import urllib.request
import zipfile
from concurrent.futures import ThreadPoolExecutor, as_completed
from pathlib import Path

HERE = Path(__file__).resolve().parent
REPO = HERE.parents[1]
sys.path.insert(0, str(REPO / "tools" / "pcm-flash"))
import honda_rwd  # noqa: E402

SH, V850, M32R = "SuperH:BE:32:SH-2A", "V850:LE:32:default", "m32r:BE:32:fpu-32176"
CSPEC = {M32R: ("-cspec", "cc32r")}  # arguments in R4-R7, the module's default is R0-R3
# (module, image size) -> chip, Ghidra language. SH-2A is the closest Ghidra has to the SH-2E parts.
CHIPS = {
    ("37805-RBJ", 0xF8000): ("SH7058", SH),
    ("37805-RBJ", 0x1F0000): ("SH72543", SH),
    ("37806-RBJ", 0x78000): ("SH7055", SH),
    ("1K001-RBJ", 0x6C000): ("V850E_PG2", V850),
    ("1K101-RBJ", 0x50000): ("M32176", M32R),
}
M32R_URL = ("https://github.com/flaviotoribio/ghidra-m32r-fpu/releases/download/v1.1.0/"
            "ghidra_12.2_PUBLIC_m32r-fpu-1.1.0.zip")
M32R_SHA256 = "8a3eac9bfad6bbaf1e82e3ea3b44ac896dc6a1877ad5f0c935dc376ba7664f8e"
HEAP_GB = 3


def find_ghidra(arg: str | None) -> Path:
    places = [arg] if arg else [os.environ.get("GHIDRA_INSTALL_DIR"),
                                *sorted(Path.home().glob("opt/ghidra_*_PUBLIC"), reverse=True),
                                *sorted(Path("/opt").glob("ghidra_*_PUBLIC"), reverse=True)]
    for p in filter(None, places):
        p = Path(p).expanduser().resolve()
        if (p / "support" / "analyzeHeadless").is_file():
            return p
    sys.exit("Ghidra not found: pass --ghidra /path/to/ghidra_12.2_PUBLIC")


def install_m32r(ghidra: Path) -> None:
    props = dict(line.split("=", 1) for line in
                 (ghidra / "Ghidra" / "application.properties").read_text().splitlines() if "=" in line)
    version = props["application.version"]
    config = Path(os.environ.get("XDG_CONFIG_HOME") or Path.home() / ".config")
    ext = config / "ghidra" / f"ghidra_{version}_{props['application.release.name']}" / "Extensions"
    if (ext / "m32r-fpu").is_dir() or (ghidra / "Ghidra" / "Extensions" / "m32r-fpu").is_dir():
        return
    if version != "12.2":
        sys.exit(f"The M32R plugin release is for Ghidra 12.2, this is {version}. Install the plugin by hand, "
                 "or leave the battery ECU files out with --rwd.")
    print("Installing the M32R plugin for the battery ECU files")
    data = urllib.request.urlopen(M32R_URL, timeout=60).read()
    if hashlib.sha256(data).hexdigest() != M32R_SHA256:
        sys.exit("M32R plugin download does not match the tested version, stopping")
    ext.mkdir(parents=True, exist_ok=True)
    zipfile.ZipFile(io.BytesIO(data)).extractall(ext)


def default_jobs() -> int:
    ram_gb = os.sysconf("SC_PAGE_SIZE") * os.sysconf("SC_PHYS_PAGES") / 2**30
    return max(1, min((os.cpu_count() or 2) // 2, int((ram_gb - 2) // HEAP_GB)))


def headless(ghidra: Path, *args, log: Path) -> str:
    env = {**os.environ, "GHIDRA_HEADLESS_MAXMEM": f"{HEAP_GB}G"}
    with log.open("w") as f:
        subprocess.run([str(ghidra / "support" / "analyzeHeadless"), *map(str, args)],
                       stdin=subprocess.DEVNULL, stdout=f, stderr=subprocess.STDOUT, env=env)
    return log.read_text(errors="replace")


def analyse(ghidra: Path, rwd: Path, gzf: Path, log: Path) -> str:
    """Decrypt, import and analyse one RWD into gzf. Returns a one-line summary."""
    r = honda_rwd.load(rwd)
    if sum(r.image) & 0xFF:
        raise RuntimeError("decrypted image has a bad byte sum")
    chip, language = CHIPS[r.module, len(r.image)]
    gzf.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(prefix="ghidra-rwd-") as tmp:
        image, packed = Path(tmp) / gzf.stem, Path(tmp) / "out.gzf"
        image.write_bytes(r.image)
        text = headless(
            ghidra, tmp, "tmp", "-import", image, "-processor", language, *CSPEC.get(language, ()),
            "-loader", "BinaryLoader", "-loader-baseAddr", hex(r.start), "-scriptPath", HERE,
            "-preScript", "HondaFirmware.java", "setup", chip,
            "-postScript", "HondaFirmware.java", "finish", chip, packed, log=log)
        result = [line for line in text.splitlines() if "RESULT" in line]
        if not packed.is_file() or not result:
            raise RuntimeError(f"Ghidra failed, see {log}")
        shutil.move(packed, gzf)
    return f"{chip}, {result[-1].split('RESULT ')[1].split()[0]}"


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--rwd", type=Path, default=REPO / "firmware" / "stock-rwd", help="folder with RWD files")
    ap.add_argument("--only", default="", help="only files with this text in the name")
    ap.add_argument("--out", type=Path, default=Path.home() / "ghidra-insight", help="project and work folder")
    ap.add_argument("--ghidra", help="Ghidra folder (default: ~/opt/ghidra_*_PUBLIC)")
    ap.add_argument("--jobs", type=int, default=default_jobs(), help="files at once (default %(default)s)")
    a = ap.parse_args()

    a.rwd = a.rwd.resolve()
    files = sorted(p for p in a.rwd.rglob("*") if p.suffix.lower() == ".rwd" and a.only in p.name)
    if not files:
        sys.exit(f"No RWD files in {a.rwd}. Run git pull first?")
    ghidra = find_ghidra(a.ghidra)
    install_m32r(ghidra)
    out = a.out.expanduser().resolve()
    gzfs, logs = out / "gzf", out / "logs"
    logs.mkdir(parents=True, exist_ok=True)

    target = {f: gzfs / f.relative_to(a.rwd).parent / f"{f.stem.removesuffix('-M1')}.gzf" for f in files}
    todo = [f for f in files if not target[f].is_file()]
    print(f"{len(files)} files, {len(files) - len(todo)} already analysed, {a.jobs} at once")
    failed, begin = [], time.time()
    with ThreadPoolExecutor(a.jobs) as pool:
        runs = {pool.submit(analyse, ghidra, f, target[f], logs / f"{f.stem}.log"): f for f in todo}
        for n, run in enumerate(as_completed(runs), 1):
            try:
                note = run.result()
            except Exception as e:
                failed.append(runs[run].name)
                note = f"FAILED: {e}"
            print(f"[{n}/{len(todo)}, {(time.time() - begin) / 60:.0f} min] {runs[run].stem}: {note}", flush=True)

    print("Adding to the project")
    text = headless(ghidra, out, "Honda_Insight", "-import", gzfs, "-recursive", "-noanalysis",
                    log=logs / "project.log")
    if "LockException" in text or "Unable to lock project" in text:
        sys.exit("The project is open in Ghidra. Close it and run this again; the analysis is kept.")
    have = text.count("Save succeeded for: /gzf/") + text.count("Found conflicting program file in project: /gzf/")
    want = len(list(gzfs.rglob("*.gzf")))
    if have != want:
        sys.exit(f"Only {have} of {want} programs are in the project, see {logs / 'project.log'}")
    print(f"{have} programs in the project. Open {out / 'Honda_Insight.gpr'} in Ghidra")
    if failed:
        print("Failed, run again to retry:", ", ".join(failed))
    return bool(failed)


if __name__ == "__main__":
    sys.exit(main())
