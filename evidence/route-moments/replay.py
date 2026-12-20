"""Check raw SHA-256 and replay the small experiments in order."""
from hashlib import sha256
from pathlib import Path
import subprocess
import sys


def main():
    root = Path(__file__).resolve().parent
    entries = (root/"SHA256SUMS").read_text(encoding="utf-8").splitlines()
    for line in entries:
        digest, name = line.split("  ", maxsplit=1)
        if sha256((root/name).read_bytes()).hexdigest() != digest:
            raise ValueError(f"raw file digest mismatch: {name}")
    print(f"SHA-256 OK for {len(entries)} files", flush=True)
    for base in ("higher", "layers", "markers", "tilt", "descent", "cost", "even", "joint"):
        script = ("check_layers" if base == "layers" else base) + ".py"
        run = subprocess.run([sys.executable, "-B", script], check=True, cwd=root,
                             stdout=subprocess.PIPE, text=True, encoding="utf-8")
        expected = (root/(base+".txt")).read_text(encoding="utf-8")
        if run.stdout != expected:
            raise ValueError(f"replay output mismatch: {base}")
        print(f"{base} replay OK, {len(expected.splitlines())} lines", flush=True)


if __name__ == "__main__":
    main()
