"""Independent graph inventory and exact, read-only comparison with frozen evidence."""
from hashlib import sha256
from pathlib import Path
import csv
import json
import subprocess
import sys

root = Path(__file__).resolve().parent
if not __debug__:
    raise SystemExit("Enable assertions")
manifest = root/"SHA256SUMS"
for entry in manifest.read_text("utf-8").splitlines():
    digest, name = entry.split("  ", 1)
    assert sha256((root/name).read_bytes()).hexdigest() == digest, name
print("verified", sha256(manifest.read_bytes()).hexdigest())

for name, ext in [("tables", ".json"), ("affine", ".json"), ("physical", ".tsv")]:
    data = subprocess.check_output([sys.executable, "-B", root/(name+".py")])
    assert data.decode().splitlines() == (root/(name+ext)).read_text(encoding="utf-8").splitlines()
    print("matched", name)

rows = json.loads((root/"affine.json").read_bytes())
inventory = set()
for k in range(3, 7):
    for mask in range(1 << (k-1)):
        alpha = max(z.bit_count() for z in range(1 << k) if not (mask & z & (z >> 1)))
        if alpha == 3:
            inventory.add(format(mask, f"0{k-1}b")[::-1])
assert len(rows) == len(inventory) == 18 and {r["seams"] for r in rows} == inventory
for r in rows:
    if r["seams"] in ("1111", "11111"):
        assert r["attainable"] == {"1111": 72, "11111": 56}[r["seams"]]
        print(r["seams"], r["attainable"], "total", len(r["not_from_any_matching"]), "outside matching")
samples = list(csv.DictReader((root/"physical.tsv").read_text().splitlines(), delimiter="\t"))
assert len(samples) == len({(x["seams"], x["peak_mask"]) for x in samples}) == 592
assert sum(2 << int(x["k"]) for x in samples) == 44672
print(len(samples), "graph and table combinations, 44672 physical words")
