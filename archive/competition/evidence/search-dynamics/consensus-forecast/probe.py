#!/usr/bin/env python3
"""Usage: python probe.py /tmp/cf2291a-validation-1219/dev [output_directory]"""
import argparse,csv,gzip,hashlib,itertools,json,sys
from pathlib import Path
import numpy as np
here=Path(__file__).resolve().parent
vdir=here.parents[1]/'validation'/'paired-continuations'
sys.path.insert(0,str(vdir))
from checker import Instance

def ranks(a):
    r=np.empty(len(a),dtype=np.int32);r[a]=np.arange(len(a));return r

def words(P,W,start):
    """All monetary cost/real dates/real arrows are omitted in this diagnostic; W ordered,different."""
    n=P.shape[0];w=np.array(W,dtype=np.int32); k=len(w)
    a=P[w].sum(0,dtype=np.int16);b=P[:,w].sum(1,dtype=np.int16)
    mask=np.ones(n,dtype='?');mask[w]=False;a,b=a[mask],b[mask]
    inv=int(np.tril(P[np.ix_(w,w)],-1).sum())
    mn=int(np.minimum(a,b).sum())+inv
    fixed=int(b.sum())+inv
    if start: fixed+=int(np.partition(a-b,start-1)[:start].sum())
    return mn,fixed

def rectangle_counts(ra,rb):
    n=len(ra);m=np.zeros((n+1,n+1),'i4');m[ra+1,rb+1]=1;m=m.cumsum(0).cumsum(1)
    A=ra[:,None];a=ra[None,:];B=rb[:,None];b=rb[None,:]
    xmin=np.minimum(a,A)+1; xmax=np.maximum(a,A); ymin=np.minimum(b,B)+1;ymax=np.maximum(b,B)
    r=(m[xmax,ymax]-m[xmin,ymax]-m[xmax,ymin]+m[xmin,ymin])
    return np.maximum(0,r).astype('i4')

def closure_and_dates(q,a):
    n=q.n;succ=[[] for _ in range(n)]
    lo,hi=np.array(q.W,dtype='i4').T.copy()
    for u,v in q.D:succ[u].append(v)
    # parent is a checked topological ordering and can be used to order this computation
    for u in a:
        for v in succ[u]:lo[v]=max(lo[v],lo[u]+1)
    tc=np.zeros((n,n),dtype='?')
    for u in a[::-1]:
        for v in succ[u]:
            hi[u]=min(hi[u],hi[v]-1);tc[u]|=tc[v];tc[u,v]=True
    return lo-1,hi-1,tc

def swaps(q,r,lo,hi):
    n=q.n;pred=lo.copy();suc=hi.copy()
    for u,v in q.D:pred[v]=max(pred[v],int(r[u])+1);suc[u]=min(suc[u],int(r[v])-1)
    # Off-diagonal swap is literal: all third jobs stay at the old position, hence no middle-window effect.
    ok=(pred[:,None]<=r[None,:])&(r[None,:]<=suc[:,None])
    return ok&ok.T

def meter(fn,A,B,C,q,geometry,repeat=False):
    a,b,c=A['order'],B['order'],C['order'];n=len(a)
    ra,rb,rc=map(ranks,(a,b,c));da=ra[None,:]-ra[:,None];db=rb[None,:]-rb[:,None];dt=rc[None,:]-rc[:,None]
    P=(da>0)&(db>0);rect=rectangle_counts(ra,rb)
    symmetric=np.logical_or(P,P.T);debt=np.where(symmetric,rect,0)+P.T.astype('i4')
    x,y=c[:-1],c[1:]
    d0=(da[x,y]!=1)&(db[x,y]!=1)
    m={'graph':fn,'train':A['name']+'+'+B['name'],'test':C['name'],'repeat':int(repeat),'n':n,'testscore':C['score'],'trainbest':max(A['score'],B['score'])}
    segments=[]
    for k in [2,3,5]:
        wins=np.lib.stride_tricks.sliding_window_view(c,k)
        # Whole literal word present in neither parent, distinct from being assembled from stock arcs only.
        ancient=(np.all(np.diff(ra[wins],axis=1)==1,axis=1)|np.all(np.diff(rb[wins],axis=1)==1,axis=1))
        denovo=np.any((np.diff(ra[wins],axis=1)!=1)&(np.diff(rb[wins],axis=1)!=1),axis=1)
        for t,w in enumerate(wins):
            mn,fixed=words(P,w,t)
            if k==2:assert mn==debt[w[0],w[1]]
            maxedge=max(int(debt[u,v]) for u,v in zip(w,w[1:]))
            segments.append(dict(m,k=k,t=t,novel=int(not ancient[t]),newarc=int(denovo[t]),mindebt=mn,clockdebt=fixed,edge_max=maxedge,heldbetter=int(C['score']>max(A['score'],B['score']))))
    lo,hi,tc=geometry
    candidate=P & ~tc & (hi[:,None]>lo[None,:]) # to reverse v must have some slot strictly before u
    u,v=np.nonzero(candidate);I=np.arange(len(u));reversal=dt[u,v]<0
    mingap=np.minimum(da[u,v],db[u,v]);avg=(da[u,v]+db[u,v])*.5;box=rect[u,v]
    dr=ra-rb;unc=np.sqrt(dr[u].astype(float)**2+dr[v].astype(float)**2+(n/32)**2)
    both=swaps(q,ra,lo,hi)|swaps(q,rb,lo,hi);sw=both[u,v]
    methods={'min-gap':(mingap,), 'mean-gap':(avg,), 'interior-gap':(box,mingap), 'scaled-gap':(avg/unc,), 'swappable-gap':(~sw,mingap),'swappable-scaled':(~sw,avg/unc)}
    j=np.array(q.jobs,dtype='i8'); rel=j[u,1]*j[v,2]-j[v,1]*j[u,2] # positive = reversing u->v saves on that pair
    rows=[]
    for meth,criteria in methods.items():
        ix=np.lexsort((v,u,*criteria[::-1]))
        for bk in [max(1,n//4),n]:
            p=ix[:bk];rows.append(dict(m,method=meth,budget=bk,pool=len(u),pool_flip=int(reversal.sum()),hits=int(reversal[p].sum()),smith_saves=int((rel[p]>0).sum()),hits_smith_saves=int((reversal[p]&(rel[p]>0)).sum()),cover_thirdarc=int(np.count_nonzero(dt[u[p],v[p]]==-1))))
    return segments,rows

def small():
    import random
    rng=random.Random(1027997);cnt=tot=0
    for n in range(2,8):
        for h in range(8):
            a=list(range(n));b=a.copy();rng.shuffle(a);rng.shuffle(b);ra,rb=map(ranks,(a,b));P=(ra[:,None]<ra)&(rb[:,None]<rb)
            for k in range(2,min(5,n)+1):
                W=rng.sample(a,k);d=[10**8]*(n-k+1)
                rem=[x for x in a if x not in W]
                for pi in itertools.permutations(rem):
                    for s in range(n-k+1):
                        q=list(pi[:s])+W+list(pi[s:]);debt=sum(int(P[y,x]) for j,x in enumerate(q) for y in q[j+1:])
                        d[s]=min(d[s],debt);tot+=1
                for s,D in enumerate(d):
                    assert words(P,W,s)==(min(d),D);cnt+=1
    return {'instances':48,'literal_permutations':tot,'word_start_comparisons':cnt,'ok':True}

def main():
    if sys.argv[1:] == ['--selftest']:print(json.dumps(small()));return
    idir=Path(sys.argv[1]);out=Path(sys.argv[2]) if len(sys.argv)>2 else here/'raw';out.mkdir(exist_ok=True,parents=True)
    cases=json.loads((vdir/'dev-manifest.json').read_text())['cases']
    dat=[];pred=[];manifest=[]
    for case in cases:
        name=case['id'];file=idir/(name+'.in');q=Instance.read(file)
        if 'sha256' in case: assert hashlib.sha256(file.read_bytes()).hexdigest()==case['sha256']
        roots={}
        for label in ['native','seedA','seedB','repeat']:
            p=vdir/'runs/native-gale-dev'/name/('b0-'+label+'.out');j=q.judge(p)
            assert j['legal']
            roots[label]={'name':label,'order':np.array(list(map(int,p.read_bytes().split())),dtype=np.int32)-1,'score':float(j['score'])}
            manifest.append({'case':name,'input_sha256':hashlib.sha256(file.read_bytes()).hexdigest(),'arm':label,'order_sha256':j['order_sha256'],'score':j['score']})
        geom=closure_and_dates(q,roots['native']['order'])
        for test in ['native','seedA','seedB','repeat']:
            ids=sorted(set(['native','seedA','seedB'] if test!='repeat' else ['seedA','seedB','repeat'])-{test})
            seg,rr=meter(name,roots[ids[0]],roots[ids[1]],roots[test],q,geom,test=='repeat');dat+=seg;pred+=rr
    for fname,rows in [('segments.tsv.gz',dat),('predictions.tsv',pred)]:
        f=(gzip.open(out/fname,'wt') if fname.endswith('.gz') else open(out/fname,'w'))
        with f:
            w=csv.DictWriter(f,fieldnames=list(rows[0]),delimiter='\t');w.writeheader();w.writerows(rows)
    (out/'source-manifest.json').write_text(json.dumps(manifest,indent=1)+'\n')
if __name__=='__main__':main()
