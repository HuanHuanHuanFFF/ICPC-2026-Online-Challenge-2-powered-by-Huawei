"""Compile the prescribed-sequence theorem against the adjacent source."""
from hashlib import sha256
import os
from pathlib import Path
import subprocess
import sys
from tempfile import TemporaryDirectory

here = Path(__file__).resolve().parent
lean = sys.argv[1] if len(sys.argv) == 2 else "lean"
with TemporaryDirectory(prefix="ternary-trace-") as temp:
    for source in [here.parent/"interpolation"/"Barrier.lean", here/"Terrace.lean"]:
        content = source.read_bytes()
        print(source.name, sha256(content).hexdigest(), flush=True)
        (Path(temp)/source.name).write_bytes(content)
    for args in [["--version"], ["-j1", "-o", "Barrier.olean", "Barrier.lean"],
                 ["-j1", "Terrace.lean"]]:
        subprocess.run([lean, *args], cwd=temp, check=True, env={**os.environ, "LEAN_PATH": temp})
