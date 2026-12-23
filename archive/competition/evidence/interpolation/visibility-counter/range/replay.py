"""Reproduce the two JSON files and check the sealed physical inputs."""
from hashlib import sha256
from pathlib import Path
from subprocess import check_output
import json
import sys


ROOT = Path(__file__).resolve().parent


if __name__ == "__main__":
    if not __debug__ or sys.argv[1:] not in ([], ["--seal"]):
        raise ValueError("Use default Python and no flags to verify")
    deps = {
        ROOT.parent/"next"/"four.py": "8831384e7b684bde5884de07f82757775e991130862c26e3e35874c27cba5275",
        ROOT.parents[2]/"structural-discovery"/"scripts"/"judge.py":
        "90d7a1f7b57c88c4ea7b7c8137cc6abfa48af41fc3c382b3a81d90dafaff98d3",
    }
    assert all(sha256(f.read_bytes()).hexdigest() == digest for f, digest in deps.items())
    file = ROOT/"SHA256SUMS"
    listing = "".join(
        f"{sha256(p.read_bytes()).hexdigest()}  {p.name}\n"
        for p in sorted(ROOT.iterdir(), key=lambda x: x.name) if p.is_file() and p != file
    )
    if not sys.argv[1:]:
        assert file.read_text(encoding="ascii") == listing
    for name in ("cases", "cross"):
        actual = check_output([sys.executable, "-B", str(ROOT/f"{name}.py")], text=True)
        expected = (ROOT/f"{name}.json").read_text(encoding="utf-8-sig")
        assert json.loads(actual) == json.loads(expected)
        print("verified", name, flush=True)
    if sys.argv[1:]:
        file.write_bytes(listing.encode("ascii"))
    print("files", len(listing.splitlines()), "SHA256SUMS", sha256(file.read_bytes()).hexdigest())
