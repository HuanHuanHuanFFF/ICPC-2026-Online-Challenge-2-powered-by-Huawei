"""Read-only replay and package byte check."""
from hashlib import sha256
from pathlib import Path
import subprocess
import sys

root = Path(__file__).resolve().parent
if not __debug__:
    raise RuntimeError("Run without -O")
for file in ("check.py", "slope.py", "trigger_geometry.py", "trigger_clock.py",
             "native_trigger.py", "vector_cut.py", "ray.py", "ray_verify.py"):
    subprocess.run([sys.executable, "-B", str(root/file)], cwd=root, check=True)

files = (root/"SHA256SUMS").read_text("utf8").splitlines()
for line in files:
    digest, name = line.split("  ", 1)
    if sha256((root/name).read_bytes()).hexdigest() != digest:
        raise ValueError(name)
print("verified all 8 checks and", len(files), "frozen files")
