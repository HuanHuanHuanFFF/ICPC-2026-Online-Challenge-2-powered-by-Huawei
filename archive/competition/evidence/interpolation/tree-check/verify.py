"""Recheck frozen bytes and replay all finite nested-word panels."""

from hashlib import sha256
from pathlib import Path
from tempfile import TemporaryDirectory
import audit
import extreme
import components

HERE = Path(__file__).resolve().parent


def run():
    if not __debug__:
        raise RuntimeError("Invariant checks require Python without -O.")
    for entry in (HERE / "SHA256SUMS").read_text("utf8").splitlines():
        digest, file = entry.split("  ", 1)
        assert sha256((HERE/file).read_bytes()).hexdigest() == digest, file
    with TemporaryDirectory(prefix="cf2291a-ring-check-") as tmp:
        target = Path(tmp)
        audit.HERE = extreme.HERE = components.HERE = target
        audit.run()
        extreme.main()
        components.run()
        for name in ("small.json", "extreme.json", "components.json"):
            output = (target / name).read_bytes()
            assert output == (HERE / name).read_bytes(), name
            print(sha256(output).hexdigest(), name)


if __name__ == "__main__":
    run()
