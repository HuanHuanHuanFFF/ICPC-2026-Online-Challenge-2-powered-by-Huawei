"""Read-only check of all native examples; --seal updates the checksum manifest."""
from hashlib import sha256
from pathlib import Path
from subprocess import check_output
import json
import sys


ROOT = Path(__file__).resolve().parent


if __name__ == "__main__":
    if not __debug__ or sys.argv[1:] not in ([], ["--seal"]):
        raise ValueError("Use default Python and no flags to verify")
    judge = ROOT.parents[2]/"structural-discovery"/"scripts"/"judge.py"
    assert sha256(judge.read_bytes()).hexdigest() == (
        "90d7a1f7b57c88c4ea7b7c8137cc6abfa48af41fc3c382b3a81d90dafaff98d3")
    file = ROOT/"SHA256SUMS"
    listing = "".join(
        f"{sha256(p.read_bytes()).hexdigest()}  {p.name}\n"
        for p in sorted(ROOT.iterdir(), key=lambda x: x.name) if p.is_file() and p != file
    )
    if not sys.argv[1:]:
        assert file.read_text(encoding="ascii") == listing
    actual = check_output([sys.executable, "-B", str(ROOT/"cases.py")], text=True)
    rows = json.loads((ROOT/"report.json").read_text(encoding="utf-8-sig"))
    assert json.loads(actual) == rows
    assert len(rows) == 14 and sum(t["calls"] for t in rows) == 3256
    assert sum(t["checked_counts"] for t in rows) == 1822246
    assert all(t["critical_gap_floor_1e12"] >= 156 for t in rows)
    assert not any(t["close_bad"] for t in rows[:-1])
    close = rows[-1]["close_bad"]
    assert len(close) == 4 and all(y[0] < v[0] for _, y, v in close)
    assert sum(y[1] == v[1] for _, y, v in close) == 3
    if sys.argv[1:]:
        file.write_bytes(listing.encode("ascii"))
    print("physical", len(rows), "files", len(listing.splitlines()),
          "SHA256SUMS", sha256(file.read_bytes()).hexdigest())
