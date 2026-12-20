"""Read-only check of proof data, generated fixtures, and all five finite passes."""
from hashlib import sha256
from pathlib import Path
import json
import subprocess
import sys

root = Path(__file__).resolve().parent
if not __debug__:
    raise SystemExit("Enable assertions")
manifest = root/"SHA256SUMS"
for entry in manifest.read_text("utf-8").splitlines():
    digest, name = entry.split("  ", 1)
    assert sha256((root/name).read_bytes()).hexdigest() == digest, name
print("verified", sha256(manifest.read_bytes()).hexdigest())
for item in ("grid", "examples", "exact", "cross-check", "path"):
    data = json.loads(subprocess.check_output([sys.executable, "-B", root/(item+".py")]))
    assert data == json.loads((root/(item+".json")).read_bytes()), item
    print("matched", item, len(data))
