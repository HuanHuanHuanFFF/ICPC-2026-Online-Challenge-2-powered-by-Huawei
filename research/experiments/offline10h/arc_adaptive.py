"""T94. Enumerate strict k-cut shapes and compare a noncrossing matching DP with literal subsets."""
from lab import *
def classify(k,p):
    # k cuts distinct. Regard the k-1 original segments as single tasks and use 0 as dummy.
    f=[0]*k;inv=[0]*k;idx=[0]*k
    for j,x in enumerate(p):
        y=(p[(j+1)%k]-1)%k;f[x]=y;idx[x]=j;inv[y]=x
        if x==y:return
    # The chord endpoints are positions of cut i and of f^{-1}(i) in the new tour.
    ends=[sorted((idx[t],idx[inv[t]])) for t in range(k)]
    row=[0]*k
    def entry(i,j):
        return int(0<j<k and 0<i<k)*((int(idx[j%k]<=idx[i%k]))-int(j<=i))
    edges=direct=0
    for i,(a,b) in enumerate(ends):
        for j in range(i):
            c,d=ends[j];shared=len({a,b,c,d})!=4
            crossing=a<c<b<d or c<a<d<b
            fee=entry(i,j)-entry(i+1,j)-entry(i,j+1)+entry(i+1,j+1)
            related=f[i]==j or f[j]==i
            assert shared==related and (related or (fee!=0)==crossing)
            edges+=int(bool(fee));direct+=related
            if shared or crossing:row[i]|=1<<j;row[j]|=1<<i
    incident=[[] for _ in range(k)]
    for a,b in ends:incident[a].append(b)
    tab=[[0]*(k+1) for _ in range(k+1)]
    for l in range(k-1,-1,-1):
        for r in range(l+1,k+1):
            v=tab[l+1][r]
            for t in incident[l]:
                if t<r:v=max(v,1+tab[l+1][t]+tab[t+1][r])
            tab[l][r]=v
    best=separated=bestmask=0
    def visit(mask,available):
        nonlocal best,separated,bestmask
        if not available:
            j=mask.bit_count()
            if j>best:best=j;bestmask=mask
            if not mask&(mask<<1):separated=max(separated,j)
            return
        b=available&-available;v=available^b
        visit(mask|b,v&~row[b.bit_length()-1])
        visit(mask,v)
    visit(0,(1<<k)-1)
    assert tab[0][-1]==best
    return dict(k=k,shape=''.join(map(str,p[1:])),fee=edges,direct=direct,free=best,nonadj=separated,mask=bestmask)
def main(limit):
    rows=[];ex=[]
    for k in range(3,limit+1):
        hist=collections.Counter()
        for q in itertools.permutations(range(1,k)):
            r=classify(k,(0,)+q)
            if not r:continue
            hist[r['free'],r['nonadj']]+=1
            if k<=7:ex.append(r)
        print(k,sum(hist.values()),hist,flush=True)
        for (a,b),v in sorted(hist.items()):rows.append(dict(k=k,free=a,nonadj=b,number=v))
    write(HERE/'evidence/t94-summary.csv',rows);write(HERE/'evidence/t94-shapes.csv',ex)
if __name__=='__main__':main(9)
