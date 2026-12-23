"""Read-only reproducibility checks of the frozen finite-price statements."""
from pathlib import Path
from hashlib import sha256
import argparse
import json
import certify
import phase
import scale
import threshold

ROOT = Path(__file__).resolve().parent


def main():
    if not __debug__:
        raise SystemExit("Assertions must be enabled.")
    parser = argparse.ArgumentParser()
    parser.add_argument("--hints", action="store_true")
    opts = parser.parse_args()
    if opts.hints:
        import propose
        assert propose.main() == (ROOT / "targets.json").read_text(encoding="utf8")
    parsed = {}
    for module in (certify, scale, threshold, phase):
        data = module.main()
        name = module.__name__
        assert data == (ROOT / (name + ".json")).read_text(encoding="utf8"), name
        parsed[name] = json.loads(data)
    for row in parsed["certify"]["exact"]:
        print("t", row["t"], [r["D"] for r in row["result"]])
    print("Scale checks", len(parsed["scale"]))
    print("Thresholds", [(row["t"], row["K_plus"]) for row in parsed["threshold"]])
    print("Critical phase", parsed["phase"]["limits"])
    lines = (ROOT / "SHA256SUMS").read_text(encoding="utf8").splitlines()
    for line in lines:
        digest, name = line.split("  ", 1)
        raw = (ROOT / name).read_bytes().replace(b"\r\n", b"\n")
        assert sha256(raw).hexdigest() == digest, name
    print(len(lines), "SHA-256 entries verified")


if __name__ == "__main__":
    main()
