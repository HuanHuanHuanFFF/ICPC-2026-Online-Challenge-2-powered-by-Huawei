"""Read-only reproduction. Validate the manifest and compare regenerated JSON values."""
from hashlib import sha256
from pathlib import Path
import json
import subprocess
import sys


root = Path(__file__).resolve().parent
manifest = root / "SHA256SUMS"
if not __debug__:
    raise SystemExit("Assertions must be enabled")

for entry in manifest.read_text("utf-8").splitlines():
    digest, name = entry.split("  ", 1)
    actual = sha256((root/name).read_bytes()).hexdigest()
    if actual != digest:
        raise SystemExit(f"Digest mismatch for {name}")
print("verified manifest", sha256(manifest.read_bytes()).hexdigest())

for src, raw in [("enumerate.py", "enumeration.json"), ("limits.py", "limits.json"),
                 ("witness.py", "witness.json"), ("audit.py", "audit.json"),
                 ("nonuniform/biased.py", "nonuniform/biased.json")]:
    run = subprocess.run([sys.executable, "-B", root/src], capture_output=True)
    if run.returncode:
        sys.stderr.buffer.write(run.stderr)
        raise SystemExit(f"Failed {src}")
    actual = json.loads(run.stdout)
    frozen = json.loads((root/raw).read_bytes())
    if actual != frozen:
        raise SystemExit(f"Evidence mismatch for {src}")
    print("matched", src, raw)
