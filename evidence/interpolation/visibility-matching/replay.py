"""Read-only replay of the isolated two-contact certificates."""
from pathlib import Path
from hashlib import sha256
import re
import subprocess
import sys

HERE=Path(__file__).resolve().parent
SCRIPTS=("initial","payment","check","four","layers","neighbors","native","native_check")


def check():
    files=set()
    for row in (HERE/"SHA256SUMS").read_text("ascii").splitlines():
        h,name=row.split("  ",1)
        assert name not in files and sha256((HERE/name).read_bytes()).hexdigest()==h,name
        files.add(name)
    assert "../../seam-amplitude/audit.py" in files
    assert all(name+".py" in files for name in SCRIPTS)
    assert sum(name.endswith(".in.gz") for name in files)==8
    for page in HERE.glob("*.md"):
        for link in re.findall(r"\]\(([^)]+)\)",page.read_text(encoding="utf8")):
            assert "://" in link or (HERE/link.split("#")[0]).exists(),link
    return len(files)


if __name__=="__main__":
    if not __debug__ or sys.version_info<(3,10):
        raise SystemExit("Python 3.10+ without -O required")
    files=check()
    print("SHA-256 OK",files,flush=True)
    for name in SCRIPTS:
        r=subprocess.run([sys.executable,"-B",name+".py"],stdout=subprocess.PIPE,cwd=HERE)
        if r.returncode:
            sys.stdout.buffer.write(r.stdout)
            r.check_returncode()
        print(name,"OK",flush=True)
    assert check()==files
    print("All fixed checks passed")
