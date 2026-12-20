"""Verify local SHA-256, reproduce the panels in a temporary folder, compare bytes."""

from hashlib import sha256
from pathlib import Path
from tempfile import TemporaryDirectory

import anchor
import chain
import fixtures
import independent

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]


def run():
    if not __debug__:
        raise RuntimeError("Run without -O. Tests require assertions.")
    for entry in (HERE / "SHA256SUMS").read_text("utf8").splitlines():
        expected, relative = entry.split("  ", 1)
        assert sha256((ROOT / relative).read_bytes()).hexdigest() == expected, relative
    with TemporaryDirectory(prefix="cf2291a-pair-budget-") as tmp:
        target = Path(tmp)
        for mod in (fixtures, chain, anchor, independent):
            mod.HERE = target
            mod.run()
        original = {f.name for f in HERE.iterdir() if f.suffix in {".in", ".json"}}
        assert {f.name for f in target.iterdir()} == original
        for name in sorted(original):
            content = (target / name).read_bytes()
            assert content == (HERE / name).read_bytes(), name
            print(sha256(content).hexdigest(), name)


if __name__ == "__main__":
    run()
