"""Verify the frozen files, then rerun constructors and exact checks off-tree."""
from hashlib import sha256
from pathlib import Path
from tempfile import TemporaryDirectory
import zlib

import native
import subsidy
import certify
import holes

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]


def run():
    if not __debug__:
        raise RuntimeError("Assertions must be enabled")
    for line in (HERE / "SHA256SUMS").read_text(encoding="ascii").splitlines():
        expected, name = line.split("  ", 1)
        assert sha256((ROOT / name).read_bytes()).hexdigest() == expected, name
    with TemporaryDirectory(prefix="pair-visibility-cost-") as td:
        target = Path(td)
        native.HERE = subsidy.HERE = certify.HERE = holes.HERE = target
        native.run()
        subsidy.run()
        certify.run()
        holes.run()
        files = {x.name for x in HERE.iterdir() if x.suffix in (".json", ".in", ".zlib")}
        assert files == {x.name for x in target.iterdir()}
        for name in sorted(files):
            actual, expected = (target / name).read_bytes(), (HERE / name).read_bytes()
            if name.endswith(".zlib"):
                actual, expected = zlib.decompress(actual), zlib.decompress(expected)
            assert actual == expected, name
        print("replayed inputs and evidence", len(files))


if __name__ == "__main__":
    run()
