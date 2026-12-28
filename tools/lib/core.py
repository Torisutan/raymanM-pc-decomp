"""Shared core: paths, PE reading, x86 normalisation, VC6 compile + reloc-masked compare."""
import collections
import os
import re
import struct
import subprocess
import sys
import zlib

import capstone

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import objfn  # noqa: E402  (copied from the Rayman 2 decomp)

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
# Machine paths live in <repo>/local.json (gitignored; see local.json.example).
_LOCAL = os.path.join(ROOT, "local.json")
LOCAL = __import__("json").load(open(_LOCAL)) if os.path.exists(_LOCAL) else {}
R2 = LOCAL.get("r2_repo", "")  # Rayman 2 decomp checkout: sibling source (index building only)

RM_EXE = os.path.join(ROOT, "retail", "PC", "RaymanM.exe")
RM_INCLUDE = [os.path.join(ROOT, "include")]
RM_DEFS = ["/Dinline=__inline", "/DWIN32", "/D_DLL_COMPILATION_MODE",
           "/DD_USE_LIPSYNC"]  # Rayman M ships lip synchro (tdst3dData.hLipsTable, 0x00447E40)

# RaymanM.exe Rich header: c2 13.00.9044 (VC6 SP5 + Processor Pack), LINK 6.00.8447.
VC6 = LOCAL.get("vc6", "")  # Visual C++ 6.0 SP5 + Processor Pack root (holds VC98/ and Common/)
STLPORT = LOCAL.get("stlport", "")  # STLport 4.1b6 `stlport/` headers: retail's C++ was built with them in front of VC6's
JPEG6B = LOCAL.get("jpeg6b", "")  # IJG JPEG library 6b sources (statically linked): jpeglib.h for src/FIL/Specif/PC_PicJPG.c
NO_EH = {"netgame.cpp", "netgamehostapi.cpp", "netgameshareapi.cpp", "netgamelanapi.cpp"}
VC6_STL = {"netgameshare.cpp", "netgameshareapi.cpp"}  # retail compiled these with the containers of VC6 itself (note N206)
VC6_BIN = [os.path.join(VC6, "VC98", "Bin"), os.path.join(VC6, "Common", "MSDev98", "Bin")]
CC_FLAGS = ["/nologo", "/c"] + os.environ.get("RM_CC_FLAGS", "/O2 /Gy /MD").split()  # see docs/toolchain.md


# ---------------------------------------------------------------- PE
class PE:
    def __init__(self, path):
        self.path = path
        self._imports = None
        self.data = open(path, "rb").read()
        d = self.data
        pe = struct.unpack_from("<I", d, 0x3C)[0]
        nsec = struct.unpack_from("<H", d, pe + 6)[0]
        opt = pe + 24
        self.base = struct.unpack_from("<I", d, opt + 28)[0]
        self.image_size = struct.unpack_from("<I", d, opt + 56)[0]
        so = opt + struct.unpack_from("<H", d, pe + 20)[0]
        self.sections = []
        for i in range(nsec):
            name = d[so + 40 * i:so + 40 * i + 8].rstrip(b"\0").decode("latin1")
            vs, va, rs, ro = struct.unpack_from("<IIII", d, so + 40 * i + 8)
            ch = struct.unpack_from("<I", d, so + 40 * i + 36)[0]
            self.sections.append((name, self.base + va, max(vs, rs), ro, rs, ch))

    def imports(self):
        """{address of the slot in the import table: (dll, name or ordinal)}"""
        if self._imports is None:
            def word(va):
                return struct.unpack("<I", self.read(va, 4))[0]

            def text(va):
                return self.read(va, 512).split(b"\0")[0].decode("latin1")
            found, d = {}, self.base + struct.unpack_from("<I", self.data, struct.unpack_from("<I", self.data, 0x3C)[0] + 0x80)[0]
            while word(d + 12):
                dll, names, slot = text(self.base + word(d + 12)), self.base + (word(d) or word(d + 16)), self.base + word(d + 16)
                while word(names):
                    v = word(names)
                    found[slot] = (dll, v & 0xFFFF if v >> 31 else text(self.base + v + 2))
                    names, slot = names + 4, slot + 4
                d += 20
            self._imports = found
        return self._imports

    def section_of(self, va):
        for s in self.sections:
            if s[1] <= va < s[1] + s[2]:
                return s
        return None

    def is_code(self, va):
        s = self.section_of(va)
        return bool(s and s[5] & 0x20000000)

    def read(self, va, n):
        s = self.section_of(va)
        if not s:
            return b"\0" * n
        off = va - s[1]
        raw = self.data[s[3] + off:s[3] + min(off + n, s[4])] if off < s[4] else b""
        return raw + b"\0" * (n - len(raw))  # .bss tail

    def cstring(self, va):
        b = self.read(va, 96)
        end = b.find(b"\0")
        if end < 4:
            return None
        s = b[:end]
        if all(32 <= c < 127 or c in (9, 10, 13) for c in s):
            return s.decode("latin1")
        return None


# ---------------------------------------------------------------- x86 normalisation
_cs = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
_cs.detail = True
_X86_OP_REG, _X86_OP_IMM, _X86_OP_MEM = 1, 2, 3


def normalise(pe, va, code):
    """Compiler-tolerant view of one function.

    Returns (tokens, features, calls): tokens = mnemonic+operand-kinds per instruction;
    features = set of strings / float constants / large immediates it references;
    calls = direct call targets in call order.
    """
    toks, feats, calls = [], set(), []
    lo, hi = pe.base, pe.base + pe.image_size
    for ins in _cs.disasm(code, va):
        kinds = ""
        for op in ins.operands:
            if op.type == _X86_OP_REG:
                kinds += "r"
            elif op.type == _X86_OP_IMM:
                v = op.imm & 0xFFFFFFFF
                if ins.group(capstone.CS_GRP_CALL):
                    calls.append(v)
                    kinds += "c"
                    continue
                if ins.group(capstone.CS_GRP_JUMP):
                    kinds += "j"
                    continue
                if lo <= v < hi:
                    kinds += "a"
                    _addr_feature(pe, v, 4, feats)
                else:
                    kinds += "i"
                    if 0x100 <= v <= 0xFFFFFF00:
                        feats.add("k:%x" % v)
            elif op.type == _X86_OP_MEM:
                d = op.mem.disp & 0xFFFFFFFF
                if op.mem.base == 0 and op.mem.index == 0 and lo <= d < hi:
                    kinds += "A"
                    _addr_feature(pe, d, op.size, feats)
                elif op.mem.index != 0 and lo <= d < hi:
                    kinds += "T"  # table / array of globals
                else:
                    kinds += "m"
        toks.append(ins.mnemonic + "_" + kinds)
    return toks, feats, calls


def _addr_feature(pe, va, size, feats):
    if pe.is_code(va):
        return
    s = pe.cstring(va)
    if s:
        feats.add("s:" + s[:48])
        return
    if size == 4:
        f = struct.unpack("<f", pe.read(va, 4))[0]
        if f == f and f != 0 and 1e-6 < abs(f) < 1e7:
            feats.add("f:%.6g" % f)
    elif size == 8:
        f = struct.unpack("<d", pe.read(va, 8))[0]
        if f == f and f != 0 and 1e-9 < abs(f) < 1e9:
            feats.add("f:%.6g" % f)


def shingles(tokens, n=3):
    if len(tokens) < n:
        return {zlib.crc32("|".join(tokens).encode())}
    return {zlib.crc32("|".join(tokens[i:i + n]).encode()) for i in range(len(tokens) - n + 1)}


# ---------------------------------------------------------------- VC6 compile + compare
def compile_c(src, outdir, extra=(), include=(), flags=None, stlport=True):
    """Compile `src` with RaymanM's compiler; return (obj_path, stderr+stdout tail) - obj None on error.
    stlport=False: C++ without the STLport headers, for library sources that are not Ubisoft's."""
    os.makedirs(outdir, exist_ok=True)
    env = dict(os.environ)
    env["PATH"] = os.pathsep.join(VC6_BIN + [env.get("PATH", "")])
    cpp = src.lower().endswith(".cpp")
    # not for the files that use other containers: those of VC6 itself (note N206), and the sound library, which is
    # older and has its classes in std (the type names in retail's .data); STLport 4.1's headers redefine std
    own_stl = os.path.basename(src).lower() in VC6_STL or os.path.basename(src).lower().startswith("snd")
    env["INCLUDE"] = ";".join(list(include) + ([STLPORT] if cpp and stlport and STLPORT and not own_stl else []) + [os.path.join(VC6, "VC98", "Include")] + ([JPEG6B] if JPEG6B else []))
    obj = os.path.join(outdir, os.path.splitext(os.path.basename(src))[0] + ".obj")
    # retail's C++ has exception frames, except the files with the C interfaces of the game service (docs/toolchain.md)
    cxx = ["-GX"] if cpp and os.path.basename(src).lower() not in NO_EH else []
    if cpp and os.path.basename(src).startswith("netgame"):
        # the game service library: its templates without _STLP_CALL are __stdcall, and it had a precompiled header
        pch = obj[:-4] + ".pch"
        cxx += ["-Gz", "-GR", "-YX", "-Fp" + pch]
    cmd = [os.path.join(VC6_BIN[0], "CL.EXE")] + (flags or CC_FLAGS) + cxx + list(extra) + ["/Fo" + obj, src]
    p = subprocess.run(cmd, env=env, capture_output=True, text=True, errors="replace")
    if "-YX" in cxx and p.returncode == 0:
        # retail's objects were made with a header file that was there already: the first run creates it, the second
        # one uses it, and the order in which inline functions are compiled differs (56EEA0 is exact only this way)
        os.remove(obj)
        p = subprocess.run(cmd, env=env, capture_output=True, text=True, errors="replace")
    ok = p.returncode == 0 and os.path.exists(obj)
    if "-YX" in cxx and os.path.exists(pch):
        os.remove(pch)
    return (obj if ok else None), p.stdout + p.stderr


def fn_name(sym):
    """Source name of a linker symbol: `_Foo@4` -> Foo, `?bar@CFoo@@QAEXXZ` -> CFoo::bar, `??0CFoo@@..` -> CFoo::CFoo.
    Other C++ symbols (operators, templates, statics of a function) keep their decorated name."""
    if not sym.startswith("?"):
        return sym.lstrip("_@").split("@", 1)[0]
    m = re.match(r"\?(\?[01])?((?:\w+@)+)@", sym)
    if not m:
        return sym
    path = m.group(2).split("@")[:-1][::-1]
    if m.group(1):
        path.append(("~" if m.group(1) == "?1" else "") + path[-1])
    return "::".join(path)


def obj_functions(obj, where=None):
    """{c_name: (code_bytes, reloc_offsets, [(off, target_sym)])} for every defined function, static ones too.
    where, a dict, gets {c_name: COFF symbol}."""
    out = {}
    coff = objfn._read_coff(obj)
    for s in sorted(coff[2], key=lambda s: s["sclass"]):  # external ones (2) own the plain name, static ones are 3
        if s["sclass"] in (2, 3) and s["secnum"] > 0 and s["typ"] == 0x20 and not s["name"].startswith("_$E"):
            try:
                raw, relocs, _sec = objfn.extract(obj, s["name"], coff)
            except (ValueError, StopIteration):
                continue
            name = fn_name(s["name"])
            if name in out:  # overloaded: only the decorated name tells them apart
                name = s["name"]
            end = max([len(raw.rstrip(b"\x90\xcc"))] + [r["off"] + 4 for r in relocs])
            raw = raw[:end]  # drop /Gy alignment padding
            out[name] = (raw, [r["off"] for r in relocs], [(r["off"], r["target"]) for r in relocs])
            if where is not None:
                where[name] = s
    names = {}
    out.update(init_functions(obj, coff, names, out))
    if where is not None:
        where.update({names[s["name"]]: s for s in coff[2] if s["name"] in names})
    return out


def init_functions(obj, coff, names=None, functions=()):
    """The `_$E<n>` helpers VC6 writes for a global that is set up at run time, as in obj_functions.
    <n> changes with every edit of the file, so they are named after the global (a static one also after the file):
    X$init (listed in .CRT$XCU), X$construct, X$atexit (registers the destructor), X$destruct.
    names, a dict, gets {_$E<n>: that name}. functions: the other functions of the object, as obj_functions returns them;
    an empty destructor names no variable, so it takes the static variable of the one function that registers it."""
    _data, sections, symbols = coff
    kinds = {s["name"]: s for s in symbols}
    helpers = {s["name"] for s in symbols if s["sclass"] == 3 and s["secnum"] > 0 and s["name"].startswith("_$E")}

    def load(sym):
        raw, relocs, _sec = objfn.extract(obj, sym, coff)
        end = max([len(raw.rstrip(b"\x90\xcc"))] + [r["off"] + 4 for r in relocs])
        return raw[:end], [r["off"] for r in relocs], [(r["off"], r["target"]) for r in relocs]

    out = {}
    names = {} if names is None else names
    if not helpers:
        return out
    code = {h: load(h) for h in helpers}
    called = {t for c in code.values() for _off, t in c[2] if t in helpers}
    for init in sorted(helpers - called):
        parts = [t for _off, t in code[init][2] if t in helpers]
        if not parts:
            # destroys a static variable of a function, which registers it at run time
            data = [t for _off, t in code[init][2] if t.startswith("?") and "@?" in t and kinds[t]["typ"] != 0x20]
            if not code[init][2]:
                users = [f for f in dict(functions).values() if any(t == init for _off, t in f[2])]
                data = [t for f in users for _off, t in f[2]
                        if t.startswith("?") and not t.startswith(("?$S", "??")) and "@?" in t and kinds[t]["typ"] != 0x20]
                if len(users) != 1:
                    continue
            if len(set(data)) == 1:
                out[data[0] + "$destruct"] = code[init]
                names[init] = data[0] + "$destruct"
            continue
        roles = {init: "init", parts[0]: "construct"}
        for reg in parts[1:]:
            roles[reg] = "atexit"
            roles.update({t: "destruct" for _off, t in code[reg][2] if t in helpers})
        data = [t for _off, t in code[parts[0]][2]
                if kinds[t]["typ"] != 0x20 and "@?" not in t and not t.startswith(("__imp_", "__real@", "_$S", "$SG", "??_"))]
        if not data:
            continue
        var = fn_name(data[-1])
        if kinds[data[-1]]["sclass"] == 3:
            var += "@" + os.path.splitext(os.path.basename(obj))[0]
        for sym, role in roles.items():
            out["%s$%s" % (var, role)] = code[sym]
            names[sym] = "%s$%s" % (var, role)
    return out


def obj_constants(obj):
    """{symbol: bytes} of the pooled float constants (__real@) and string literals (??_C@) an object defines."""
    data, sections, symbols = objfn._read_coff(obj)
    out = {}
    for s in symbols:
        if s["secnum"] > 0 and s["name"].startswith(("__real@", "??_C@")):
            sec = sections[s["secnum"] - 1]
            raw = data[sec["prawdata"]:sec["prawdata"] + sec["rawsize"]] if sec["prawdata"] else bytes(sec["rawsize"])
            out[s["name"]] = raw[s["value"]:]  # no raw data: "" sits in an uninitialised section
    return out


def constant_diffs(code, targets, consts, pe, va):
    """Constants an otherwise EXACT function reads with another value than retail: ['ours: 255.0  retail: 150.0'].
    masked_diff skips their addresses, so a wrong literal would pass without this."""
    def show(raw, sym):
        if sym.startswith("__real@"):
            return repr(struct.unpack("<f" if len(raw) == 4 else "<d", raw)[0])
        return repr(raw.split(b"\0", 1)[0].decode("latin1"))
    out = []
    for off, sym in targets:
        if sym in consts:
            addr = struct.unpack("<I", pe.read(va + off, 4))[0] - struct.unpack_from("<I", code, off)[0]
            theirs = pe.read(addr & 0xFFFFFFFF, len(consts[sym]))
            if theirs != consts[sym]:
                out.append("ours: %s  retail: %s" % (show(consts[sym], sym), show(theirs, sym) if theirs else "-"))
    return out


# imports retail's table lists by number only: WS2_32 as in VC6's WS2_32.LIB, DSOUND as in the DirectX 8 SDK
_WINSOCK = """1 accept 2 bind 3 closesocket 4 connect 5 getpeername 6 getsockname 7 getsockopt 8 htonl 9 htons 10
ioctlsocket 11 inet_addr 12 inet_ntoa 13 listen 14 ntohl 15 ntohs 16 recv 17 recvfrom 18 select 19 send 20
sendto 21 setsockopt 22 shutdown 23 socket 52 gethostbyname 57 gethostname 111 WSAGetLastError 115 WSAStartup 116 WSACleanup 151 __WSAFDIsSet"""
ORDINALS = {("WS2_32.dll", int(n)): f for n, f in zip(_WINSOCK.split()[::2], _WINSOCK.split()[1::2])}
ORDINALS["DSOUND.dll", 11] = "DirectSoundCreate8"


def import_diffs(code, targets, pe, va):
    """DLL functions an otherwise EXACT function calls that are not the ones retail calls: ['ours: timeGetTime  retail: clock'].
    masked_diff skips the slot of the import table, symbol_refs leaves imports to this."""
    out = []
    for off, sym in targets:
        slot = int.from_bytes(pe.read(va + off, 4), "little")
        if not sym.startswith("__imp_"):
            near = (va + off + 4 + slot) & 0xFFFFFFFF
            # call of the linker's jump to an import; nops behind it: a C function of our own (5426A0)
            if off < 1 or code[off - 1] != 0xE8 or not pe.is_code(near) or pe.read(near, 2) != b"\xff\x25" or pe.read(near + 6, 2) == b"\x90\x90":
                continue
            slot = int.from_bytes(pe.read(near + 2, 4), "little")
        ours = full = sym[6:] if sym.startswith("__imp_") else sym
        if not ours.startswith("?"):
            ours = re.sub(r"@\d+$", "", ours[1:] if ours.startswith("_") else ours)
        dll, name = pe.imports().get(slot, ("", "no import"))
        name = ORDINALS.get((dll, name), name)
        if name not in (full, ours, "_" + ours):  # oldnames.lib: stricmp is _stricmp
            out.append("ours: %s  retail: %s" % (ours, name if isinstance(name, str) else "%s #%d" % (dll, name)))
    return out


def label_diffs(coff, func, size, pe, va):
    """Relocations of an otherwise EXACT function that lead to another place than in retail: ['+0x203 ...'].
    masked_diff skips the addresses of jump tables, of the code after a catch and of the exception tables. The labels
    ($L, $T) say where they lead: a label in the function must be at the same offset in retail, and what a label
    outside of it marks (exception tables, unwind code) must have the same content."""
    data, sections, symbols = coff
    by_idx = {s["idx"]: s for s in symbols}
    labels = collections.defaultdict(list)
    for s in symbols:
        if s["secnum"] > 0 and s["name"].startswith("$"):
            labels[s["secnum"]].append(s["value"])
    out, seen = [], {}

    def walk(secnum, start, end, base, path):
        """Compare the bytes [start, end) of a section, which are at address `base` in retail."""
        sec = sections[secnum - 1]
        raw = data[sec["prawdata"] + start:sec["prawdata"] + end]
        theirs, mask = pe.read(base, len(raw)), set()
        for i in range(sec["nreloc"]):
            at, symidx, kind = struct.unpack_from("<IIH", data, sec["preloc"] + 10 * i)
            at -= start
            if not 0 <= at <= len(raw) - 4:
                continue
            mask.update(range(at, at + 4))
            sym = by_idx[symidx]
            if not (sym["secnum"] > 0 and (sym["name"].startswith("$") or sym["secnum"] == func["secnum"])) or len(theirs) < at + 4:
                continue
            to = sym["value"] + struct.unpack_from("<i", raw, at)[0]
            addr = struct.unpack_from("<I", theirs, at)[0]
            if kind == 0x14:  # REL32
                addr = (addr + base + at + 4) & 0xFFFFFFFF
            where = path + "+0x%X" % at
            if sym["secnum"] == func["secnum"]:
                if addr != va + to - func["value"]:
                    out.append("%s leads to +0x%X, retail %s" % (where, to - func["value"], "+0x%X" % (addr - va) if va <= addr < va + 0x10000 else "%08X" % addr))
            elif sym["name"].startswith("$SG"):  # a string literal without pooling
                continue
            elif seen.setdefault((sym["secnum"], to), addr) != addr:
                out.append("%s leads to %08X, before to %08X" % (where, addr, seen[(sym["secnum"], to)]))
            elif (sym["secnum"], to) not in done:
                done.add((sym["secnum"], to))
                last = min([v for v in labels[sym["secnum"]] if v > to] or [sections[sym["secnum"] - 1]["rawsize"]])
                walk(sym["secnum"], to, last, addr, where + ">")
        if secnum != func["secnum"]:
            wrong = [i for i, (a, b) in enumerate(zip(raw, theirs)) if a != b and i not in mask]
            if wrong and raw[wrong[0]:].strip(b"\x90\xcc\0"):
                out.append("%s+0x%X is %s, retail %s" % (path, wrong[0], raw[wrong[0]:][:4].hex(), theirs[wrong[0]:][:4].hex()))

    done = set()
    walk(func["secnum"], func["value"], func["value"] + size, va, "")
    return out


def masked_diff(code, relocs, pe, va):
    """Count differing bytes between obj code (relocation fields masked) and the exe at `va`."""
    exe = pe.read(va, len(code))
    mask = set()
    for off in relocs:
        mask.update(range(off, off + 4))
    return sum(1 for i, (a, b) in enumerate(zip(code, exe)) if i not in mask and a != b)


def _disasm(code, va, masked):
    out = []
    for ins in _cs.disasm(code, va):
        off = ins.address - va
        text = "%s %s" % (ins.mnemonic, ins.op_str)
        if any(off + k in masked for k in range(ins.size)):
            text = ins.mnemonic + " <reloc>"
        out.append((off, text))
    return out


def asm_diff(code, relocs, pe, va):
    """Aligned instruction diff, ours vs the exe at `va`: [(side '-'|'+', offset, text)], relocations masked."""
    import difflib
    masked = {o + k for o in relocs for k in range(4)}
    ours = _disasm(code, va, masked)
    theirs = [t for t in _disasm(pe.read(va, len(code) + 32), va, masked) if t[0] < len(code)]
    sm = difflib.SequenceMatcher(None, [t[1] for t in ours], [t[1] for t in theirs], autojunk=False)
    out = []
    for op, i1, i2, j1, j2 in sm.get_opcodes():
        if op != "equal":
            out += [("-", o, t) for o, t in ours[i1:i2]] + [("+", o, t) for o, t in theirs[j1:j2]]
    return out


def diff_hint(code, relocs, pe, va, n=2):
    """The first differing instructions, one line: 'ours: a | b  retail: c | d'."""
    d = asm_diff(code, relocs, pe, va)
    ours = [t for s, _o, t in d if s == "-"][:n]
    theirs = [t for s, _o, t in d if s == "+"][:n]
    return "ours: %s  retail: %s" % (" | ".join(ours) or "-", " | ".join(theirs) or "-")


# ---------------------------------------------------------------- C body extraction
_DEF = re.compile(r"^[A-Za-z_][\w \t\*\(\),]*?\b(\w+)\s*\([^;]*\)\s*$")


_DEF_BRACE = re.compile(r"^(?!typedef|struct|union|enum|extern)[A-Za-z_][\w \t\*]*?\b(\w+)\s*\([^;{}]*\)\s*\{\s*(?:/\*.*)?$")

_HEAD = r"^(?!typedef|struct\s+\w+\s*\{|union|enum|extern|return|else)[A-Za-z_][\w \t\*]*?\b(\w+)\s*"
_DEF_LINE = re.compile(_HEAD + r"\([^;{}]*\)\s*\{.*\}\s*(?:/\*.*\*/)?\s*$")
_DEF_OPEN = re.compile(_HEAD + r"\([^;{}()]*,\s*(?:/\*.*\*/)?\s*$")


def c_functions(path):
    """Yield (name, start_line, end_line) for top-level function definitions (column-0 braces)."""
    try:
        lines = open(path, encoding="latin1").read().split("\n")
    except OSError:
        return
    i, n = 0, len(lines)
    while i < n:
        if lines[i].startswith("{"):
            # walk back over the (possibly multi-line, possibly K&R) declarator
            j, head = i - 1, ""
            if j >= 0 and re.match(r"#\s*endif", lines[j]):  # `#ifdef X / sig A / #else / sig B / #endif / {`
                k = j - 1
                while k > i - 12 and k > 0 and not re.match(r"#\s*if", lines[k]):
                    k -= 1
                sig = [ln for ln in lines[k + 1:j] if re.match(r"[A-Za-z_][\w \t\*]*\w\s*\(", ln)]
                if re.match(r"#\s*if", lines[k]) and sig:
                    j, head = k - 1, sig[-1]
            plain = not head
            while plain and j >= 0 and j > i - 12 and lines[j].strip() and not lines[j].rstrip().endswith((";", "}")) \
                    and not lines[j].startswith("#") and not lines[j].strip().startswith(("/*", "*", "//")):
                head = lines[j].strip() + " " + head
                j -= 1
            head = re.sub(r"/\*.*?(\*/|$)|//.*", " ", head)
            m = re.search(r"((?:\b\w+::)*~?\b\w+)\s*\(", head)
            k = i + 1  # function bodies close with a column-0 brace (CPA and R2 style)
            while k < n and not lines[k].startswith("}"):
                k += 1
            if m and m.group(1) not in ("if", "while", "for", "switch", "return", "sizeof"):
                yield m.group(1), j + 2, k + 1
            i = k + 1
        elif _DEF_BRACE.match(lines[i]):  # CPA also writes `type name (args){` on one line
            k = i + 1
            while k < n and not lines[k].startswith("}"):
                k += 1
            name = _DEF_BRACE.match(lines[i]).group(1)
            if name not in ("if", "while", "for", "switch", "return", "sizeof") and k < n:
                yield name, i + 1, k + 1
            i = k + 1
        elif _DEF_LINE.match(lines[i]):  # a whole definition on one line
            yield _DEF_LINE.match(lines[i]).group(1), i + 1, i + 1
            i += 1
        elif _DEF_OPEN.match(lines[i]):  # `type name (arg,` ... `arg) {`: the brace ends a continuation line
            j = next((j for j in range(i + 1, min(i + 9, n)) if re.search(r"[;{}]", lines[j])), None)
            k = n
            if j and re.search(r"\)\s*\{\s*$", lines[j]):
                k = next((k for k in range(j + 1, n) if lines[k].startswith("}")), n)
            if k < n:
                yield _DEF_OPEN.match(lines[i]).group(1), i + 1, k + 1
            i = k + 1 if k < n else i + 1
        else:
            i += 1


def read_lines(path, a, b):
    return "\n".join(open(path, encoding="latin1").read().split("\n")[a - 1:b])


# ---------------------------------------------------------------- measurement (one path for every tool)
def static_data(obj):
    """Names of the variables only this object sees: another file may have its own one with the same name."""
    _data, _sections, symbols = objfn._read_coff(obj)
    return {s["name"] for s in symbols if s["sclass"] == 3 and s["secnum"] > 0 and s["typ"] != 0x20}


def symbol_refs(code, targets, pe, va, statics=(), unit=""):
    """[(symbol, retail address)] for the relocations of an EXACT function: what each name it uses resolves to.
    masked_diff skips these fields, so only comparing them between functions shows a wrong callee or global.
    A name in `statics` belongs to one file and gets "@unit"."""
    out = []
    for off, sym in targets:
        if off < 1 or sym.startswith(("$", "_$", ".", "__real", "__imp_", "??_C")):  # numbered per TU, strings
            continue
        if "@?" in sym and code[off - 1] not in (0xE8, 0xE9):  # statics of a function
            continue
        raw, ours = pe.read(va + off, 4), int.from_bytes(code[off:off + 4], "little", signed=True)
        near = va + off + 4 + int.from_bytes(raw, "little", signed=True)
        branch = code[off - 1] in (0xE8, 0xE9) or (off > 1 and code[off - 2] == 0x0F and 0x80 <= code[off - 1] <= 0x8F)
        addr = near if branch and pe.is_code(near) else int.from_bytes(raw, "little") - ours
        out.append((ref_name(sym, statics, unit), addr & 0xFFFFFFFF))
    return out


def ref_name(sym, statics=(), unit=""):
    """The name of a symbol in symbol_refs."""
    # constructors and STLport's function templates keep the decorated name: only it tells overloads apart
    name = sym if sym.startswith("??0") or "@_STL@@Y" in sym or "@std@@Y" in sym else fn_name(sym)
    return name + "@" + unit if sym in statics else name


def measure_tu(src, want, pe=None, defs=(), inc=(), hints=None, refs=None, bodies=None, objects=None):
    """Compile `src` once and byte-check each {name: va} in `want` against RaymanM.exe.

    Returns ({name: (verdict, diffs, length)}, compiler_log). verdict: EXACT | DIFF | NOSYM | CCERR.
    `hints` (a dict) receives diff_hint() for each DIFF, `refs` (a list) (symbol, address, name) of the EXACT ones,
    `bodies` (a dict) {symbol: {(code, relocations)}} of every function in the object, listed or not,
    `objects` (a dict) {src: (coff, {symbol: function}, [(symbol, address, name)] of the EXACT ones)} for initial.check.
    """
    import tempfile
    pe = pe or PE(RM_EXE)
    with tempfile.TemporaryDirectory() as tmp:
        obj, log = compile_c(os.path.abspath(src), tmp, RM_DEFS + list(defs), list(inc) + RM_INCLUDE)
        if not obj:
            return {n: ("CCERR", None, None) for n in want}, log
        syms = {}
        fns, consts, statics = obj_functions(obj, syms), obj_constants(obj), static_data(obj)
        coff = objfn._read_coff(obj)
    unit = os.path.splitext(os.path.basename(src))[0]
    if bodies is not None:
        for sym, f in fns.items():
            bodies.setdefault(ref_name(sym, statics, unit), set()).add((bytes(f[0]), tuple(f[1])))
    out, exact = {}, []
    for name, va in want.items():
        sym = name if name in fns else fn_name(name)
        f = fns.get(sym)
        if not f:
            out[name] = ("NOSYM", None, None)
            continue
        d = masked_diff(f[0], f[1], pe, va)
        wrong = ["constant " + x for x in constant_diffs(f[0], f[2], consts, pe, va)] if d == 0 else []
        if d == 0:
            wrong += ["import " + x for x in import_diffs(f[0], f[2], pe, va)]
            wrong += ["label " + x for x in label_diffs(coff, syms[sym], len(f[0]), pe, va)]
        out[name] = ("EXACT" if d == 0 and not wrong else "DIFF", d + len(wrong), len(f[0]))
        if wrong:
            if hints is not None:
                hints[name] = "; ".join(wrong[:3])
            continue
        if d == 0:
            exact.append((syms[sym]["name"], va, name))
        if d == 0 and refs is not None:
            refs += [(s, a, name) for s, a in symbol_refs(f[0], f[2], pe, va, statics, unit)]
        if d and hints is not None:
            hints[name] = diff_hint(f[0], f[1], pe, va)
    if objects is not None:
        objects[os.path.relpath(src, ROOT).replace("\\", "/")] = (coff, {syms[n]["name"]: f for n, f in fns.items()}, exact)
    return out, log


def first_error(log):
    for ln in log.split("\n"):
        if " error " in ln or "fatal error" in ln:
            return ln.split("\\")[-1].strip()[:200]
    return log.strip().split("\n")[-1][:200]
