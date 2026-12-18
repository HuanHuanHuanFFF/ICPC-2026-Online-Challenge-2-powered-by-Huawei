"""Compute exact inversion witnesses, rank-width lower bounds, and time stratification."""
from labfast import *
import struct,bisect
from collections import Counter
widths=[8,16,24,32,64]
def features(p,q):
    n=len(p);rank={x:i for i,x in enumerate(p,1)}
    pos=[rank[x] for x in q]
    assert sorted(pos)==list(range(1,n+1))
    tree=[0]*(n+1);deck=[];inv=inv2=jump=maxdeg=0
    thresholds=[0]*len(widths)
    for j,i in enumerate(pos,1):
        k=i;s=0
        while k:s+=tree[k];k-=k&-k
        k=i
        while k<=n:tree[k]+=1;k+=k&-k
        l=i-1-s;r=j-1-s
        assert l>=0 and r>=0 and r-l==j-i
        inv+=l;inv2+=r
        maxdeg=max(maxdeg,l+r);jump=max(jump,abs(i-j))
        for t,w in enumerate(widths):
            thresholds[t]=max(thresholds[t],(l+w-1)//w+(r+w-1)//w)
        u=bisect.bisect_left(deck,-i)
        if u==len(deck):deck.append(-i)
        else:deck[u]=-i
    assert inv==inv2 and jump<=maxdeg
    return len(deck),inv,maxdeg,jump,thresholds
def data():
    t=time.process_time()
    items=read(WORK/'layers.csv');rows=[];previous=None
    seen={}
    for r in items:
        c=r['case'];i=int(r['index'])
        if c!=previous:
            file=OLD/'runs/ref'/(c+'__AL262__100__6067990547.json')
            j=json.loads(file.read_text());n=len(j['order']);tr=file.with_suffix('.trz')
            assert sha(tr)==j['trace_sha'] and sha(OLD/'cases'/(c+'.in'))==j['input_sha']
            raw=zlib.decompress(tr.read_bytes());stride=26+2*n
            previous=c
        def clock(i):return struct.unpack_from('<d',raw,i*stride)[0]
        def order(i):return struct.unpack_from('<'+str(n)+'H',raw,i*stride+26)
        p,q=order(i-1),order(i)
        delay=clock(i)-clock(i-1)
        assert delay>=0 and (delay>=1)==(r['group']=='wait')
        dec,inv,degree,jump,bound=features(p,q)
        assert dec==int(r['dec'])
        if c not in seen:
            loc={x:i for i,x in enumerate(q)}
            assert inv==sum(loc[p[a]]>loc[p[b]] for a in range(n) for b in range(a+1,n))
            for a in range(0,n,21):
                before=sum(loc[p[x]]>loc[p[a]] for x in range(a))
                after=sum(loc[p[x]]<loc[p[a]] for x in range(a+1,n))
                assert before+after<=degree
                for w,z in zip(widths,bound):assert math.ceil(before/w)+math.ceil(after/w)<=z
            seen[c]=1
        one,two=map(int,(r['one'],r['two']))
        assert two==int(r['budget']) and 1<=dec and (two or not one)
        lower=1 if one else 2 if two else max(3,(dec-1).bit_length())
        h=dict(case=c,index=i,at=clock(i),wait=delay,dg=r['goal'],cuts=r['r'],dec=dec,inv=inv,jump=jump,deg=degree,two=two,one=one,lower=lower)
        for w,z in zip(widths,bound):h['k'+str(w)]=max(lower,z)
        rows.append(h)
    assert len(rows)==1665
    report(rows,HERE/'layer-pairs.csv')
    print('pairs',len(rows),'inputs',len(seen),'cpu',time.process_time()-t)
def strata():
    rows=read(HERE/'layer-pairs.csv');summary=[]
    for label,l,h in [('all',0,200),('burst',0,1),('<.06',0,.06),('.06-1',.06,1),('1-5',1,5),('5-10',5,10),('10-20',10,20),('20-30',20,30)]+[('>='+str(t),t,200) for t in [1,5,10,20,30]]:
        vals=[r for r in rows if l<=float(r['wait'])<h]
        if not vals:continue
        out=dict(group=label,n=len(vals),cases=len({x['case'] for x in vals}),
                 max_gap=max(float(x['wait']) for x in vals),goal=sum(float(x['dg']) for x in vals),
                 one=sum(int(x['one']) for x in vals),two=sum(int(x['two']) for x in vals),
                 two_gain=sum(float(x['dg']) for x in vals if x['two']=='1'))
        for k in ['cuts','dec','inv','jump','deg','lower']+['k'+str(w) for w in widths]:
            out[k]=statistics.median(int(x[k]) for x in vals)
        for k in [3,4,5,10,15,20]:
            out['width16_ge'+str(k)]=sum(int(x['k16'])>=k for x in vals)
        summary.append(out)
        print(label,*(round(out[k],5) for k in ['n','cases','max_gap','goal','one','two','two_gain','dec','jump','lower','k16','k32','k64']))
    report(summary,HERE/'layer-gaps.csv')
    for r in sorted(rows,key=lambda x:-float(x['wait']))[:5]:
        print(r)
if __name__=='__main__':
    if '--summary' not in sys.argv:data()
    strata()
