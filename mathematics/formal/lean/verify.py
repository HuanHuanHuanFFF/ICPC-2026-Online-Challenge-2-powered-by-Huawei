#!/usr/bin/env python3
"""Build the pinned library and check the axiom closures of its certified declarations."""
from pathlib import Path
import re
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
STANDARD_AXIOMS = {"propext", "Classical.choice", "Quot.sound"}
modules = sorted((HERE / "CF2291A").glob("*.lean"))
for p in [HERE / "CF2291A.lean", *modules]:
    source = p.read_text(encoding="utf-8")
    if re.search(r"\b(?:sorry|admit|sorryAx)\b|(?m:^\s*(?:(?:private|protected|local|scoped|unsafe)\s+)*(?:axiom|axioms|constant)\s+)", source):
        raise SystemExit(f"Forbidden proof escape in {p.name}")

certs = [ln.strip() for ln in (HERE / "certified.txt").read_text(encoding="utf-8").splitlines()
         if ln.strip() and not ln.startswith("#")]
if not certs:
    raise SystemExit("No certified declarations registered.")
if len(set(certs)) != len(certs) or any(not re.fullmatch(r"[A-Za-z_][\w.']+", n) for n in certs):
    raise SystemExit("Invalid certificate names")
subprocess.run(["lake", "build"], cwd=HERE, check=True)
with tempfile.TemporaryDirectory() as d:
    path = Path(d) / "AxiomCheck.lean"
    path.write_text("import CF2291A\n" + "".join(f"#print axioms {n}\n" for n in certs), encoding="utf-8")
    p = subprocess.run(["lake", "env", "lean", str(path)], cwd=HERE,
                       capture_output=True, text=True)
    if p.returncode:
        raise SystemExit(p.stdout + p.stderr)
    for name in certs:
        report = re.search(rf"'{re.escape(name)}' (depends on axioms:\s*\[([^\]]*)\]|does not depend on any axioms)", p.stdout)
        if not report:
            raise SystemExit(f"{name}: no axiom report\n{p.stdout}")
        actual = {x.strip() for x in (report[2] or "").split(",") if x.strip()}
        if actual - STANDARD_AXIOMS:
            raise SystemExit(f"{name}: extra assumptions: {sorted(actual - STANDARD_AXIOMS)}")
        print(report[0])
print(f"Verified {len(certs)} declarations.")
