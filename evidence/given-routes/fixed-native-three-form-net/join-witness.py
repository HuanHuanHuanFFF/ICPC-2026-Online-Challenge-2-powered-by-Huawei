#!/usr/bin/env python3
"""Join the 8+8 pinned immutable private blob payloads; also accepts the two complete local XZ originals."""
from pathlib import Path
from hashlib import sha1,sha256
import json,lzma,sys
def verify(x,ref):
 assert len(x)==ref['bytes'] and sha256(x).hexdigest()==ref['sha256'] and sha1(b'blob '+str(len(x)).encode()+b'\0'+x).hexdigest()==ref['git_blob']
def main(source,dest):
 r=json.loads(Path(__file__).with_name('fixed-root-disk-blobs.json').read_text());dest.mkdir(exist_ok=True)
 for lab,w in r.items():
  fn=f'conj{lab}.witness.xz'
  if (source/fn).is_file():xz=(source/fn).read_bytes()
  else:
   v=[]
   for f in w['parts']:
    name=next((source/n for n in (f['file'],f['git_blob'])if(source/n).is_file()),None);assert name is not None,f
    part=name.read_bytes();verify(part,f);v.append(part)
   xz=b''.join(v)
  verify(xz,w['xz']);verify(lzma.decompress(xz),w['canonical_jsonl'])
  out=dest/fn
  if out.exists():assert out.read_bytes()==xz
  else:out.write_bytes(xz)
  print(lab,'verified every byte of',w['canonical_jsonl']['bytes'],'bytes of canonical JSON-lines')
if __name__=='__main__':main(Path(sys.argv[1]),Path(sys.argv[2]))
