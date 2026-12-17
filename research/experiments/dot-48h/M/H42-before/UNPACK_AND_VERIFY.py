"""Verify exact, privately archived research source bytes; optional extraction to a NEW directory. Does not execute archived verifiers."""
import argparse,hashlib,json,re
from pathlib import Path
def sha(b):return hashlib.sha256(b).hexdigest()
def safe(s):return isinstance(s,str)and re.fullmatch(r"[A-Za-z0-9_.-]{1,160}",s)and s not in(".","..")
def read_bundle(buf):
 prefix=b'<!-- EXACT_SOURCE ';ending=b' -->\n';pos=0
 while True:
  idx=buf.find(prefix,pos)
  if idx<0:break
  edge=buf.index(ending,idx)+len(ending);spec=json.loads(buf[idx+len(prefix):edge-len(ending)])
  name=spec['name'];assert safe(name)and spec['bytes']>=0
  start=edge
  if name.endswith(('.py','.json')):
   fence=b'~~~~'+(b'python'if name.endswith('.py')else b'json')+b'\n';assert buf[start:start+len(fence)]==fence;start+=len(fence)
  end=start+spec['bytes'];raw=buf[start:end];assert len(raw)==spec['bytes']and sha(raw)==spec['sha256']
  suffix=(b'\n~~~~'if name.endswith(('.py','.json'))else b'')+b'\n<!-- END_EXACT_SOURCE -->\n'
  assert buf[end:end+len(suffix)]==suffix
  yield name,raw;pos=end+len(suffix)
def verify(top):
 top=Path(top);manifest={}
 for line in (top/'SOURCE_SHA256SUMS').read_text().splitlines():
  h,name=line.split('  ',1);assert safe(name)and name not in manifest and re.fullmatch('[0-9a-f]{64}',h);manifest[name]=h
 result={}
 for f in sorted(top.glob('M42S_*.md')):
  for name,raw in read_bundle(f.read_bytes()):assert name not in result;result[name]=raw
 assert {k:sha(v)for k,v in result.items()}==manifest
 return result
def main():
 ap=argparse.ArgumentParser(description=__doc__);ap.add_argument('new_directory',nargs='?');s=ap.parse_args();root=Path(__file__).resolve().parent
 table=root/'SHA256SUMS'
 for line in table.read_text().splitlines():
  h,fn=line.split('  ',1);assert safe(fn)and sha((root/fn).read_bytes())==h
 result=verify(root);print('Verified archive and',len(result),'original source files; no included script was executed.')
 if s.new_directory:
  dest=Path(s.new_directory);dest.mkdir(exist_ok=False)
  for name,raw in sorted(result.items()):(dest/name).write_bytes(raw)
  print('Restored exact source bytes to the newly created directory.')
if __name__=='__main__':main()
