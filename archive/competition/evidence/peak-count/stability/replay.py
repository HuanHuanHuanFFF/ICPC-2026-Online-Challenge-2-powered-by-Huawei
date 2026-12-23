"""Raw artifact checks and independent serial replay."""
from hashlib import sha256
from pathlib import Path
import subprocess
import sys


if __name__=="__main__":
    root=Path(__file__).resolve().parent
    checks=(root/"SHA256SUMS").read_text(encoding="utf-8").splitlines()
    for line in checks:
        expected,name=line.split("  ",1)
        if sha256((root/name).read_bytes()).hexdigest()!=expected:
            raise ValueError(name+" checksum mismatch")
    print(len(checks),"files verified",flush=True)
    for stem in ["stars","native","overlap","audit"]:
        actual=subprocess.run([sys.executable,"-B",stem+".py"],text=True,cwd=root,
                              stdout=subprocess.PIPE,encoding="utf-8",check=True)
        if actual.stdout!=(root/(stem+".txt")).read_text(encoding="utf-8"):
            raise ValueError(stem+" replay mismatch")
        print(stem,"OK",flush=True)
