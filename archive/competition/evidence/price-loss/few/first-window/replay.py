"""Read-only decimal diagnostics and manifest checks for the first windows."""
from hashlib import sha256
import json
from pathlib import Path
import contact_limit
import enclose

ROOT = Path(__file__).resolve().parent


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Assertions must be enabled.")
    data = contact_limit.main()
    assert data == (ROOT / "checks.json").read_text(encoding="utf8")
    obj = json.loads(data)
    print("Local checks", len(obj["local"]))
    for row in obj["finite"]:
        print(row["k"], row["width"], row["width_ratio"])
    enclosed = enclose.main()
    assert enclosed == (ROOT / "enclosed.json").read_text(encoding="utf8")
    for row in json.loads(enclosed):
        print("Rigorous", row["k"], row["width"])
    manifest = (ROOT / "SHA256SUMS").read_text(encoding="utf8").splitlines()
    for line in manifest:
        digest, name = line.split("  ", 1)
        raw = (ROOT / name).read_bytes().replace(b"\r\n", b"\n")
        assert sha256(raw).hexdigest() == digest, name
    print("SHA-256 entries checked", len(manifest))
