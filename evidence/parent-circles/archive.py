"""Read only the 20 hashed private, self-generated REC files. No extraction."""
from csv import DictReader
from hashlib import sha256
from pathlib import Path
from zipfile import ZipFile

ROOT = Path(__file__).resolve().parent
RAW = ROOT.parent / "structural-discovery" / "raw"
ARCHIVE = "7dd2ec4c835e5c070c5fb05f654ebcb18672a2f6509fdf2e5f5347698bd87f6b"


def records(path):
    assert sha256(Path(path).read_bytes()).hexdigest() == ARCHIVE
    with (RAW / "archive_manifest.tsv").open(encoding="utf-8") as f:
        hashes = {z["path"]: z["sha256"] for z in DictReader(f, delimiter="\t")}
    with ZipFile(path) as z:
        def read(name):
            raw = z.read("recdata/" + name)
            assert sha256(raw).hexdigest() == hashes["recdata/" + name]
            return raw.decode("ascii")
        for j in range(10):
            orders = [tuple(map(int, line.split()[2:])) for line in read(f"{j}.log").splitlines()
                      if line.startswith("REC ")]
            last = tuple(map(int, read(f"{j}.out").split()))
            if orders[-1] != last:
                orders.append(last)
            assert all(sorted(row) == list(range(1, len(last)+1)) for row in orders)
            for t, (p, q) in enumerate(zip(orders, orders[1:]), 1):
                yield j, t, p, q
