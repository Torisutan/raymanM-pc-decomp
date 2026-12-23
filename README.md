# raymanM-pc-decomp

A decompilation of the PC version of **Rayman M** (released as *Rayman Arena* in North America;
`RaymanM.exe`, MD5 `1798d6f2b4deb04894622f735b9c12b0`). The goal is C source that rebuilds a
**byte-identical** `RaymanM.exe` with the original toolchain (Visual C++ 6.0 SP5 + Processor Pack,
LINK 6.00.8447, `-O2 -Gy`).

## Status

**`RaymanM.exe`**: 7727 game functions (1,380,117 bytes; C++ unwind funclets, import thunks and the statically linked D3DX8 library excluded). **2084 are byte-exact** (20.71% of the code) and 1 more are written but not yet exact.

| Module | Written | Byte-exact | Exact bytes |
|---|---:|---:|---:|
| AI | 641 | 641 | 91,245 |
| GAM | 576 | 575 | 47,424 |
| IPT | 175 | 175 | 16,835 |
| AGO | 128 | 128 | 54,559 |
| GLI | 104 | 104 | 5,015 |
| INO | 62 | 62 | 12,421 |
| MEC | 62 | 62 | 11,627 |
| COL | 49 | 49 | 12,009 |
| GEO | 42 | 42 | 6,224 |
| SCT | 30 | 30 | 2,203 |
| HIE | 29 | 29 | 1,984 |
| HMU | 24 | 24 | 1,624 |
| INT | 23 | 23 | 9,269 |
| FIL | 20 | 20 | 3,464 |
| GMT | 16 | 16 | 322 |
| SAI | 16 | 16 | 922 |
| MMG | 15 | 15 | 1,367 |
| TXT | 13 | 13 | 805 |
| TMR | 12 | 12 | 2,348 |
| ERM | 6 | 6 | 569 |
| IPO | 6 | 6 | 811 |
| SPO | 6 | 6 | 725 |
| ISI | 5 | 5 | 555 |
| MOR | 5 | 5 | 305 |
| MTH | 4 | 4 | 353 |
| RND | 3 | 3 | 217 |
| VID | 3 | 3 | 137 |
| GliGlou | 2 | 2 | 31 |
| MNC | 2 | 2 | 32 |
| SHW | 2 | 2 | 75 |
| Mat | 1 | 1 | 78 |
| PIC | 1 | 1 | 259 |
| SND | 1 | 1 | 19 |
| VIG | 1 | 1 | 34 |

_Generated on 2026-12-23._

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
