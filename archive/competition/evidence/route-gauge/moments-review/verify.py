"""Read-only replay for the independent high-order checks."""
from hashlib import sha256
from pathlib import Path
import subprocess
import sys


here = Path(__file__).resolve().parent
if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("requires assertions")
    for script, record in [("review.py", "results.txt"), ("equal_pass.py", "equal-pass.txt")]:
        run = subprocess.run([sys.executable, "-B", script], cwd=here, check=True,
                             capture_output=True, text=True)
        assert run.stdout == (here / record).read_text(encoding="utf-8")
        print(script, "OK")
    for line in (here / "SHA256SUMS").read_text(encoding="utf-8").splitlines():
        digest, name = line.split("  ",1)
        assert sha256((here / name).read_bytes()).hexdigest() == digest, name
    print("SHA256SUMS OK")
