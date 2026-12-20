"""Single-process replay. Compare all results and normalized text hashes."""
import contextlib
import hashlib
import io
import json
from pathlib import Path

import poset
import review
import triangles
import weighted

ROOT = Path(__file__).resolve().parent


def produce():
    if not __debug__:
        raise SystemExit("Assertions must be enabled.")
    outputs = {"triangles.json": triangles.run()}
    for g in range(1, 5):
        outputs[f"triangle{g}.in"] = triangles.instance([7] * g)
    for name, module in [("poset", poset), ("review", review), ("weighted", weighted)]:
        buf = io.StringIO()
        with contextlib.redirect_stdout(buf):
            module.main()
        outputs[name + ".json"] = buf.getvalue()
    return outputs


def main():
    outputs = produce()
    for name, text in outputs.items():
        assert text == (ROOT / name).read_text(encoding="utf8"), name
    rows = (ROOT / "SHA256SUMS").read_text(encoding="utf8").splitlines()
    for row in rows:
        digest, name = row.split("  ", 1)
        raw = (ROOT / name).read_bytes().replace(b"\\r\\n", b"\\n")
        assert digest == hashlib.sha256(raw).hexdigest(), name
    print("Physical", json.loads(outputs["triangles.json"]))
    print("Orientation classes", json.loads(outputs["poset.json"])["orientations"])
    print("Five-cycle check", json.loads(outputs["review.json"])["five"])
    print("Layer arithmetic", json.loads(outputs["weighted.json"])["counts"])
    print(len(rows), "SHA-256 entries verified")


if __name__ == "__main__":
    main()
