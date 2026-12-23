"""Single-process sequence, read-only except explicit --seal for the local manifest."""
from hashlib import sha256
from pathlib import Path
from subprocess import check_output
import json
import sys


ROOT = Path(__file__).resolve().parent


def main():
    if not __debug__:
        raise RuntimeError("Enable Python assertions")
    if sys.argv[1:] not in ([], ["--seal"]):
        raise ValueError("Run without flags for a read-only replay")
    manifest = ROOT/"SHA256SUMS"
    listing = "".join(
        f"{sha256(file.read_bytes()).hexdigest()}  {file.name}\n"
        for file in sorted(ROOT.iterdir(), key=lambda p: p.name)
        if file.is_file() and file != manifest
    )
    if not sys.argv[1:]:
        assert manifest.read_text(encoding="ascii") == listing
    for name in ("ten", "bands", "width", "physical", "family"):
        result = check_output([sys.executable, "-B", str(ROOT/f"{name}.py")], text=True)
        if name == "ten":
            assert (ROOT/f"{name}.txt").read_text(encoding="utf-8-sig") == result
        else:
            assert json.loads((ROOT/f"{name}.json").read_text(encoding="utf-8-sig")) == json.loads(result)
        print("verified", name)
    if sys.argv[1:]:
        manifest.write_bytes(listing.encode("ascii"))
    print("files", len(listing.splitlines()), "SHA256SUMS", sha256(manifest.read_bytes()).hexdigest())


if __name__ == "__main__":
    main()
