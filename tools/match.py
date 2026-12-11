#!/usr/bin/env python3
"""Byte-match one function of our C against RaymanM.exe (VC6 SP5+PP, relocations masked).

  python tools/match.py SYM --addr 0x00401234 --src src/IPT/IPT_Main.c [--flags "-O2 -Gy"] [-q]

Exit 0 EXACT, 1 differs, 2 error. Without -q a differing function prints an aligned
instruction diff (relocated operands masked on both sides).
"""
import argparse
import difflib
import os
import sys
import tempfile

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "lib"))
import core  # noqa: E402



def disasm(code, va, masked):
    out = []
    for ins in core._cs.disasm(code, va):
        off = ins.address - va
        b = bytearray(ins.bytes)
        for k in range(len(b)):
            if off + k in masked:
                b[k] = 0
        text = "%s %s" % (ins.mnemonic, ins.op_str)
        if any(off + k in masked for k in range(ins.size)):
            text = ins.mnemonic + " <reloc>"
        out.append((off, bytes(b).hex(), text))
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("sym")
    ap.add_argument("--addr", required=True)
    ap.add_argument("--src", required=True)
    ap.add_argument("--flags", help="replace the default -O2 -Gy")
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
        fns = core.obj_functions(obj)
    name = a.sym.lstrip("_@").split("@", 1)[0]
    if name not in fns:
        print("symbol %s not in obj (have %d functions)" % (name, len(fns)))
        sys.exit(2)
    code, relocs, _targets = fns[name]
    pe = core.PE(core.RM_EXE)
    diffs = core.masked_diff(code, relocs, pe, va)
    print("%s %08X len=%d relocs=%d diffs=%d -> %s" % (name, va, len(code), len(relocs), diffs,
                                                       "EXACT" if diffs == 0 else "DIFF"))
    if diffs and not a.q:
        masked = {o + k for o in relocs for k in range(4)}
        ours = disasm(code, va, masked)
        theirs = disasm(pe.read(va, len(code) + 32), va, masked)
        theirs = [t for t in theirs if t[0] < len(code)]
        sm = difflib.SequenceMatcher(None, [t[2] for t in ours], [t[2] for t in theirs], autojunk=False)
        for op, i1, i2, j1, j2 in sm.get_opcodes():
            if op == "equal":
                continue
            for t in ours[i1:i2]:
                print("  - %04x %-36s ours" % (t[0], t[2]))
            for t in theirs[j1:j2]:
                print("  + %04x %-36s retail" % (t[0], t[2]))
    sys.exit(0 if diffs == 0 else 1)


if __name__ == "__main__":
    main()
