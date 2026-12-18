"""Verify current baseline fingerprint and frozen proof-kit integrity, offline."""
import csv
import hashlib
import json
import shutil
import subprocess
import sys
import tempfile
import zipfile
from pathlib import Path

root = Path(__file__).resolve().parent.parent
with (root / "solvers/catalog.tsv").open() as f:
    rows = list(csv.DictReader(f, delimiter="\t"))
for row in rows:
    artifact = root / row["path"]
    assert hashlib.sha256(artifact.read_bytes()).hexdigest() == row["sha256"], row["path"]

kit = root / "evidence/controlled-reconnection/landing-mechanisms/REPLAY-PACK.zip"
with zipfile.ZipFile(kit) as z:
    assert z.testzip() is None, "broken standalone proof/replay kit"

negative = root / "evidence/structural-discovery/trailbank/tests/gate.py"
with tempfile.TemporaryDirectory() as tmp:
    scratch = Path(tmp)
    (scratch / "tests").mkdir()
    shutil.copyfile(negative, scratch / "tests/gate.py")
    subprocess.run([sys.executable, str(scratch / "tests/gate.py")], check=True, capture_output=True)
    got = json.loads((scratch / "tests/gate-proof.json").read_text())
    assert got["anchor_only_words"] == [] and got["responsibility1_best"] == 400
    assert got["two_parent_max"] == 280, "closed-pool negative control changed"
print(f"{len(rows)} exact sources; replay kit CRC; structure counterexample verified")
