"""Verify frozen bytes, then replay all four experiments into a temporary directory."""

from hashlib import sha256
import json
from pathlib import Path
from tempfile import TemporaryDirectory

import archive
import check
import envelope
import joint

HERE = Path(__file__).resolve().parent
REPO = HERE.parents[1]
OUT = ("small.json", "envelope.json", "joint.json", "archive.json")


def validate():
    if not __debug__:
        raise RuntimeError("Run without -O so that invariant checks are enabled.")
    for line in (HERE / "SHA256SUMS").read_text("utf8").splitlines():
        expected, path = line.split("  ", 1)
        assert sha256((REPO / path).read_bytes()).hexdigest() == expected, path
    print("source and evidence digests verified")
    with TemporaryDirectory(prefix="cf2291a-prefix-") as tmp:
        target = Path(tmp)
        archive.HERE = envelope.ROOT = joint.ROOT = target
        small = check.main()
        target.joinpath(OUT[0]).write_bytes((json.dumps(small, ensure_ascii=False, indent=2)+"\n").encode())
        envelope.main()
        joint.main()
        archive.main()
        for out in OUT:
            regenerated = (target / out).read_bytes()
            assert regenerated == (HERE / out).read_bytes(), out
            print(sha256(regenerated).hexdigest(), out)


if __name__ == "__main__":
    validate()
