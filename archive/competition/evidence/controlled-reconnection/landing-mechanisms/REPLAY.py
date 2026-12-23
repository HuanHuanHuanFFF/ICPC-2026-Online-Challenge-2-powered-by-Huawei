"""Standalone private single-case reproducer. Exact integer cost uses a *reverse* suffix calculation, independent of the ancestral forward length update. Standard library; input accepts plain .in or .in.gz."""
from pathlib import Path
import argparse,sys,subprocess,tempfile,math,hashlib,os,json,collections,gzip,time
try:import resource
except ImportError:resource=None
H=lambda b:hashlib.sha256(b).hexdigest()
def fixed(s):
 if not b'.'in s:return int(s)*1000
 a,b=s.split(b'.');assert 0<=len(b)<=3;return int(a or b'0')*1000+int(b.ljust(3,b'0'))
class Case:
 def __init__(self,p):
  self.file=Path(p);b=self.file.read_bytes()
  if self.file.name.endswith('.gz'):b=gzip.decompress(b)
  self.sha=H(b);t=iter(b.split());self.n,self.L,self.B=map(int,(next(t),next(t),next(t)));n=self.n
  self.V=[tuple([fixed(next(t))]+[int(next(t))for j in range(3)])for i in range(n)];self.Q=sum(x[0]for x in self.V)
  self.S=[[fixed(next(t))for _ in range(n)]for j in range(n)];self.R=[[fixed(next(t))for _ in range(n)]for j in range(n)]
  self.edges=[(int(next(t)),int(next(t)))for _ in range(int(next(t)))];self.win=[(int(next(t)),int(next(t)))for j in range(n)];assert next(t,None)is None
 def score(self,raw):
  try:p=[int(t)for t in raw.strip().split()]
  except ValueError:return {'valid':False,'score':0.,'reason':'bad token'}
  n=self.n
  if len(p)!=n or sorted(p)!=list(range(1,n+1)):return {'valid':False,'score':0.,'reason':'not a permutation'}
  rank={a:i for i,a in enumerate(p,1)}
  if any(not l<=rank[i]<=r for i,(l,r)in enumerate(self.win,1)):return {'valid':False,'score':0.,'reason':'position window'}
  if any(rank[u]>=rank[v]for u,v in self.edges):return {'valid':False,'score':0.,'reason':'precedence'}
  suffix=0;c=0
  for a in reversed(p):
   _,o,price,q=self.V[a-1];c+=o*(q+suffix);suffix+=price
  c+=self.L*suffix;info={'cost':c,'budget':self.B}
  if c>self.B:return {**info,'valid':False,'score':0.,'reason':'budget'}
  g=self.Q+sum(self.S[a-1][b-1]for a,b in zip(p,p[1:]));r=sum(self.R[a-1][b-1]for a,b in zip(p,p[1:]));den=100000*(n-1)+self.Q
  s=(100.*g/den if den else 100.)*math.exp(-(c/self.B+0.000002*r));return {**info,'valid':True,'score':s,'quality_milli':g,'risk_milli':r}
def run(src,case,word):
 if resource is None:raise SystemExit('For the strict CPU/memory replay use WSL/Linux; --word scoring works in native Windows Python.')
 src=Path(src);case=Path(case);B=case.read_bytes()
 if case.name.endswith('.gz'):B=gzip.decompress(B)
 c=Case(case);q=H(src.read_bytes())
 def hard():
  resource.setrlimit(resource.RLIMIT_CPU,(5,5));resource.setrlimit(resource.RLIMIT_AS,(256<<20,256<<20));resource.setrlimit(resource.RLIMIT_CORE,(0,0))
 with tempfile.TemporaryDirectory()as d:
  f=Path(d)/'solver';subprocess.run(['g++','-std=gnu++23','-O2','-pipe',src,'-o',f],check=True);t=time.monotonic();p=subprocess.run([f],input=B,stdout=subprocess.PIPE,stderr=subprocess.PIPE,preexec_fn=hard,timeout=90)
  out=c.score(p.stdout);out.update({'source_sha256':q,'input_sha256':c.sha,'stdout_sha256':H(p.stdout),'returncode':p.returncode,'wall_seconds':time.monotonic()-t})
  if word:Path(word).write_bytes(p.stdout)
  return out
if __name__=='__main__':
 a=argparse.ArgumentParser();a.add_argument('input');g=a.add_mutually_exclusive_group(required=True);g.add_argument('--word');g.add_argument('--source');a.add_argument('--save-word');z=a.parse_args();c=Case(z.input)
 if z.word:
  b=Path(z.word).read_bytes();o={**c.score(b),'input_sha256':c.sha,'word_sha256':H(b)}
 else:o=run(z.source,z.input,z.save_word)
 print(json.dumps(o,ensure_ascii=False,indent=2));sys.exit(not(o['valid']and o.get('returncode',0)==0))
