# Building and checking

Requirements
- Your own `RaymanM.exe` (PC retail, MD5 `1798d6f2b4deb04894622f735b9c12b0`) at `retail/PC/RaymanM.exe`.
- Visual C++ 6.0 SP5 with the Processor Pack (C2 13.00.9044). Copy `local.json.example` to
  `local.json` and set `vc6` to the folder holding `VC98/` and `Common/`.
- The headers of STLport 4.1b6 for the C++ files: set `stlport` in `local.json` to the `stlport/` folder of the archive.
- The sources of the IJG JPEG library 6b (https://www.ijg.org/files/jpegsrc.v6b.tar.gz) for its `jpeglib.h`: set
  `jpeg6b` in `local.json` to the folder.
- Python 3 with `capstone` (`pip install capstone`).

Commands
- `python tools/check.py` compiles every source file once and compares each function in
  `docs/ledger.json` with your exe (relocated operands masked). It prints one line per
  function that is not as recorded and exits 1 if any EXACT function no longer matches.
- `python tools/match.py SYM --addr 0x... --src src/MOD/File.c` checks one function and prints an
  aligned instruction diff when it differs.

Compiler flags: `/c /O2 /Gy /Dinline=__inline /DWIN32 /D_DLL_COMPILATION_MODE /DRAYMAN2_STANDALONE`,
include path `include;tools/shim`.
