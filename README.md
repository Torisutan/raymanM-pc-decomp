# raymanM-pc-decomp

A decompilation of the PC version of **Rayman M** (released as *Rayman Arena* in North America;
`RaymanM.exe`, MD5 `1798d6f2b4deb04894622f735b9c12b0`). The goal is C source that rebuilds a
**byte-identical** `RaymanM.exe` with the original toolchain (Visual C++ 6.0 SP5 + Processor Pack,
LINK 6.00.8447, `-O2 -Gy`).

**SDL port:** [raymanm-pc-sdl](https://github.com/Torisutan/raymanm-pc-sdl), the platform independent port based on this decompilation.

## Status

**`RaymanM.exe`**: 7151 game functions (1,293,476 bytes; C++ unwind funclets and handler stubs, import thunks and the statically linked libraries D3DX8, IJG JPEG, maplay and the VC6 runtime excluded). **7115 are byte-exact** (98.74% of the code) and 0 more are written but not yet exact.

| Module | Written | Byte-exact | Exact bytes |
|---|---:|---:|---:|
| NET | 2010 | 2010 | 245,311 |
| SND | 1480 | 1480 | 200,299 |
| AI | 1021 | 1021 | 258,163 |
| GAM | 903 | 903 | 127,360 |
| GLI | 382 | 382 | 116,127 |
| ORB | 191 | 191 | 15,638 |
| IPT | 176 | 176 | 17,522 |
| AGO | 136 | 136 | 65,158 |
| MEC | 112 | 112 | 68,147 |
| FIL | 71 | 71 | 15,099 |
| INO | 63 | 63 | 12,903 |
| GEO | 60 | 60 | 12,982 |
| COL | 55 | 55 | 16,835 |
| Mat | 49 | 49 | 24,038 |
| HIE | 47 | 47 | 9,043 |
| SCT | 42 | 42 | 8,302 |
| INT | 31 | 31 | 16,204 |
| PLD | 26 | 26 | 5,155 |
| TXT | 25 | 25 | 7,191 |
| HMU | 24 | 24 | 1,624 |
| TMR | 22 | 22 | 3,556 |
| SAI | 21 | 21 | 1,775 |
| VID | 21 | 21 | 3,153 |
| IPO | 18 | 18 | 3,548 |
| MMG | 18 | 18 | 2,244 |
| MOR | 18 | 18 | 6,670 |
| VIG | 17 | 17 | 2,597 |
| GMT | 16 | 16 | 348 |
| ISI | 15 | 15 | 2,780 |
| ERM | 9 | 9 | 819 |
| SHW | 6 | 6 | 2,536 |
| SPO | 6 | 6 | 725 |
| MNC | 5 | 5 | 1,083 |
| RAY | 5 | 5 | 1,140 |
| RND | 5 | 5 | 351 |
| MTH | 4 | 4 | 353 |
| GliGlou | 2 | 2 | 31 |
| PCS | 2 | 2 | 80 |
| PIC | 1 | 1 | 259 |

_Generated on 2026-12-28._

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
