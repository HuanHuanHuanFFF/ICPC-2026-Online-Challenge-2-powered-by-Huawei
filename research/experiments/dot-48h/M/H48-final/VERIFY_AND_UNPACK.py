"""Verify this private M H48 source-preserving snapshot. With no arguments, reads only. A positional argument extracts the source bytes to a NEW folder; never runs the research checks."""
import argparse,hashlib,json,re
from pathlib import Path
if not __debug__:raise SystemExit('Please run without -O/PYTHONOPTIMIZE; Python assertions are required for verification.')
sha=lambda x:hashlib.sha256(x).hexdigest()
def safe(v):return isinstance(v,str)and re.fullmatch('[A-Za-z0-9_.-]{1,160}',v)and v not in('.','..')
def manifest(f):
 v={}
 for line in f.read_text().splitlines():
  h,k=line.split('  ',1);assert safe(k)and k not in v and re.fullmatch('[0-9a-f]{64}',h);v[k]=h
 return v
def split(b):
 mark=b'<!-- EXACT_SOURCE ';stop=b' -->\n';p=0
 while True:
  j=b.find(mark,p)
  if j<0:return
  i=b.index(stop,j);s=json.loads(b[j+len(mark):i]);p=i+len(stop);n=s['name'];assert safe(n)and isinstance(s['bytes'],int)and s['bytes']>=0
  if n.endswith('.py'):prefix=b'~~~~python\n';assert b[p:p+len(prefix)]==prefix;p+=len(prefix)
  x=b[p:p+s['bytes']];assert len(x)==s['bytes']and sha(x)==s['sha256'];p+=len(x)
  y=(b'\n~~~~'if n.endswith('.py')else b'')+b'\n<!-- END_EXACT_SOURCE -->\n';assert b[p:p+len(y)]==y;p+=len(y)
  yield n,x
def verify(top):
 files=manifest(top/'SHA256SUMS');assert {f.name for f in top.iterdir()}==set(files)|{'SHA256SUMS'}
 assert all(f.is_file()and not f.is_symlink()for f in top.iterdir())
 assert all(sha((top/k).read_bytes())==v for k,v in files.items())
 src={}
 for f in sorted(top.glob('M48S_*.md')):
  for n,x in split(f.read_bytes()):assert n not in src;src[n]=x
 assert {k:sha(x)for k,x in src.items()}==manifest(top/'SOURCE_SHA256SUMS')
 return src
def main():
 a=argparse.ArgumentParser(description=__doc__);a.add_argument('new_directory',nargs='?');s=a.parse_args();root=Path(__file__).resolve().parent;d=verify(root)
 print('All H48 whitelist files and',len(d),'original research source bytestrings verified; no included verifier ran.')
 if s.new_directory:
  dest=Path(s.new_directory);dest.mkdir(exist_ok=False)
  for n,b in sorted(d.items()):(dest/n).write_bytes(b)
  print('Exact source files restored to the new directory.')
if __name__=='__main__':main()
