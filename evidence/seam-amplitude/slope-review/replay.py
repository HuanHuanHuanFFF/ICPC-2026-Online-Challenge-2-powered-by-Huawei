"""Pure-integer and rational independent review of the tree and the clocks."""
from pathlib import Path
from hashlib import sha256
import json
import branches
import deep

ROOT = Path(__file__).resolve().parent


def main():
    if not __debug__:
        raise SystemExit("Assertions must be enabled.")
    for module in (branches, deep):
        data = module.run()
        assert data == (ROOT / (module.__name__ + ".json")).read_text(encoding="utf8")
        result = json.loads(data)
        if module is branches:
            print("Tree checks", result["counts"])
        else:
            print("Overlap tests", len(result["overlap"]), "small tests", result["short"])
            print("Control", result["failed_control"])
            print("Last simultaneous test", result["tower"][-1])
    items = (ROOT / "SHA256SUMS").read_text(encoding="utf8").splitlines()
    for row in items:
        digest, name = row.split("  ", 1)
        assert digest == sha256((ROOT / name).read_bytes().replace(b"\r\n", b"\n")).hexdigest(), name
    print(len(items), "SHA-256 entries verified")


if __name__ == "__main__":
    main()
