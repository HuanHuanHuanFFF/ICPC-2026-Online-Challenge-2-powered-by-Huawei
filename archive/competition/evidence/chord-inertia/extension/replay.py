"""Check frozen data and proof hashes. Use --capture NEW_DIRECTORY for fresh copies."""
import argparse
import contextlib
import hashlib
import io
import json
import re
from pathlib import Path

import coarsen
import cross
import physical
import window

ROOT = Path(__file__).resolve().parent


def produce():
    if not __debug__:
        raise SystemExit("Run with assertions enabled.")
    data = window.certificates()
    data["counts.csv"], data["grouped.json"] = coarsen.certificates()
    metrics = cross.recheck(data["counts.csv"], data["grouped.json"], data["upper.csv"])
    data["cross.json"] = json.dumps(metrics, indent=2, sort_keys=True) + "\n"
    io_buffer = io.StringIO()
    with contextlib.redirect_stdout(io_buffer):
        physical.main()
    data["physical.json"] = io_buffer.getvalue()
    return data


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--capture", type=Path)
    opts = parser.parse_args()
    if opts.capture:
        opts.capture.mkdir(parents=True, exist_ok=False)
    data = produce()
    printed = (ROOT / "windows.md").read_text(encoding="utf8")
    pretty = re.findall(r"(\d+)–(\d+) \| (\d+) \|", printed)
    assert sorted((int(a), int(b), int(v)) for a, b, v in pretty) == [
        (a, b - 1, window.radius(a)) for a, b in zip(window.START, window.START[1:])]
    for name, value in data.items():
        if opts.capture:
            (opts.capture / name).write_bytes(value.encode())
        assert value == (ROOT / name).read_text(encoding="utf8"), name
    lines = (ROOT / "SHA256SUMS").read_text(encoding="utf8").splitlines()
    for row in lines:
        digest, name = row.split("  ", 1)
        assert digest == hashlib.sha256((ROOT / name).read_bytes().replace(b"\r\n", b"\n")).hexdigest(), name
    print("Central constructions", [(r["m"], r["corners"], r["shortest_words"])
                                      for r in json.loads(data["central.json"])])
    print("Count checks", json.loads(data["cross.json"]))
    print("Physical checks", json.loads(data["physical.json"])["counts"])
    print("Last count row", data["counts.csv"].splitlines()[-1])
    print(len(lines), "SHA-256 entries verified")


if __name__ == "__main__":
    main()
