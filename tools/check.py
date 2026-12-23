#!/usr/bin/env python3
"""Re-measure every function in docs/ledger.json against your RaymanM.exe.  python tools/check.py"""
import collections
import concurrent.futures as cf
import json
import os
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "lib"))
import core  # noqa: E402


def main():
    led = json.load(open(os.path.join(core.ROOT, "docs", "ledger.json")))
    by_src = collections.defaultdict(dict)
    for k, v in led.items():
        by_src[v["src"]][v["name"]] = (int(k, 16), v["verdict"])
    pe, tally, bad = core.PE(core.RM_EXE), collections.Counter(), 0
    todo = sorted(by_src.items())
    with cf.ThreadPoolExecutor(min(8, os.cpu_count() or 1)) as ex:
        done = list(ex.map(lambda t: core.measure_tu(os.path.join(core.ROOT, t[0]), {n: a for n, (a, _v) in t[1].items()}, pe), todo))
    for (src, fns), (res, log) in zip(todo, done):
        for name, (verdict, diffs, _len) in res.items():
            tally[verdict] += 1
            want = fns[name][1]
            if (want == "EXACT") != (verdict == "EXACT"):
                bad += want == "EXACT"
                print("%08X %s: ledger %s, measured %s%s" % (fns[name][0], name, want, verdict,
                                                             " " + core.first_error(log) if verdict == "CCERR" else ""))
    print("checked %d functions: %s" % (sum(tally.values()), ", ".join("%s %d" % kv for kv in sorted(tally.items()))))
    sys.exit(1 if bad else 0)


if __name__ == "__main__":
    main()
