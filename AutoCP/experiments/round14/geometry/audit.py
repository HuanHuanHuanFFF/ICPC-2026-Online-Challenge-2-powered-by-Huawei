from pathlib import Path as P
from hashlib import sha256
import csv,re,math
import numpy as np
pattern=re.compile(r'^(\w+) (\d+)-(\w+) ([.\d]+) wall=([.\d]+)',re.M)
refs={'0-'+line.split()[0]:float(line.split()[2]) for line in P('../../control/reference.txt').read_text().splitlines()}
for f in [P('../ref.log'),P('ref.log')]:
    for a,i,c,points,w in pattern.findall(f.read_text()):refs[f'{i}-{c}']=float(points)
base=P('../../..');cases={};samples=[]
def verify(i,c,out):
    key=f'{i}-{c}'
    if key not in cases:
        v=np.fromfile(base/f'bench{key}.in',sep=' ')
        n,L,B=map(int,v[:3]);v=v[3:]
        jobs=v[:n*4].reshape(n,4);v=v[n*4:]
        Q=int(np.rint(1000*jobs[:,0]).sum());O,P0,T=jobs[:,1:].astype(np.int64).T
        S,R=np.rint(1000*v[:n*n*2]).astype(np.int64).reshape(2,n,n);v=v[n*n*2:]
        m=int(v[0]);v=v[1:].astype(np.int64)-1
        edges=v[:2*m].reshape(m,2);lo,hi=v[2*m:].reshape(n,2).T
        cases[key]=(n,L,B,Q,O,P0,T,S,R,edges,lo,hi)
    n,L,B,Q,O,P0,T,S,R,edges,lo,hi=cases[key]
    a=np.fromfile(out,sep=' ',dtype=np.int64)-1
    assert len(a)==n and np.array_equal(np.sort(a),np.arange(n))
    pos=np.argsort(a)
    assert (pos>=lo).all() and (pos<=hi).all()
    assert (pos[edges[:,0]]<pos[edges[:,1]]).all()
    fee=int(L*P0.sum()+O@T+np.cumsum(O[a])[:-1]@P0[a[1:]])
    assert fee<=B
    g=Q+int(S[a[:-1],a[1:]].sum());r=int(R[a[:-1],a[1:]].sum())
    value=100*g/(Q+100000*(n-1))*math.exp(-fee/B-.000002*r)
    return fee,g,r,value
for f in sorted(P('.').glob('*.log')):
    for a,i,c,points,w in pattern.findall(f.read_text()):
        key=f'{i}-{c}';out=P(f'{a}-{i}{c}.out')
        if a!=f.stem:continue
        fee,g,r,x=verify(i,c,out)
        assert abs(x-float(points))<1e-8,(a,key,x,points)
        src=sha256(P(a+'.cpp').read_bytes()).hexdigest() if a!='ref' else 'external'
        row=[a,key,x,refs[key],x-refs[key],w,fee,g,r,src,sha256(out.read_bytes()).hexdigest()]
        samples.append(row)
with P('evidence.csv').open('w',newline='') as fd:
    w=csv.writer(fd);w.writerow(['source','instance','score','v21','delta','wall','fee','g_x1000','r_x1000','source_sha256','out_sha256']);w.writerows(samples)
for alg in sorted({a[0] for a in samples}):
    d=[a[4] for a in samples if a[0]==alg]
    print(f'{alg:10} {len(d):2} {sum(d):.7f} {sum(x>1e-8 for x in d)}/{sum(abs(x)<1e-8 for x in d)}/{sum(x< -1e-8 for x in d)}')
rows={(a,k):x for a,k,x,*_ in samples}
if ('b2a','3-cost') in rows:
    ds=[]
    for i in range(4):
        k=f'{i}-cost';control=sum(rows['g0'+j,k] for j in 'ab')/2
        candidate=sum(rows['b2'+j,k] for j in 'ab')/2
        ds.append(candidate-control)
        print(k,'g0',round(control,6),'b2',round(candidate,6),'delta',round(ds[-1],6),'vsV21',round(candidate-refs[k],6))
    print('paired total',sum(ds),'without best',sum(ds)-max(ds))
for c in ['wide','mix','risk','cost']:
    d=[v[4] for v in samples if v[0]=='b2' and v[1].endswith(c)]
    print('b2',c,round(sum(d),7),len(d))
print('verified',len(samples),'outputs')
for alg in ('b2','m2'):
    for suffix in (('',),('a','b'),('','a','b')):
        d=[];e=[]
        for i in range(4):
            key=f'{i}-cost';mean=sum(rows[alg+z,key] for z in suffix)/len(suffix)
            d.append(mean-refs[key]);e.append(mean-(rows['g0a',key]+rows['g0b',key])/2)
        print(alg,','.join(suffix),'vs V21',round(sum(d),7),list(map(lambda x:round(x,6),d)), 'vs g0',round(sum(e),7),'dropBest',round(sum(d)-max(d),7))
