"""Replay and compare the frozen finite checks. Standard library only."""
from pathlib import Path
from hashlib import sha256
from collections import Counter
import json
import audit_xor
import delete
import obstructions
import real
import shapes

ROOT = Path(__file__).resolve().parent


def main():
    if not __debug__:
        raise SystemExit("Assertions must be enabled.")
    files = real.produce()
    for mod in (audit_xor, delete, obstructions, shapes):
        files[mod.__name__ + ".json"] = mod.main()
    for name, data in files.items():
        assert data == (ROOT / name).read_text(encoding="utf8"), name
    for entry in json.loads(files["audit_xor.json"])["last"]:
        print("XOR", entry["alpha"], entry["peaks"], entry["covered"],
              [(ab, claim["total"], claim["same"]) for ab, claim in entry["signs"].items()])
    print("Graph and local checks", json.loads(files["obstructions.json"]))
    print("One-corner deletion", json.loads(files["delete.json"]))
    count = Counter()
    for row in json.loads(files["shapes.json"]):
        count.update(row["results"])
    print("Necessary tests", dict(count))
    for row in json.loads(files["real.json"]):
        summary = row["summary"]
        assert all(((x["mask"] & 3).bit_count() % 2 +
                     (((x["mask"] >> 3) ^ (7 * (x["mask"] >> 2 & 1))).bit_count()) == 2)
                   == x["target"] for x in row["table"])
        print(row["word"], len(summary["budget"]["peaks"]), len(summary["unfiltered"]["peaks"]))
    lines = (ROOT / "SHA256SUMS").read_text(encoding="utf8").splitlines()
    for line in lines:
        digest, name = line.split("  ", 1)
        assert sha256((ROOT / name).read_bytes().replace(b"\r\n", b"\n")).hexdigest() == digest
    print(len(lines), "SHA-256 entries verified")


if __name__ == "__main__":
    main()
