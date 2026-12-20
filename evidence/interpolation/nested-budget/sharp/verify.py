"""Byte verification and independent replay of the finite price proof."""

from hashlib import sha256
from pathlib import Path
from tempfile import TemporaryDirectory
import subprocess

import diagnostics
import law
import panels

HERE = Path(__file__).resolve().parent


def run():
    if not __debug__:
        raise RuntimeError("Enable all assertions.")
    for raw in (HERE / "SHA256SUMS").read_text(encoding="ascii").splitlines():
        digest, file = raw.split("  ", 1)
        assert sha256((HERE / file).read_bytes()).hexdigest() == digest, file
    panels.main()
    with TemporaryDirectory(prefix="nested-budget-finite-") as td:
        out = Path(td)
        law.HERE = diagnostics.HERE = out
        law.run()
        diagnostics.run()
        short = subprocess.check_output([panels.command(out, "short")]).replace(b"\r\n", b"\n")
        assert short == (HERE / "short.log").read_bytes()
        for f in ("law.json", "diagnostics.json"):
            assert (out / f).read_bytes() == (HERE / f).read_bytes()
    print("all frozen tables and proof decisions checked")


if __name__ == "__main__":
    run()
