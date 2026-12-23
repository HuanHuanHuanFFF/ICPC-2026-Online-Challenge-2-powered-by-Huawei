"""Expand the fixed chain in pair 165. Certify raw-score intervals using fractions."""
from neighbors import setup
from readback import HERE,rows,sha256,sys,D,np,fixed_script,word_sha,json
from cartesian import rational
from fractions import Fraction as F


def enclosure(p,bill):
    h,c,r=map(int,bill)
    ratio=F(100*h,p.g.Q+100000*(p.g.n-1))
    t=F(c,p.g.B)+F(r,500000)
    assert 0<t<=2 and c<=p.g.B
    term=high=F(1)
    for j in range(1,33):
        term*=-t/j
        high+=term
    return (high-term*t/33)*ratio,high*ratio


def frozen_path(p):
    left=[p.view(p.b,0)]+list(fixed_script(p.view(p.b,0),p.view(p.a,0),False))
    right=[p.view(p.a,1)]+list(fixed_script(p.view(p.a,1),p.view(p.b,1),False))
    assert len(left)==493 and len(right)==413
    points=[(i,0) for i in range(len(left)-1,314,-1)]
    points.extend((315,j) for j in range(1,len(right)))
    points.extend((i,len(right)-1) for i in range(314,-1,-1))
    actual=np.tile(p.a,(len(points),1))
    for j,(u,v) in enumerate(points):
        actual[j,list(p.groups[0])]=left[u]
        actual[j,list(p.groups[1])]=right[v]
    assert (np.count_nonzero(np.diff(actual,axis=0),axis=1)==2).all()
    return points,actual


def run():
    p=setup()
    g=p.g
    notes=json.loads((HERE/'neighbors.json').read_text())
    words=rows(HERE/'accepted.jsonl')
    order=notes['product']['route']
    at=[0,177,270,559,589,904]
    pairs,path=frozen_path(p)
    assert all(tuple(path[t])==tuple(words[j]['word']) for t,j in zip(at,order))
    assert len(path)==905
    bills=p.account(path)
    assert np.all(bills[:,1]<=g.B)
    values=[g.score(v) for v in bills]
    levels=[rational(*map(int,v),*map(int,p.base),g.B) for v in bills]
    assert levels==[x>=p.low for x in values]
    worst=values.index(min(values))
    assert all(rational(*map(int,v),*map(int,bills[worst]),g.B) for v in bills)
    s0,s1=enclosure(p,p.base)
    assert p.low==values[0] and values[-1]>p.low
    score_floor,score_ceil=enclosure(p,bills[worst])
    bounds={}
    for name,word in [('A',p.a),('B',p.b)]:
        q=notes[name]['original']
        i,j=q['positions']
        w=list(word)
        w[i-1],w[j-1]=w[j-1],w[i-1]
        # Recompute the best original neighbor without requiring endpoint
        # windows or all common precedences, which can fail for this neighbor.
        t=g.L;c=0
        for u in w:
            c+=t*int(g.p[u])+int(g.O[u])*int(g.q[u])
            t+=int(g.O[u])
        h=g.Q+sum(int(g.G[u,v]) for u,v in zip(w,w[1:]))
        r=sum(int(g.R[u,v]) for u,v in zip(w,w[1:]))
        assert g.score((h,c,r))==D(q['highest'])
        lo,hi=enclosure(p,(h,c,r))
        assert hi<s0
        bounds[name]=dict(slots=[i,j],tasks=[word[i-1],word[j-1]],bill=[h,c,r],sha=word_sha(w),
                          margin_below_floor_numerator=(s0-hi)*10**17//1)
    lines=['step\tleft\tright\ti\tj\tH\tC\tR\tscore\taccepted\tsha']
    for j,(w,(a,b),v) in enumerate(zip(path,pairs,values)):
        i,t=([0,0] if j==0 else (np.flatnonzero(w!=path[j-1])+1).tolist())
        lines.append('\t'.join(map(str,[j,a,b,i,t,*bills[j],f'{v:.20f}',int(levels[j]),word_sha(w)])))
    summary=dict(bridge_ids=order,step_ids=at,swaps=len(path)-1,
                 high_steps=[i for i,yes in enumerate(levels) if yes],minimum=str(values[worst]),
                 minimum_step=worst,budget_slack=int(g.B-bills[:,1].max()),
                 descent_bound_from_neighbors=bounds,
                 upper_numerator=((s1-score_floor)*10**17).__ceil__(),denominator=10**17)
    return summary,'\n'.join(lines)+'\n'


if __name__=='__main__':
    info,text=run()
    print(info)
    for key,value in [('bounds.json',json.dumps(info,indent=2)+'\n'),('expanded.tsv',text)]:
        dst=HERE/key
        data=value.encode('ascii')
        if sys.argv[1:]==['--record'] and not dst.exists(): dst.write_bytes(data)
        else: assert dst.read_bytes()==data
        print(key,sha256(data).hexdigest())
