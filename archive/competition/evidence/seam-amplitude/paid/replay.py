"""Read-only checks for the active-budget family."""
from hashlib import sha256
from pathlib import Path
import re
import subprocess
import sys

HOME = Path(__file__).resolve().parent
SCRIPTS = ("charts.py", "audit_paid.py", "halo.py", "cross.py")


def check():
    seen = set()
    for line in (HOME/"SHA256SUMS").read_text("ascii").splitlines():
        digest, name = line.split("  ", 1)
        assert name not in seen and sha256((HOME/name).read_bytes()).hexdigest() == digest, name
        seen.add(name)
    assert {"../audit.py", *SCRIPTS} <= seen
    assert sum(path.endswith(".in.gz") for path in seen) == 13
    for path in HOME.glob("*.md"):
        for link in re.findall(r"\]\(([^)]+)\)", path.read_text(encoding="utf8")):
            assert "://" in link or (HOME/link.split("#")[0]).exists(), link
    return len(seen)


def main():
    if not __debug__ or sys.version_info < (3, 10):
        raise SystemExit("Use Python 3.10+ without -O")
    num = check()
    print(f"SHA-256 OK on {num} files", flush=True)
    for script in SCRIPTS:
        result = subprocess.run([sys.executable, "-B", script], cwd=HOME, stdout=subprocess.PIPE)
        if result.returncode != 0:
            sys.stdout.buffer.write(result.stdout)
            result.check_returncode()
        print(script+" OK", flush=True)
    assert check() == num
    print("13 native charts, 3263 path states, 4832 physical double queries checked")


if __name__ == "__main__":
    main()
