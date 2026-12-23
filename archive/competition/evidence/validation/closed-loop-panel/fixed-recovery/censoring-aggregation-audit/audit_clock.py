#!/usr/bin/env python3
"""Scope audit of historical nested clocks; all measurements come from read-only old receipts."""
import base64,collections as C,hashlib,io,itertools as I,json,statistics as Stats,sys,tarfile,zlib
from decimal import Decimal as D,getcontext
from fractions import Fraction as F
from pathlib import Path
getcontext().prec=48
TAR='881a4a2b322d5bddcf5f668d544bb4d4bd3a79ac5daae15e23ff407f977643ea'
OLD='0257c6176d6faabef8db74312c40ec354eea0086a533f7f3f8b151f4b69857f2'
NEW='7170ce13e1634410ed5a314dfc3690c0645c733cf79fd3f83267dd3e6dbcb84b'
b=(base64.b64decode(sys.stdin.buffer.read(230280),validate=True) if sys.argv[1]=='--stream' else Path(sys.argv[1]).read_bytes())
hash=lambda b:hashlib.sha256(b).hexdigest()
assert hash(b)==TAR
p='evidence/validation/closed-loop-panel/fixed-recovery/'
with tarfile.open(fileobj=io.BytesIO(b),mode='r:gz') as t:
    O=t.extractfile(p+'old-truncated-exact.jsonl.gz').read()
    N=t.extractfile(p+'new-raw.jsonl').read()
assert hash(O)==OLD and hash(N)==NEW
z=zlib.decompressobj(31); O=z.decompress(O)
assert not z.eof and O.endswith(b'\n') and N.endswith(b'\n')
read=lambda b:[json.loads(x,parse_float=D) for x in b.splitlines()]
new=read(N);old=read(O)
key=lambda x:(x['case'],str(x['seed']),x['arm'])
X={key(r):r for r in old};Y={key(r):r for r in new}
assert len(X)==len(old)==232 and len(Y)==len(new)==203 and all('process' not in r for r in old) and all('process' in r for r in new)
FRESH={k:v for k,v in Y.items() if k not in X};DUP=set(X)&set(Y)
assert len(FRESH)==200 and len(DUP)==3
ELF='05e99a193a32eac5c9ce5be6abbca394f3b7a38655d79b54ddd9291a819f248b'
assert all(r['binary_sha256']==ELF and r['work']['requested']==r['work']['actual']==r['budget']==r['contact']['nativeWork']==15000000 for r in old+new)
prg=lambda r:1000*D(r['work']['elapsedCPU']); cpu=lambda r:D(r['process']['cpu_ms']); wall=lambda r:D(r['process']['wall_ms'])
def shape(v):return dict(n=len(v),min=str(min(v)),median=str(Stats.median(v)),max=str(max(v)))
def dec(v):return str(D(v.numerator)/D(v.denominator))
def mean(v):return sum(map(F,v),F(0))/len(v)
def compare(rec,S,a,b):
    dx={k:[m(rec[k+(a,)])-m(rec[k+(b,)]) for m in (prg,cpu,wall)] for k in sorted(S)}
    M=[mean([v[i] for v in dx.values()]) for i in range(3)]
    return dx,M
def sg(x,t=D(0)):return 'W' if x>t else 'L' if x<-t else 'T'
def tab(dx,e=0):
    r={}
    for i,j in [(0,1),(1,2),(0,2)]:
        c=C.Counter(sg(v[i],D(e))+sg(v[j],D(e)) for v in dx.values())
        r[f'{i}-{j}']={'directions':dict(c),'strict_opposites':c['WL']+c['LW']}
    return r
dups=[]
for g,s,a in sorted(DUP):
    u,v=X[g,s,a],Y[g,s,a]
    assert u['input_sha256']==v['input_sha256'] and u['past_sha256']==v['past_sha256']
    assert u['words']['final']==v['final_word'] and u['check']['final']==v['score']
    assert {k:x for k,x in u['work'].items() if k!='elapsedCPU'}=={k:x for k,x in v['work'].items() if k!='elapsedCPU'}
    dups.append(dict(graph=g,seed=s,arm=a,old_prog_cpu_ms=str(prg(u)),new_prog_cpu_ms=str(prg(v)),
                     new_external_cpu_ms=str(cpu(v)),same_prog_metric_delta_ms=str(prg(v)-prg(u))))
S0={a:{(g,s) for g,s,i in FRESH if i==a} for a in (1,4,6)}
CORE=set.intersection(*S0.values());assert len(CORE)==66 and len(S0[4]&S0[6])==67
R={}; d_all={}; d_x3={}
for a,b in [(4,6),(4,1),(6,1)]:
    S=S0[a]&S0[b]
    V,M=compare(FRESH,S,a,b); V3,M3=compare(FRESH,CORE,a,b)
    d_all[a,b]=M; d_x3[a,b]=M3
    e=V.keys()-CORE
    assert all(tab(V,i)[key]['strict_opposites']==0 for i in ('0','0.001','0.002') for key in ('0-1','1-2','0-2'))
    R[f'{a}-{b}']=dict(all_n=len(S),core_n=len(CORE),
        all_mean_ms=list(map(dec,M)),common_complete_triples_mean_ms=list(map(dec,M3)),signed_pairwise_zero_tol=tab(V,'0'), signed_pairwise_2us_tol=tab(V,'0.002'),
        extra_pair=[dict(graph=g,seed=s,paired_delta_ms=list(map(str,V[g,s]))) for g,s in sorted(e)])
def chain(X):return [X[4,1][i]-X[4,6][i]-X[6,1][i] for i in range(3)]
assert chain(d_x3)==[F(0)]*3
assert len({v for v in chain(d_all) if v!=0})==3
out=dict(metric_order=['program_clock_cpu_ms','process_cpu_ms','process_wall_ms'],history={'old_uninstrumented_outer_n':len(X),'new_outer_n':len(Y),'new_unique_n':len(FRESH)},
    program_to_process_cpu_gap_ms=shape([cpu(r)-prg(r) for r in new]),process_cpu_to_wall_gap_ms=shape([wall(r)-cpu(r) for r in new]),
    repeat_controls=dups,comparisons=R,closure_4m1_minus_4m6_minus_6m1_ms=list(map(dec,chain(d_all))),
    closure_at_common_triples=list(map(dec,chain(d_x3))))
print(json.dumps(out,indent=2))
