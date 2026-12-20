"""Verify the nested transition package without modifying inputs or results."""
from hashlib import sha256
from pathlib import Path
import json
import certify_transitions
import diagnostic

ROOT = Path(__file__).resolve().parent


def main():
    if not __debug__:
        raise SystemExit("Assertions must be enabled.")
    tests = (("transitions", certify_transitions), ("diagnostic", diagnostic))
    for name, module in tests:
        current = module.main()
        assert current == (ROOT / (name+".json")).read_text(encoding="utf8"), name
        data = json.loads(current)
        if name == "transitions":
            print("K=3 switches", [r["t"] for r in data["seam"]])
            print("Quadratic coefficients", [r["quadratic_gap"] for r in data["seam"]])
            print("Terminal switches", [(r["k"], r["branch"], r["t"]) for r in data["end"]])
            print("Full closed intervals checked", len(data["cover"]))
        else:
            print("Numerical diagnostics", [r["k"] for r in data["thresholds"]])
    manifest = (ROOT / "SHA256SUMS").read_text(encoding="utf8").splitlines()
    for line in manifest:
        digest, name = line.split("  ", 1)
        raw = (ROOT / name).read_bytes().replace(b"\r\n", b"\n")
        assert sha256(raw).hexdigest() == digest, name
    print("SHA-256 entries checked", len(manifest))


if __name__ == "__main__":
    main()
