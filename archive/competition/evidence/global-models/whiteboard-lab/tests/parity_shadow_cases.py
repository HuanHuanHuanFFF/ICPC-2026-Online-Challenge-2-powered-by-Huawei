#!/usr/bin/env python3
from paid import *
import gzip
R=LAB/'raw';X=BUILD/'parity-shadow-controls';X.mkdir(exist_ok=True)
def case(n,kind,seed):
 r=random.Random(seed);P=list(range(1,n+1));r.shuffle(P);q=[];O=[];P0=[];D=1;ar=[];win=[None]*n
 for j,u in enumerate(P):
  if kind=='global':
   win[u-1]=(j//2*2+1,j//2*2+2)
  else:win[u-1]=(max(1,j+1-(r.randrange(2,6)if kind%3 else n)),min(n,j+1+(r.randrange(2,6)if kind%3 else n)))
  if j and kind!='global'and kind%3 and r.random()<.3:ar.append((P[r.randrange(j)],u))
 for j in range(n):q.append(0 if kind=='global'else r.randrange(0,501));O.append(0 if kind=='global'else r.randrange(50));P0.append(1 if kind=='global'else 1+r.randrange(40))
 G=[[0 if kind=='global'else r.randrange(100001)for _ in P]for _ in P];rx=[[0 if kind=='global'else r.randrange(1001)for _ in P]for _ in P]
 if kind=='global':
  for h in range(n//2-1):
   a,b,c,d=[v-1 for v in P[2*h:2*h+4]];G[b][c]=75000;G[a][d]=100000
 fee=sum(D*x+o for x,o in zip(P0,O));s=0
 for j in P:u=j-1;fee+=s*P0[u];s+=O[u]
 B=1000000 if kind=='global'else fee+(0 if kind%3==0 else r.randrange(4000));fmt=lambda z:str(z//1000)if z%1000==0 else f'{z//1000}.{z%1000:03}';raw=('\n'.join([f'{n} {D} {B}',*(f'{fmt(q[k])} {O[k]} {P0[k]} 1'for k in range(n)),*(' '.join(map(fmt,x))for x in G),*(' '.join(map(fmt,x))for x in rx),str(len(ar)),*(f'{u} {v}'for u,v in ar),*(f'{l} {h}'for l,h in win)])+'\n').encode();return raw,P
def parse(w):return (' '.join(map(str,w))+'\n').encode()
def run():
 ex=BUILD/'parity-shadow';checks=roots=closures=sec=bad=0;big=[]
 with LOCK.open('a+')as l:
  fcntl.flock(l,fcntl.LOCK_EX)
  for i in range(100):
   n=4+i%13;raw,P=case(n,i,72475+712*i);f=X/'tiny.in';f.write_bytes(raw);w=X/'tiny.word';w.write_bytes(parse(P));rr=subprocess.run([ex,w,'--literal'],input=raw,capture_output=True,preexec_fn=limits,timeout=30);assert rr.returncode==0,(i,rr.returncode,rr.stderr);d=sc.Case(f)
   for a in json.loads(rr.stdout):
    assert a['positive_source'];x=P[:]
    for j in a['selected_positions']:x[j],x[j+1]=x[j+1],x[j]
    p=d.score(parse(x));assert p['valid']==bool(a['selected_is_hard'])and abs(p['score']-a['selected_points_or_zero'])<1e-10;checks+=a['small_words'];roots+=1;closures+=a['root_certified'];sec+=a['selected_certified'];bad+=not p['valid']
 for n in [10,500]:
  with LOCK.open('a+')as l:
   fcntl.flock(l,fcntl.LOCK_EX)
   if time.time()>STOP-60:raise RuntimeError('hard stop')
   raw,P=case(n,'global',815668+n);f=X/f'joint-{n}.in';f.write_bytes(raw);w=X/f'joint-{n}.word';w.write_bytes(parse(P));r=subprocess.run([ex,w]+(['--literal']if n==10 else []),input=raw,capture_output=True,preexec_fn=limits,timeout=60);assert r.returncode==0,(r.returncode,r.stderr);d=sc.Case(f);x=json.loads(r.stdout)[0];assert x['all_hard']and x['legal_switches']==len(x['selected_positions'])==n//2 and x['selected_certified']and x['selected_tangent_maximizers_capped_at_two']==1
   rootscore=d.score(parse(P))['score'];allw=P[:];single=[]
   for j in x['selected_positions']:
    ww=P[:];ww[j],ww[j+1]=ww[j+1],ww[j];single.append(d.score(parse(ww))['score']);allw[j],allw[j+1]=allw[j+1],allw[j]
   opt=d.score(parse(allw));assert max(single)<rootscore<opt['score']and abs(opt['score']-x['selected_points_or_zero'])<1e-9;dst=R/f'parity-shadow-joint-{n}.in.gz';dst.write_bytes(gzip.compress(raw,mtime=0));big.append(dict(n=n,source_sha256=sha(raw),gzip_sha256=sha(dst.read_bytes()),root=P,root_points=rootscore,maximum_of_all_single_swaps=max(single),all_swaps_joint_points=opt['score'],actual_gain=opt['score']-rootscore,unique_best_in_chart=True,original_fee=opt['cost'],real_budget=d.B));print('joint',n,rootscore,max(single),opt['score'],flush=True)
 rec=dict(small_inputs=100,small_charts=roots,independent_literal_words=checks,root_fully_closed=closures,chosen_endpoint_fully_closed=sec,overbudget_shadow_word=bad,positive_controls=big,runner_sha256=sha(Path(__file__).read_bytes()),native_sha256=sha(ex.read_bytes()));(R/'parity-shadow-fixtures.json').write_text(json.dumps(rec,separators=(',',':'))+'\n')
if __name__=='__main__':run()
