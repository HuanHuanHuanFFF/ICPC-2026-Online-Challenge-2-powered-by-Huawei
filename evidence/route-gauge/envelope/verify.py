"""Read the named original inputs and require reproduction of all retained text."""
from hashlib import sha256
from pathlib import Path
import subprocess
import sys

HERE=Path(__file__).resolve().parent
CHECKS=(
    ("check.py","results.txt"),
    ("equal_audit.py","equal.txt"),
    ("markers_audit.py","markers.txt"),
    ("no_risk.py","no-risk.txt"),
    ("closed_fixture.py","closed-fixture.txt"),
    ("closed_read.py","closed-read.txt"),
    ("closed.py","closed.txt"),
    ("closed5.py","closed5.txt"),
)

if __name__=="__main__":
    assert __debug__
    for line in (HERE/"SHA256SUMS").read_text(encoding="utf-8").splitlines():
        digest,name=line.split("  ",1)
        assert sha256((HERE/name).read_bytes()).hexdigest()==digest,name
    print("manifest OK",flush=True)
    for script,record in CHECKS:
        proc=subprocess.run([sys.executable,"-B",script],cwd=HERE,capture_output=True,text=True)
        if proc.returncode!=0:
            raise SystemExit(proc.stderr)
        assert proc.stdout==(HERE/record).read_text(encoding="utf-8"),record
        print(script,"OK",flush=True)
