#!/usr/bin/env python3
"""Independent parser and two native fee scorers for the recovered self-created CF2291A fixtures."""
from pathlib import Path
import hashlib,gzip,math,json,argparse
W=Path(__file__).resolve().parent
def milli(x):
 v,d,f=x.partition('.');return int(v)*1000+(int((f+'000')[:3])if d else 0)
def parse(raw):
 lines=iter(raw.decode('ascii').splitlines());n,L,B=map(int,next(lines).split());Q=[];O=[];p=[];q=[]
 for _ in range(n):
  a,b,c,d=next(lines).split();Q.append(milli(a));O.append(int(b));p.append(int(c));q.append(int(d))
 S=[[milli(z)for z in next(lines).split()]for _ in range(n)];R=[[milli(z)for z in next(lines).split()]for _ in range(n)]
 assert all(len(x)==n for x in S+R)
 E=[tuple(int(x)-1 for x in next(lines).split())for _ in range(int(next(lines)))];U=[tuple(int(x)-1 for x in next(lines).split())for _ in range(n)];assert next(lines,None) is None
 return n,L,B,Q,O,p,q,S,R,E,U
def score(data,w):
 n,L,B,Q,O,p,q,S,R,E,U=data;assert sorted(w)==list(range(n));pos={x:i for i,x in enumerate(w)}
 assert all(pos[a]<pos[b]for a,b in E)and all(a<=pos[j]<=b for j,(a,b)in enumerate(U))
 H=sum(Q)+sum(S[i][j]for i,j in zip(w,w[1:]));E_milli=sum(R[i][j]for i,j in zip(w,w[1:]))
 l=L;C=0
 for i in w:C+=p[i]*l+q[i]*O[i];l+=O[i]
 cap=sum(p);C2=L*cap+sum(o*t for o,t in zip(O,q))
 for i in w:cap-=p[i];C2+=O[i]*cap
 assert C==C2<=B
 den=sum(Q)+100000*(n-1);z=100*(H/den if den else 1)*math.exp(-C/B-E_milli/500000)
 return {'C':C,'H_milli':H,'R_milli':E_milli,'points':z}
def word(f):return [int(z)-1 for z in (W/f).read_bytes().split()]
def audit():
 cases=[('native-contact-31.in.gz',['native-contact-31.winner.word','native-contact-31.decoy.word']),('native-spaced-31.rebuilt.in.gz',['native-spaced-31.rebuilt.word']),('native-200-dominos.new.in.gz',['native-200-dominos.new.word'])]
 expected={'native-contact-31.in.gz':[54.55372450138972,58.561009773612014,57.92348711666756],'native-spaced-31.rebuilt.in.gz':[99.88706515603143,99.99999775799321],'native-200-dominos.new.in.gz':[36.787944117144235,67.52583772665203]};o={}
 for name,files in cases:
  raw=gzip.decompress((W/name).read_bytes());I=parse(raw);ans=[score(I,list(range(I[0])))]+[score(I,word(f))for f in files]
  assert len(ans)==len(expected[name]) and all(abs(a['points']-z)<1e-11 for a,z in zip(ans,expected[name]))
  o[name]={'raw_sha256':hashlib.sha256(raw).hexdigest(),'n':I[0],'native_edges':len(I[-2]),'budget':I[2],'word_order':['identity']+files,'metrics':ans}
 return o
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('--save',action='store_true');a=p.parse_args();s=json.dumps(audit(),indent=2)+'\n';print(s,end='')
 if a.save:(W/'parsed-native-fixtures.json').write_text(s)
