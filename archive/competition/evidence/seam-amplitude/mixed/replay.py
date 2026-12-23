"""Read-only reproduction, Python 3.10+. Run with assertions enabled."""
from hashlib import sha256
from pathlib import Path
import re
import subprocess
import sys

HOME = Path(__file__).resolve().parent
SCRIPTS = ("fixtures", "verify", "classification", "four_exception", "star", "check_star",
           "radius", "rings", "check_rings", "triangles", "check_triangles", "reaudit")


def check_files():
    paths = set()
    for line in (HOME/"SHA256SUMS").read_text(encoding="ascii").splitlines():
        hashed, name = line.split("  ", 1)
        assert name not in paths and sha256((HOME/name).read_bytes()).hexdigest() == hashed, name
        paths.add(name)
    assert "../audit.py" in paths
    assert all(name+".py" in paths for name in SCRIPTS)
    assert sum(name.endswith(".in.gz") for name in paths) == 53
    assert sum(name.endswith("steps.tsv.gz") for name in paths) == 4
    for file in HOME.glob("*.md"):
        for link in re.findall(r"\]\(([^)]+)\)", file.read_text(encoding="utf8")):
            assert "://" in link or (HOME/link.split("#")[0]).exists(), link
    return len(paths)


def main():
    if not __debug__ or sys.version_info < (3, 10):
        raise SystemExit("Python 3.10+ without -O is required")
    count = check_files()
    print(f"SHA-256 OK on {count} files", flush=True)
    for script in SCRIPTS:
        run = subprocess.run([sys.executable, "-B", script+".py"], cwd=HOME, stdout=subprocess.PIPE)
        if run.returncode != 0:
            sys.stdout.buffer.write(run.stdout)
            run.check_returncode()
        print(f"{script}.py OK", flush=True)
    assert check_files() == count
    print("All 53 native inputs verified. Decimal audit matched 13859 states.")


if __name__ == "__main__":
    main()
