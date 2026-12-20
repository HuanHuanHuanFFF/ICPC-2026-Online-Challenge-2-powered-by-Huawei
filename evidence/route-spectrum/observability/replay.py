"""Read-only verification of fixed trajectory examples."""
from hashlib import sha256
from pathlib import Path
import json
import subprocess
import sys

root = Path(__file__).resolve().parent
if not __debug__:
    raise SystemExit("Assertions must be enabled")
manifest = root / "SHA256SUMS"
for row in manifest.read_text("utf-8").splitlines():
    digest, path = row.split("  ", 1)
    if sha256((root/path).read_bytes()).hexdigest() != digest:
        raise SystemExit(f"Digest mismatch for {path}")
print("verified", sha256(manifest.read_bytes()).hexdigest())
for case in ("check", "paths", "locations", "coupling"):
    run = subprocess.run([sys.executable, "-B", root/(case+".py")], capture_output=True)
    if run.returncode:
        sys.stderr.buffer.write(run.stderr)
        raise SystemExit(f"Failed {case}")
    data = json.loads(run.stdout)
    if data != json.loads((root/(case+".json")).read_bytes()):
        raise SystemExit(f"Evidence mismatch for {case}")
    print("matched", case, len(data))
