# raymanM-pc-decomp

A decompilation of the PC version of **Rayman M** (released as *Rayman Arena* in North America;
`RaymanM.exe`, MD5 `1798d6f2b4deb04894622f735b9c12b0`). The goal is C source that rebuilds a
**byte-identical** `RaymanM.exe` with the original toolchain (Visual C++ 6.0 SP5 + Processor Pack,
LINK 6.00.8447, `-O2 -Gy`).

## Status

**`RaymanM.exe`**: 7333 game functions (1,280,101 bytes; C++ unwind funclets, import thunks and the statically linked D3DX8 and IJG JPEG libraries excluded). **6702 are byte-exact** (87.88% of the code) and 1 more are written but not yet exact.

| Module | Written | Byte-exact | Exact bytes |
|---|---:|---:|---:|
| NET | 1875 | 1875 | 201,978 |
| SND | 1250 | 1250 | 142,189 |
| AI | 1014 | 1014 | 247,001 |
| GAM | 896 | 895 | 118,544 |
| GLI | 366 | 366 | 102,996 |
| ORB | 189 | 189 | 14,594 |
| IPT | 175 | 175 | 16,835 |
| AGO | 134 | 134 | 62,035 |
| MEC | 111 | 111 | 58,941 |
| FIL | 70 | 70 | 15,078 |
| INO | 63 | 63 | 12,845 |
| GEO | 59 | 59 | 12,106 |
| COL | 55 | 55 | 16,810 |
| HIE | 47 | 47 | 9,043 |
| Mat | 45 | 45 | 22,706 |
| SCT | 42 | 42 | 8,302 |
| INT | 31 | 31 | 16,204 |
| PLD | 26 | 26 | 5,155 |
| TXT | 25 | 25 | 7,089 |
| HMU | 24 | 24 | 1,624 |
| SAI | 21 | 21 | 1,775 |
| VID | 21 | 21 | 3,153 |
| TMR | 20 | 20 | 3,351 |
| MMG | 18 | 18 | 2,244 |
| MOR | 18 | 18 | 6,565 |
| IPO | 17 | 17 | 2,823 |
| VIG | 17 | 17 | 2,597 |
| GMT | 16 | 16 | 322 |
| ISI | 15 | 15 | 2,780 |
| ERM | 8 | 8 | 818 |
| SHW | 6 | 6 | 2,536 |
| SPO | 6 | 6 | 725 |
| RAY | 5 | 5 | 1,140 |
| RND | 5 | 5 | 351 |
| MNC | 4 | 4 | 1,026 |
| MTH | 4 | 4 | 353 |
| GliGlou | 2 | 2 | 31 |
| PCS | 2 | 2 | 63 |
| PIC | 1 | 1 | 259 |

_Generated on 2026-12-26._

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
