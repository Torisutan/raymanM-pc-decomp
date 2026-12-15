# raymanM-pc-decomp

A decompilation of the PC version of **Rayman M** (released as *Rayman Arena* in North America;
`RaymanM.exe`, MD5 `1798d6f2b4deb04894622f735b9c12b0`). The goal is C source that rebuilds a
**byte-identical** `RaymanM.exe` with the original toolchain (Visual C++ 6.0 SP5 + Processor Pack,
LINK 6.00.8447, `-O2 -Gy`).

## Status

**`RaymanM.exe`**: 5800 game functions (1,097,066 bytes; C++ unwind funclets and import thunks excluded). **543 are byte-exact** (5.56% of the code) and 1 more are written but not yet exact.

| Module | Written | Byte-exact | Exact bytes |
|---|---:|---:|---:|
| GAM | 188 | 187 | 13,167 |
| AI | 133 | 133 | 17,102 |
| MEC | 43 | 43 | 8,932 |
| GLI | 33 | 33 | 2,067 |
| INT | 21 | 21 | 8,223 |
| HIE | 20 | 20 | 1,242 |
| GEO | 18 | 18 | 1,465 |
| SAI | 15 | 15 | 738 |
| SCT | 12 | 12 | 1,452 |
| TMR | 11 | 11 | 2,232 |
| COL | 9 | 9 | 1,368 |
| INO | 8 | 8 | 563 |
| ERM | 6 | 6 | 569 |
| MMG | 6 | 6 | 499 |
| GMT | 5 | 5 | 132 |
| IPT | 5 | 5 | 174 |
| FIL | 3 | 3 | 136 |
| AGO | 2 | 2 | 291 |
| ISI | 2 | 2 | 394 |
| RND | 2 | 2 | 105 |
| MTH | 1 | 1 | 61 |
| SHW | 1 | 1 | 38 |

_Generated on 2026-12-15._

Progress is also published as an objdiff report (`docs/progress/report.json`) for
[recomp.fyi](https://recomp.fyi).

## How it works

- Rayman M runs on the same engine as Rayman 2 (Ubisoft's CPA / OpenSpace), one generation later.
  The [Rayman 2 decompilation](https://github.com/Torisutan/rayman2-pc-decomp) gives a byte-exact C
  body for almost every Rayman 2 function; the working tree's tooling finds each Rayman M function's
  Rayman 2 sibling (by recompiling Rayman 2's C with Rayman M's compiler and comparing bytes, then by
  instruction-shape similarity, call-graph and link-order evidence).
- Every function is compiled with the retail compiler and compared byte for byte with the same
  function in your `RaymanM.exe`, with relocated operands (calls, globals) masked.
  *Byte-exact* means identical instruction bytes. `docs/ledger.json` lists every placed function.
- The source follows the engine's module layout and names (AI, GAM, GLI, IPT, MTH, SND, ...).
- Nothing from the game is stored here: the tools read your own copy of the executable.

## Building and checking

See [BUILDING.md](BUILDING.md). In short: put your own `RaymanM.exe` in `retail/PC/`, point
`local.json` at a Visual C++ 6.0 SP5 + Processor Pack install, then

```
python tools/check.py                       # re-measure every function in docs/ledger.json
python tools/match.py SYM --addr 0x00401234 --src src/MOD/File.c
```

This repository is generated from the working tree by an export (comments stripped, one
`/* 0xADDRESS */` per function); progress lands here with each sync.
