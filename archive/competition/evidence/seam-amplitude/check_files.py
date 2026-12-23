"""Read-only verification of this evidence package, including compressed bytes."""
from hashlib import sha256
from pathlib import Path

root = Path(__file__).resolve().parent
lines = (root/"SHA256SUMS").read_text("utf8").splitlines()
for line in lines:
    expected, name = line.split("  ", 1)
    if sha256((root/name).read_bytes()).hexdigest() != expected:
        raise ValueError(name)
print("sha256 verified", len(lines), "files")
