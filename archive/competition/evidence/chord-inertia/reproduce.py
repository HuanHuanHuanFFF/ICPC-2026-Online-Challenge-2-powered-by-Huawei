"""Replay every independent check, compare frozen results and verify SHA-256."""
import argparse
import contextlib
import hashlib
import importlib
import io
import json
from pathlib import Path

ROOT = Path(__file__).resolve().parent
MODULES = ("verify", "bridge", "cliques", "budget", "paths", "threshold")


def main():
    if not __debug__:
        raise SystemExit("Run with assertions enabled.")
    parser = argparse.ArgumentParser()
    parser.add_argument("--capture", type=Path, help="also save fresh JSON in a new directory")
    args = parser.parse_args()
    if args.capture:
        args.capture.mkdir(parents=True, exist_ok=False)
    for name in MODULES:
        mod = importlib.import_module(name)
        f = io.StringIO()
        with contextlib.redirect_stdout(f):
            mod.main()
        raw = f.getvalue().encode()
        print(name, json.loads(raw)["counts"], flush=True)
        if args.capture:
            (args.capture / (name + ".json")).write_bytes(raw)
        reference = ROOT / (name + ".json")
        if reference.exists() or not args.capture:
            assert raw == reference.read_bytes().replace(b"\r\n", b"\n"), name
    manifest = ROOT / "SHA256SUMS"
    if manifest.exists() or not args.capture:
        lines = manifest.read_text(encoding="utf8").splitlines()
        for line in lines:
            expected, name = line.split("  ", 1)
            # Canonical LF for Windows checkouts with automatic line endings.
            raw = (ROOT / name).read_bytes().replace(b"\r\n", b"\n")
            assert hashlib.sha256(raw).hexdigest() == expected, name
        print(f"{len(lines)} source, data and proof hashes verified.")


if __name__ == "__main__":
    main()
