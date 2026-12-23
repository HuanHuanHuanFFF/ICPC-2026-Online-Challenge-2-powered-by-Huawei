"""Read-only replay of the independent geometry checks."""
from hashlib import sha256
from pathlib import Path
import subprocess
import sys


def replay():
    root = Path(__file__).resolve().parent
    files = (root / "SHA256SUMS").read_text(encoding="utf-8").splitlines()
    for line in files:
        digest, name = line.split("  ", 1)
        if sha256((root/name).read_bytes()).hexdigest() != digest:
            raise ValueError(f"raw SHA-256 mismatch for {name}")
    print(f"SHA-256 for {len(files)} files OK", flush=True)
    for stem in ("faces", "counts", "trees", "flanks", "capacity", "witness"):
        data = subprocess.run([sys.executable,"-B",stem+".py"], cwd=root,
                              text=True, encoding="utf-8", stdout=subprocess.PIPE,
                              check=True).stdout
        if data != (root/(stem+".txt")).read_text(encoding="utf-8"):
            raise ValueError(f"output mismatch for {stem}")
        print(stem, "OK", flush=True)


if __name__=="__main__":
    replay()
