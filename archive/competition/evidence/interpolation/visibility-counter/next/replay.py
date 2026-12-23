"""Read-only verification unless --seal is passed explicitly."""
from hashlib import sha256
from pathlib import Path
from subprocess import check_output
import json
import sys


ROOT = Path(__file__).resolve().parent
EXTERNAL = ROOT.parents[2]/"structural-discovery"/"scripts"/"judge.py"


def main():
    if not __debug__ or sys.argv[1:] not in ([], ["--seal"]):
        raise ValueError("Use default Python and no flags for a read-only replay")
    assert sha256(EXTERNAL.read_bytes()).hexdigest() == (
        "90d7a1f7b57c88c4ea7b7c8137cc6abfa48af41fc3c382b3a81d90dafaff98d3")
    file = ROOT/"SHA256SUMS"
    lines = "".join(
        f"{sha256(p.read_bytes()).hexdigest()}  {p.name}\n"
        for p in sorted(ROOT.iterdir(), key=lambda x: x.name) if p.is_file() and p != file
    )
    if not sys.argv[1:]:
        assert file.read_text(encoding="ascii") == lines
    for name in ("levels", "prices", "four", "judge_cross", "curves"):
        actual = check_output([sys.executable, "-B", str(ROOT/f"{name}.py")], text=True)
        expected = (ROOT/f"{name}.json").read_text(encoding="utf-8-sig")
        assert json.loads(actual) == json.loads(expected)
        print("verified", name, flush=True)
    if sys.argv[1:]:
        file.write_bytes(lines.encode("ascii"))
    print("files", len(lines.splitlines()), "SHA256SUMS", sha256(file.read_bytes()).hexdigest())


if __name__ == "__main__":
    main()
