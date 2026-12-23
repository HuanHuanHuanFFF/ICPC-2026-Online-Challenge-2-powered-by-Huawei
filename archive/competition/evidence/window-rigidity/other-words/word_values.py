"""Valuation of the predefined orbits on frozen, self-generated pairs."""
from bisect import bisect_right
from collections import Counter,defaultdict
from fractions import Fraction
from hashlib import sha256
import json
import sys
from time import perf_counter

from orbits import HERE,EVIDENCE,ROUTES,sha,sources,terminal_maps,script,single
from given_routes import Graph


def graph(name,digest):
    p = EVIDENCE.parent/'build'/'given-routes'/'native'/(name+'.in')
    data = p.read_bytes()
    assert sha256(data).hexdigest()==digest
    return Graph.parse(data)


def measure(g,w):
    cost,length,gain,risk = 0,g.L,g.Q,0
    p,q,o,G,R=g.p,g.q,g.O,g.G,g.R
    a = 0
    for v in w:
        cost += length*p[v]+o[v]*q[v]
        length += o[v]
        gain+=G[a][v]
        risk+=R[a][v]
        a=v
    return gain,cost,risk


def reaches(row,base,budget):
    # Rational enclosures, valid for positive quality. All comparisons exact.
    h,c,r=row
    v,d,s=base
    assert h>0 and v>0
    if c>budget:
        return False
    penalty = (c-d)*500000 + (r-s)*budget
    diff=(h-v)*500000*budget
    if diff>=penalty*h:
        return True
    if diff<penalty*v:
        return False
    z=Fraction(abs(h-v),h+v)
    goal=Fraction(penalty,500000*budget)
    z2=z*z
    val=Fraction(0)
    term=z
    for k in range(1,128,2):
        val+=2*term/k
        term*=z2
        upper=val+2*term/((k+2)*(1-z2))
        lo,hi=(val,upper) if h>v else (-upper,-val)
        if lo>=goal:
            return True
        if hi<goal:
            return False
    raise AssertionError('increase precision')


def local_words(g,a,b,groups,c,bases):
    """Code a word injectively: nine bits per actual slot, zero outside the one free block."""
    group=groups[c]
    n=len(a)
    G,R,o,p=g.G,g.R,g.O,g.p
    original=bases[0]
    records={}
    def swap(word,i,j):
        u,v=word[i],word[j]
        P=W=0
        for q in range(i+1,j):
            P+=p[word[q]]
            W+=o[word[q]]
        dc=o[v]*p[u]-o[u]*p[v]+(o[v]-o[u])*P+(p[u]-p[v])*W
        active = (i-1,i,j) if i+1==j else (i-1,i,j-1,j)
        dh=dr=0
        for z in active:
            if 0<=z<n-1:
                x,y=word[z],word[z+1]
                dh-=G[x][y]
                dr-=R[x][y]
        word[i],word[j]=v,u
        for z in active:
            if 0<=z<n-1:
                x,y=word[z],word[z+1]
                dh+=G[x][y]
                dr+=R[x][y]
        dx=((u^v)<<(9*i))|((u^v)<<(9*j))
        return dh,dc,dr,dx

    def record(key,h,cost,r,mode,i,j):
        old=records.get(key)
        if old is None:
            records[key]=[h,cost,r,mode,i,j]
        else:
            assert old[:3]==[h,cost,r]
            old[3] |= mode

    for origin in (0,1):
        start=list(a)
        if origin:
            for pos in group:
                start[pos]=b[pos]
        key0=sum(start[t]<<(9*t) for t in group)
        h0,c0,r0=tuple(x-y for x,y in zip(bases[origin<<c],original))
        t=terminal_maps(a,b,group,origin)
        w=start.copy()
        for i,j in single(t):
            left,right=group[i],group[j]
            dh,dc,dr,dx=swap(w,left,right)
            record(key0^dx,h0+dh,c0+dc,r0+dr,1<<origin,origin,2_000_000+i*1000+j)
            w[left],w[right]=w[right],w[left]
        for mirror in (0,1):
            w=start.copy()
            h,cost,r,key=h0,c0,r0,key0
            moves=script(t,mirror)
            for step,(i,j) in enumerate(moves,1):
                dh,dc,dr,dx=swap(w,group[i],group[j])
                h+=dh
                cost+=dc
                r+=dr
                key^=dx
                if step<len(moves):
                    record(key,h,cost,r,1<<(2+2*origin+mirror),origin,mirror*1_000_000+step)
            assert all(w[p]==(a if origin else b)[p] for p in group)
            assert (h,cost,r)==tuple(x-y for x,y in zip(bases[(1-origin)<<c],original))
    return records


def compare_index(g,a,b,groups,who,watch,joins):
    masks=range(1<<len(groups))
    bits=[0 if c<0 else 1<<c for c in who]
    corners=[tuple(y if m&z else x for x,y,z in zip(a,b,bits)) for m in masks]
    base=[measure(g,w) for w in corners]
    low=base[0] if reaches(base[-1],base[0],g.B) else base[-1]
    assert max(base[0][1],base[-1][1])<=g.B
    unit=g.B*500000
    hmin,cmin,rmin=low
    def margin(h,c,r):
        return h*unit-hmin*(c*500000+r*g.B)
    values=[margin(h-hmin,c-cmin,r-rmin) for h,c,r in base]
    for m,(h,cost,risk) in enumerate(base):
        if m>>watch[0]&1 != m>>watch[1]&1:
            assert not reaches((h,cost,risk),low,g.B)
    stats=Counter()
    types=Counter()
    witnesses=[]
    seen_pair=False
    all_opposite=False
    reference={}
    changed = {c:defaultdict(int) for c in watch}
    def before(w,group):
        seen=0
        out={}
        for pos in group:
            value=w[pos]
            out[value]=seen
            seen|=1<<value
        return out
    def diff(x,y):
        return sum((x[v]^y[v]).bit_count() for v in x)//2
    for c in watch:
        reference[c]=(before(a,groups[c]),before(b,groups[c]))
    for c,group in enumerate(groups):
        if len(group)<=2:
            continue
        table=local_words(g,a,b,groups,c,base)
        # Every other block is either wholly in or wholly out of a swap interval.
        # Hence its fees stay additive. Only touching directed edges need correction.
        links=[]
        for i,(x,y) in enumerate(zip(who,who[1:])):
            if min(x,y)>=0 and x!=y and c in (x,y):
                if c==x:
                    links.append((1<<y,i,i+1,True))
                else:
                    links.append((1<<x,i+1,i,False))
        nbr=0
        for lab,*_ in links:
            nbr |= lab
        partition=defaultdict(list)
        for m in masks:
            if not m>>c&1:
                partition[m&nbr].append(m)
        batches=[]
        for near,rows in partition.items():
            touch = [item for item in links if item[0]&near]
            order=sorted(rows,key=values.__getitem__,reverse=True)
            batches.append((touch,order,sorted(base[m][1] for m in rows)))
        for key,(raw_h,dc,raw_r,badge,source,step) in table.items():
            other_seen=set()
            for touch,rows,fees in batches:
                dh,dr=raw_h,raw_r
                for _,i,j,left in touch:
                    u,a0,x,y=(key>>(9*i))&511,a[i],a[j],b[j]
                    if u==a0:
                        continue
                    if left:
                        dh+=g.G[u][y]-g.G[u][x]-g.G[a0][y]+g.G[a0][x]
                        dr+=g.R[u][y]-g.R[u][x]-g.R[a0][y]+g.R[a0][x]
                    else:
                        dh+=g.G[y][u]-g.G[x][u]-g.G[y][a0]+g.G[x][a0]
                        dr+=g.R[y][u]-g.R[x][u]-g.R[y][a0]+g.R[x][a0]
                stats['unique']+=len(rows)
                stats['budget_ok']+=bisect_right(fees,g.B-dc)
                if badge&3:
                    stats['single']+=len(rows)
                if badge&60:
                    stats['script']+=len(rows)
                adv=margin(dh,dc,dr)
                for m in rows:
                    if values[m]+adv<0:
                        break
                    H,C,R=base[m]
                    actual=(H+dh,C+dc,R+dr)
                    if not reaches(actual,low,g.B):
                        continue
                    stats['high']+=1
                    stats['single_high']+=bool(badge&3)
                    stats['script_high']+=bool(badge&60)
                    word=list(corners[m])
                    for pos in group:
                        word[pos]=(key>>(9*pos))&511
                    assert measure(g,word)==actual
                    tags=[]
                    def orientation(slot):
                        value=word[slot]
                        return int(value==b[slot]) if value in (a[slot],b[slot]) else -1
                    if c not in watch:
                        if m>>watch[0]&1 != m>>watch[1]&1:
                            tags.append('literal')
                            all_opposite=True
                    else:
                        mate=watch[1] if c==watch[0] else watch[0]
                        opposing=m>>mate&1
                        other_seen.add(opposing)
                        if len(other_seen)==2:
                            tags.append('paired')
                            seen_pair=True
                        seq=before(word,group)
                        old=reference[c][opposing]
                        for v in seq:
                            changed[c][v] |= seq[v]^old[v]
                        tags.append('active')
                    for label,j in [('first',0),('last',-1)]:
                        p,q=(orientation(groups[z][j]) for z in watch)
                        assert min(p,q)>=0
                        if p!=q:
                            tags.append(label)
                    views=[]
                    for t in joins:
                        view=[orientation(t),orientation(t+1)]
                        views.append(view if who[t]==watch[0] else view[::-1])
                    if any(x>=0 and y>=0 and x!=y for x,y in views):
                        tags.append('physical')
                        if all(v==views[0] for v in views):
                            tags.append('all_physical')
                    for tag in tags:
                        types[tag]+=1
                    witnesses.append(dict(block=c,others=m,source=source,step=step,badge=badge,
                                          H=actual[0],C=actual[1],R=actual[2],
                                          word_sha=sha(word),types=tags))
    total=[diff(*reference[c]) for c in watch]
    hit=[sum(z.bit_count() for z in changed[c].values())//2 for c in watch]
    count=total[0]*total[1]
    killed = count if all_opposite else count-(total[0]-hit[0])*(total[1]-hit[1])
    return dict(low=low,statistics=dict(stats),types=dict(types),inversions=total,hits=hit,order_tests=count,
                order_refuted=killed,no_local_extension=(all_opposite or seen_pair)),witnesses


def run():
    start=perf_counter()
    entries=sources()
    rows=[]
    words=[]
    for name,cases in entries.items():
        g=graph(name,cases[0][1]['graph'])
        for i,obs,a,b,groups,who,watch,joins in cases:
            assert obs['graph']==cases[0][1]['graph']
            row,kept=compare_index(g,a,b,groups,who,watch,joins)
            rows.append(dict(id=i,case=name,arm=obs['arm'],index=obs['index'],watch=watch,joins=joins,**row))
            words.extend(dict(id=i,**q) for q in kept)
        print(name,len(rows),len(words),round(perf_counter()-start,2),flush=True)
    return rows,words


if __name__=='__main__':
    records=run()
    for tag,data in zip(('audit','witnesses'),records):
        assert (HERE/(tag+'.jsonl')).read_text(encoding='utf-8')==''.join(json.dumps(q,separators=(',',':'))+'\n' for q in data)
