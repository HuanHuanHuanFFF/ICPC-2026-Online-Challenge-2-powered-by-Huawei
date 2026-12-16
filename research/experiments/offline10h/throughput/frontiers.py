"""Exact visibility counts at the available old development orders. Not used in the solver."""
from labfast import *
import collections
def instance(path):
    words=path.read_bytes().split();n=int(words[0]);m0=3+4*n+2*n*n;t=m0+1
    p=list(map(int,words[t:]))
    pre=[[] for _ in range(n)];suc=[[] for _ in range(n)]
    for i in range(int(words[m0])):
        x=p[2*i]-1;y=p[2*i+1]-1;suc[x].append(y);pre[y].append(x)
    l=p[-2*n::2];r=p[-2*n+1::2]
    ancestors=[0]*n;desc=[0]*n
    q=[i for i in range(n) if not pre[i]];cnt=list(map(len,pre))
    for i in q:
        l[i]=max(l[i],ancestors[i].bit_count()+1)
        for j in suc[i]:
            l[j]=max(l[j],l[i]+1)
            ancestors[j]|=ancestors[i]|(1<<i);cnt[j]-=1
            if not cnt[j]:q.append(j)
    assert len(q)==n
    for j in q[::-1]:
        r[j]=min(r[j],n-desc[j].bit_count())
        for i in pre[j]:
            r[i]=min(r[i],r[j]-1)
            desc[i]|=desc[j]|(1<<j)
    return n,l,r,ancestors,desc
def cover(order,l,r,desc):
    n=len(order)
    edges=[[b for b,j in enumerate(order) if b>a and ((desc[i]>>j)&1 or r[i]<=l[j])] for a,i in enumerate(order)]
    owner=[-1]*n;seen=[-1]*n
    def aug(j,t):
        for k in edges[j]:
            if seen[k]!=t and owner[k]<0:owner[k]=j;return True
        for k in edges[j]:
            if seen[k]!=t:
                seen[k]=t
                if aug(owner[k],t):owner[k]=j;return True
        return False
    for j in range(n-1,-1,-1):aug(j,j)
    width=0;colors=[]
    for j,t in enumerate(owner):
        if t<0:
            colors.append(1<<width);width+=1
        else:
            assert t<j;colors.append(colors[t])
    # Vertex cover certificate through the alternating closure.
    unmatched=set(range(n))-set(owner)
    left=set(unmatched);right=set();stack=list(left)
    for x in stack:
        for y in edges[x]:
            if y not in right:
                assert owner[y]!=-1
                right.add(y);dest=owner[y]
                if dest not in left:left.add(dest);stack.append(dest)
    assert n-len(left)+len(right)==n-width
    return width,colors
def walk(order,l,r,desc,colors,width):
    n=len(order)
    pos={j:i for i,j in enumerate(order)}
    for i,x in enumerate(order):assert l[x]<=i+1<=r[x]
    # desc contains the transitive relation of the original DAG before Trim.
    latest=[max([l[x]-1]+[pos[y]+1 for y in order if (desc[y]>>x)&1]) for x in order]
    loops=starts=maskloops=maskhits=stops=0;peak=0
    for s in range(n-1):
        seen=0;stopped=False;count=0
        for b in range(s,n-1):
            if r[order[b]]==b+1:break
            loops+=1
            seen|=colors[b]
            if not stopped:
                maskloops+=1
                if seen==(1<<width)-1:stops+=1;stopped=True
            if not (seen&colors[b+1]):maskhits+=1
            if latest[b+1]<=s:
                assert not stopped and not (seen&colors[b+1])
                starts+=1;count+=1
        assert count<width;peak=max(peak,count)
    return loops,starts,maskloops,maskhits,stops,peak
def review():
    rows=[]
    for f in sorted((OLD/'runs'/'ref').glob('dev0-*__AL262__5__7189214737.json')):
        j=json.loads(f.read_text());p=OLD/'cases'/(j['case']+'.in')
        assert sha(p)==j['input_sha']
        n,l,r,anc,desc=instance(p)
        seq=[x-1 for x in j['order']];width,colors=cover(seq,l,r,desc)
        u=walk(seq,l,r,desc,colors,width)
        v=walk(seq[::-1],[n+1-x for x in r],[n+1-x for x in l],anc,colors[::-1],width)
        out=dict(case=j['case'],n=n,width=width,kernel=width<=64,loops=u[0]+v[0],starts=u[1]+v[1],maskloops=u[2]+v[2],maskhits=u[3]+v[3],stops=u[4]+v[4],maxstarts=max(u[5],v[5]),sha=sha(f))
        print(*list(out.values())[:10]);rows.append(out)
    assert len(rows)==16
    report(rows,HERE/'frontiers.csv')
if __name__=='__main__':
    t=time.process_time();review();print('CPU',time.process_time()-t)
