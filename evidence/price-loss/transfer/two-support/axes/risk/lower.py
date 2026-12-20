from frame import HERE
from make import make
from hashlib import sha256
import gzip
import argparse
raw=make()
data=raw.splitlines()
row=data[519].split()
assert row[486]==b"62.226"
row[486]=b"62.215"
data[519]=b" ".join(row)
result=b"\n".join(data)+b"\n"
assert result!=raw
dest=HERE/"lowest.in.gz"
cli=argparse.ArgumentParser()
cli.add_argument("--create",action="store_true")
if cli.parse_args().create and not dest.exists():
    dest.write_bytes(gzip.compress(result,mtime=0))
assert gzip.decompress(dest.read_bytes())==result
print(sha256(result).hexdigest())
