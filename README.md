# raymanM-pc-decomp

A decompilation of the PC version of **Rayman M** (released as *Rayman Arena* in North America;
`RaymanM.exe`, MD5 `1798d6f2b4deb04894622f735b9c12b0`). The goal is C source that rebuilds a
**byte-identical** `RaymanM.exe` with the original toolchain (Visual C++ 6.0 SP5 + Processor Pack,
LINK 6.00.8447, `-O2 -Gy`).

## Status

**`RaymanM.exe`**: 7721 game functions (1,389,052 bytes; C++ unwind funclets, import thunks and the statically linked D3DX8 library excluded). **1035 are byte-exact** (9.69% of the code) and 1 more are written but not yet exact.

| Module | Written | Byte-exact | Exact bytes |
|---|---:|---:|---:|
| AI | 414 | 414 | 65,996 |
| GAM | 282 | 281 | 23,252 |
| MEC | 51 | 51 | 10,668 |
| GLI | 37 | 37 | 2,542 |
| COL | 32 | 32 | 2,683 |
| HIE | 28 | 28 | 1,925 |
| GEO | 27 | 27 | 5,470 |
| HMU | 24 | 24 | 1,624 |
| INT | 23 | 23 | 9,269 |
| IPT | 23 | 23 | 1,488 |
| INO | 16 | 16 | 1,845 |
| SAI | 15 | 15 | 738 |
| SCT | 13 | 13 | 1,463 |
| TMR | 12 | 12 | 2,348 |
| GMT | 7 | 7 | 207 |
| MMG | 7 | 7 | 585 |
| ERM | 6 | 6 | 569 |
| AGO | 5 | 5 | 681 |
| FIL | 3 | 3 | 136 |
| ISI | 2 | 2 | 394 |
| MOR | 2 | 2 | 187 |
| MTH | 2 | 2 | 135 |
| RND | 2 | 2 | 105 |
| PIC | 1 | 1 | 259 |
| SHW | 1 | 1 | 38 |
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
