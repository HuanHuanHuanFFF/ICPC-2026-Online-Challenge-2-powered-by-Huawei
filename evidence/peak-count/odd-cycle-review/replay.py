"""Verify all review inputs and replay serially without changing any files."""
from hashlib import sha256
from pathlib import Path
import subprocess
import sys


if __name__=="__main__":
    root=Path(__file__).resolve().parent
    entries=(root/"SHA256SUMS").read_text(encoding="utf-8").splitlines()
    for line in entries:
        checksum,name=line.split("  ",1)
        if sha256((root/name).read_bytes()).hexdigest()!=checksum:
            raise ValueError(f"SHA-256 mismatch for {name}")
    print(f"checked {len(entries)} files",flush=True)
    for task in ("readback","directions","five","flow","profile"):
        actual=subprocess.run([sys.executable,"-B",task+".py"],text=True,
                              stdout=subprocess.PIPE,encoding="utf-8",cwd=root,check=True)
        if actual.stdout!=(root/(task+".txt")).read_text(encoding="utf-8"):
            raise ValueError(f"output mismatch for {task}")
        print(task,"OK",flush=True)
