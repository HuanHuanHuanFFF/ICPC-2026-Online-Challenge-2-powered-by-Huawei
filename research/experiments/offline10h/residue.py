"""T93. Independent exact finite checks plus the retained old and strong improvements."""
from junction import *
import re
def build0():
    s=(HERE/'residue_check.cpp').read_text()
    return compile_cpp('residue',s,('T93',build.sha(s.encode())),['-O3','-std=gnu++23','-march=native'])
def test(n):
    t,out,e=invoke([BIN/'residue.exe',str(n)],HERE/'residue_check.cpp',timeout=180)
    assert t['exit']==0,(t,e)
    p=HERE/'evidence/t93-identity.csv';p.write_bytes(out.replace(b'\r\n',b'\n'));a=read(p)
    for x,y in zip(a,read(HERE/'evidence/woven-check.csv')):
        if int(x['full']):
            assert x['n']==y['n'] and x['orders']==y['orders'] and x['zero']==y['linear']
    write(HERE/'evidence/t93-runtime.csv',[dict(**t,counter=e)])
    print('tested',[sum(int(x[k]) for x in a) for k in ('orders','principal','nonsingular','tree')],e,t['cpu'],flush=True)
def rings(f):
    ids=np.full(len(f),-1,int);size=[]
    for i in range(len(f)):
        if ids[i]>=0:continue
        count=0
        while ids[i]<0:
            ids[i]=len(size);i=f[i];count+=1
        size.append(count)
    return ids,size
def measure(z,x,y):
    order=np.array(x)-1;u=np.array(y)-1;n=z.n;N=n+1
    b=np.r_[0,np.argsort(order)[u]+1]
    lookup=np.argsort(b);B=np.roll(b,-1)[lookup];F=(B-1)%N;G=F[B]
    fi,size=rings(F);gi,size2=rings(G)
    r=N+1-len(size)-len(size2);d=N-len(size);e=sum(h%2==0 for h in size)
    assert r>=e and (r-e)%2==0
    x1=np.r_[0,np.cumsum(z.p[order])];y1=np.r_[0,np.cumsum(z.o[order])]
    # Literal old and new O prefixes, in the old order, with dummy zero.
    v=np.r_[0,np.cumsum(z.o[u])][lookup];change=v-y1
    err=change-np.roll(change,-1)-y1[F]+y1[np.argsort(F)]
    check=np.zeros(N,dtype=np.int64);level=0
    for i in b:
        check[F[i]]-=level;level-=int(y1[F[i]])
        check[i]+=level;level+=int(y1[i])
    assert level==0 and np.array_equal(check+y1,err)
    a,b0=[np.zeros(N,dtype=np.int64) for _ in range(2)]
    np.add.at(a,fi,err);np.add.at(b0,gi,err);assert not (a.any() or b0.any())
    diff=int(x1@err);fee=int(z.p[u]@np.cumsum(z.o[u])-z.p[order]@np.cumsum(z.o[order]))
    first=int(x1@y1[F]-y1@x1[F]);assert first+diff==fee
    # Vertex pruning gives the cycle core (possibly with bridges still inside).
    cuts=len(F);neighbors=[set() for _ in range(len(size)+len(size2))]
    for j in range(cuts):
        neighbors[fi[j]].add(j);neighbors[len(size)+gi[j]].add(j)
    stack=[j for j,x in enumerate(neighbors) if len(x)==1];k=cuts
    while stack:
        i=stack.pop()
        if not neighbors[i]:continue
        (j,)=neighbors[i];assert err[j]==0
        a,b0=fi[j],len(size)+gi[j];neighbors[a].remove(j);neighbors[b0].remove(j);k-=1
        for h in [a,b0]:
            if len(neighbors[h])==1:stack.append(h)
    # Also compute the minimum number of marked chords covering every crossing.
    # Contract out the isolated words first, then take a maximum noncrossing matching.
    word=[]
    for i in b:
        if F[i]!=i:word.append(int(F[i]))
        if F[i]!=i:word.append(int(i))
    # Both symbols of i occur in nontrivial pairs if i is not fixed by F.
    pair={};mate=[]
    for j,q in enumerate(word):
        if q in pair:mate.append(pair[q]);mate[pair[q]]=j
        else:pair[q]=j;mate.append(-1)
    assert min(mate,default=0)>=0
    width=len(word);dp=[[0]*(width+1) for _ in range(width+1)]
    for j in range(width-1,-1,-1):
        t=mate[j];row=dp[j];nxt=dp[j+1]
        for u0 in range(j+1,width+1):
            row[u0]=max(nxt[u0],1+nxt[t]+dp[t+1][u0]) if j<t<u0 else nxt[u0]
    cover=width//2-dp[0][width]
    assert 2*cover>=r and (cover==0)==(r==0)
    return dict(cuts=int((F!=np.arange(N)).sum()),actual_rank=d,rank=r,even=e,genus=(r-e)//2,
        exact=int(r==0),cover=cover,core=k,observed=int((err!=0).sum()),fee=fee,linear=first,error=diff)
def actual():
    E=HERE/'evidence';rows=[];old=read(E/'novelty.csv')
    live=list(map(json.loads,(E/'t59-proof.jsonl').read_text().splitlines()))
    tags={(x['case'],x['tag']):x for x in read(E/'t59-records.csv')}
    for c in dev():
        z,h=run.readcase(c)
        src=[x for x in old if x['case']==c];data=loadraw(c,100,7,z.n)['a'] if src else None
        for x in src:
            i=int(x['index']);a=measure(z,data[i-1].astype(int),data[i].astype(int))
            assert a['cuts']==int(x['miss1'])
            rows.append(dict(case=c,key=str(i),group=x['kind'],wait=float(x['interval']),gain=float(x['gain']),**a))
        for x in live:
            if x['case']!=c:continue
            t=tags[c,x['tag']];a=measure(z,x['root'],x['target'])
            assert a['cuts']==int(t['cuts'])
            rows.append(dict(case=c,key=x['tag'],group='strong',wait=float(t['wait']),gain=float(t['target_gain']),**a))
    write(E/'t93-events.csv',rows)
    out=[]
    for g in ('burst','wait','other','late','strong','all'):
        r=[x for x in rows if x['group']==g or x['group']!='strong' and (g=='all' or g=='late' and x['wait']>=10)]
        gain=sum(x['gain'] for x in r)
        row=dict(group=g,count=len(r),gain=gain)
        for k in ('cuts','actual_rank','rank','cover','core','observed','even','genus'):
            row[k]=float(np.median([x[k] for x in r]))
        for q in (0,2,4,8,16,32):
            subset=[x for x in r if x['rank']<=q];row['r'+str(q)]=len(subset);row['g'+str(q)]=sum(x['gain'] for x in subset)/gain
        row['numeric']=sum(x['error']==0 for x in r)
        print(g,len(r),*[row[k] for k in ('cuts','actual_rank','rank','cover','r0','r2','g2','numeric')])
        out.append(row)
    write(E/'t93-groups.csv',out)
if __name__=='__main__':
    a=argparse.ArgumentParser();a.add_argument('--make',action='store_true');a.add_argument('--test',action='store_true');a.add_argument('--run',action='store_true');a.add_argument('--n',type=int,default=7)
    v=a.parse_args()
    if v.make:build0()
    if v.test:test(v.n)
    if v.run:actual()
