"""Read-only comparison with frozen JSON outputs; build the sampler in a private temporary directory."""
import argparse
import hashlib
import json
import subprocess
import sys
from pathlib import Path
from tempfile import TemporaryDirectory

ROOT = Path(__file__).resolve().parent


def check_bytes():
    records = (ROOT/"sha256.txt").read_text(encoding="utf-8").splitlines()
    for line in records:
        digest, item = line.split("  ", 1)
        assert hashlib.sha256((ROOT/item).read_bytes()).hexdigest() == digest, item
    print(f"OK {len(records)} frozen file hashes", flush=True)


def run(stem, *args):
    out = subprocess.check_output([sys.executable, "-B", ROOT/(stem+".py"), *args], cwd=ROOT)
    expected = json.loads((ROOT/(stem+".json")).read_text(encoding="utf-8"))
    if stem == "verify_support" and not args:
        expected.pop("historical_checks")
    assert json.loads(out) == expected, stem
    print("OK", stem, flush=True)


def main():
    if not __debug__:
        raise RuntimeError("Python assertions are required")
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--archive", type=Path)
    parser.add_argument("--sample", action="store_true")
    args = parser.parse_args()
    check_bytes()
    files = [args.archive.resolve()] if args.archive else []
    if files:
        run("history", *files)
        run("axes", *files)
        run("moments", *files)
    else:
        print("SKIP private REC replay (no --archive)", flush=True)
    run("verify_support", *files)
    for test in ("sharp", "verify_fee", "verify_determinant", "verify_moments",
                 "crosscheck_inertia", "verify_budget", "verify_binary",
                 "verify_isolated", "verify_capacity", "judge_isolated",
                 "conditional_law", "check_window", "check_detour", "verify_pinned"):
        run(test)
    if args.sample:
        with TemporaryDirectory(dir=ROOT, prefix="sample-") as path:
            exe = Path(path)/"conditional.exe"
            subprocess.run(["g++", "-std=c++17", "-O2", "-Wall", "-Wextra",
                            ROOT/"conditional.cpp", "-o", exe], check=True, cwd=ROOT)
            run("conditional", exe)
    else:
        print("SKIP C++ resampling (no --sample)", flush=True)
    run("summary")
    print("All selected structural comparisons match the frozen data.")


if __name__ == "__main__":
    main()
