"""Serial, read-only verification of the contact and derivative certificates."""
import argparse
from hashlib import sha256
from pathlib import Path
import subprocess
import tempfile
import left

ROOT = Path(__file__).resolve().parent


def build_and_run(cross):
    flags = ["-DCROSS_CHECK"] if cross else []
    with tempfile.TemporaryDirectory(prefix="price-regularity-") as folder:
        target = Path(folder).resolve()
        assert target.parent == Path(tempfile.gettempdir()).resolve()
        exe = target / "contact.exe"
        command = ["g++", "-std=c++20", "-Wall", "-Wextra", "-O2", *flags,
                   "contact.cpp", "-o", str(exe)]
        subprocess.run(command, cwd=ROOT, check=True)
        return subprocess.check_output([str(exe)], cwd=ROOT, text=True)


def main():
    if not __debug__:
        raise SystemExit("Assertions must be enabled.")
    parser = argparse.ArgumentParser()
    parser.add_argument("--cross", action="store_true")
    options = parser.parse_args()
    data = left.main()
    assert data == (ROOT / "left.json").read_text(encoding="utf8")
    print("32 closed intervals and four limiting constants verified")
    for cross in ([False, True] if options.cross else [False]):
        result = build_and_run(cross)
        file = "cross.txt" if cross else "contact.txt"
        assert result == (ROOT / file).read_text(encoding="utf8"), file
        print(file, *result.splitlines()[:3])
    entries = (ROOT / "SHA256SUMS").read_text(encoding="utf8").splitlines()
    for line in entries:
        key, file = line.split("  ", 1)
        raw = (ROOT / file).read_bytes().replace(b"\r\n", b"\n")
        assert sha256(raw).hexdigest() == key, file
    print("SHA-256 entries checked", len(entries))


if __name__ == "__main__":
    main()
