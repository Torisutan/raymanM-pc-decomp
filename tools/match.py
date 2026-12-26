#!/usr/bin/env python3
"""Byte-match one function of our C against RaymanM.exe (VC6 SP5+PP, relocations masked).

  python tools/match.py SYM --addr 0x00401234 --src src/IPT/IPT_Main.c [--flags "-O2 -Gy -MD"] [-q]

Exit 0 EXACT, 1 differs, 2 error. Without -q a differing function prints an aligned
instruction diff (relocated operands masked on both sides).
"""
import argparse
import os
import sys
import tempfile

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "lib"))
import core  # noqa: E402



def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("sym")
    ap.add_argument("--addr", required=True)
    ap.add_argument("--src", required=True)
    ap.add_argument("--flags", help="replace the default -O2 -Gy -MD")
    ap.add_argument("-I", dest="inc", action="append", default=[], help="extra include dir")
    ap.add_argument("-D", dest="defs", action="append", default=[], help="extra define")
    ap.add_argument("-q", action="store_true")
    a = ap.parse_args()
    if a.flags:
        core.CC_FLAGS[2:] = a.flags.split()
    va = int(a.addr, 16)
    with tempfile.TemporaryDirectory() as tmp:
        obj, log = core.compile_c(os.path.abspath(a.src), tmp, core.RM_DEFS + ["/D" + d for d in a.defs],
                                  a.inc + core.RM_INCLUDE)
        if not obj:
            print(log.strip())
            sys.exit(2)
        syms = {}
        fns, consts = core.obj_functions(obj, syms), core.obj_constants(obj)
        coff = core.objfn._read_coff(obj)
    name = core.fn_name(a.sym)
    if name not in fns:
        print("symbol %s not in obj (have %d functions)" % (name, len(fns)))
        sys.exit(2)
    code, relocs, targets = fns[name]
    pe = core.PE(core.RM_EXE)
    diffs = core.masked_diff(code, relocs, pe, va)
    wrong = [] if diffs else core.constant_diffs(code, targets, consts, pe, va)
    labels = [] if diffs or wrong else core.label_diffs(coff, syms[name], len(code), pe, va)
    imports = [] if diffs else core.import_diffs(code, targets, pe, va)
    diffs += len(wrong) + len(labels) + len(imports)
    print("%s %08X len=%d relocs=%d diffs=%d -> %s" % (name, va, len(code), len(relocs), diffs,
                                                       "EXACT" if diffs == 0 else "DIFF"))
    for line in wrong:
        print("  constant  " + line)
    for line in imports:
        print("  import  " + line)
    for line in labels:
        print("  label     " + line)
    if diffs and not wrong and not labels and not a.q:
        for side, off, text in core.asm_diff(code, relocs, pe, va):
            print("  %s %04x %-36s %s" % (side, off, text, "ours" if side == "-" else "retail"))
    sys.exit(0 if diffs == 0 else 1)


if __name__ == "__main__":
    main()
