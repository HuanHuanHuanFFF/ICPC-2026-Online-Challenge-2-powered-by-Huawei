"""Independent direct checks and exposure counts for all retained physical words."""
from collections import Counter,defaultdict
from decimal import Decimal,localcontext
from hashlib import sha256
from itertools import combinations
from pathlib import Path
import gzip
import json
import sys

from orbits import HERE,EVIDENCE,ROUTES,PANEL,read,sha,sources
sys.path.insert(0,str(EVIDENCE/'structural-discovery'/'scripts'))
from judge import Instance


def text(word):
    return ' '.join(map(str,word))


def read_jsonl(name):
    return [json.loads(s) for s in (HERE/name).read_text(encoding='utf8').splitlines()]


def independent_components(a,b):
    pos={x:i for i,x in enumerate(b)}
    total=[]
    used=set()
    for i in range(len(a)):
        if i in used:
            continue
        sub=[]
        while i not in used:
            used.add(i)
            sub.append(i)
            i=pos[a[i]]
        if len(sub)>1:
            total.append(set(sub))
    original=total[:]
    def cross(c,d):
        label=[i in c for i in sorted(c|d)]
        return sum(u!=v for u,v in zip(label,label[1:]))>=3
    for c,d in combinations(range(len(total)),2):
        if cross(original[c],original[d]):
            new=total[c]|total[d]
            total=[new if x&new else x for x in total]
    return [list(x) for x in sorted({tuple(sorted(z)) for z in total})]


def reorder(a,b,group,cert,full=False):
    src,dst = (b,a) if cert['source'] else (a,b)
    w=[src[i] for i in group]
    target={dst[i]:j for j,i in enumerate(group)}
    action,count=divmod(cert['step'],1000000)
    if action==2:
        i,j=divmod(count,1000)
        assert i<j and target[w[i]]>=j and target[w[j]]<=i
        w[i],w[j]=w[j],w[i]
        return tuple(w)
    assert action in (0,1)
    gen=[]
    done=0
    while full or done<count:
        active=[i for i,t in enumerate(w) if target[t]!=i]
        if not active:
            break
        if action==0:
            p=max(j for j,i in enumerate(active) if target[w[i]]>i)
            i,j=active[p],active[p+1]
        else:
            p=min(j for j,i in enumerate(active) if target[w[i]]<i)
            i,j=active[p-1],active[p]
        assert target[w[i]]>=j and target[w[j]]<=i
        w[i],w[j]=w[j],w[i]
        done+=1
        if full:
            gen.append(tuple(w))
    if full:
        assert tuple(w)==tuple(dst[t] for t in group)
        return gen
    assert done==count
    return tuple(w)


def reaches(records):
    # In the projected graph, moving one coordinate means keeping the other.
    left,right={records[0][0]},{records[0][1]}
    size=0
    while size<len(left)+len(right):
        size=len(left)+len(right)
        for x,y in records:
            if x in left or y in right:
                left.add(x)
                right.add(y)
    return records[1][0] in left


def distance(a,b):
    loc={x:i for i,x in enumerate(a)}
    return [sum(x!=y for x,y in zip(a,b)),
            len(set(zip(a,a[1:]))-set(zip(b,b[1:]))),
            sum(loc[x]>loc[y] for x,y in combinations(b,2))]


def metrics(problem,w,check_budget=True):
    raw=problem.judge(text(w))
    if not raw['valid']:
        assert not check_budget and raw['reason']=='budget'
        return None
    h,c,r=raw['quality_milli'],raw['cost'],raw['risk_milli']
    with localcontext() as ctx:
        ctx.prec=70
        score=Decimal(100)*h/(problem.Q+100000*(problem.n-1))*(
            -Decimal(c)/problem.B-Decimal(r)/500000).exp()
    assert abs(raw['score']-float(score))<1e-11
    return h,c,r,score


def signature(a,b):
    seq={}
    for w in [a,b]:
        mask=0
        for i,x in enumerate(w):
            if x not in seq:
                seq[x]=[i,i,mask]
            else:
                seq[x]=[min(i,seq[x][0]),max(i,seq[x][0]),mask&seq[x][2]]
            mask|=1<<x
    return seq


def check_given(w,sig):
    seen=0
    for i,v in enumerate(w):
        a,b,prev=sig[v]
        assert a<=i<=b and not (prev&~seen)
        seen |= 1<<v
    assert seen==(1<<(len(sig)+1))-2


def detail(problem,a,b,groups,who,words,ref):
    assert len(groups)==2 and len(words)==5
    n=len(a)
    S,T,other,P,Q=words
    assert S==a and T==b
    assert P==b[:120]+(272,456,112)+a[123:]
    assert Q==b[:120]+(272,456,112)+a[123:263]+b[263:]
    assert all(P[j]==Q[j] for j in groups[0])
    assert all(P[j]==a[j] and Q[j]==b[j] for j in groups[1])
    AB=tuple(y if s==1 else x for x,y,s in zip(a,b,who))
    BA=tuple(y if s==0 else x for x,y,s in zip(a,b,who))
    routes=dict(A=S,BA=BA,AB=AB,P=P,Q=Q,B=T,other=other)
    log={}
    all_arcs=set(zip(a,a[1:]))|set(zip(b,b[1:]))
    folder=HERE/'worked'
    for name,w in routes.items():
        h,c,r,score=metrics(problem,w)
        check_given(w,signature(a,b))
        log[name]=dict(sha=sha(w),H=h,C=c,R=r,score=str(score),join=w[262:264],
                       new_positions=[i+1 for i in range(n) if w[i] not in (a[i],b[i])],
                       new_arcs=sorted(set(zip(w,w[1:]))-all_arcs))
        assert (folder/(name+'.txt')).read_bytes()==(text(w)+'\n').encode('ascii')
    deltas=[[log[x][k]-log[y][k] for k in ['H','C','R']] for x,y in [('P','A'),('Q','AB')]]
    assert deltas[0]==deltas[1]
    low=min(metrics(problem,x)[-1] for x in (a,b))
    assert min(metrics(problem,x)[-1] for x in (P,Q))>max(metrics(problem,x)[-1] for x in (a,b))
    ratio=Decimal(deltas[0][1])/problem.B+Decimal(deltas[0][2])/500000
    assert deltas[0][0]>0 and ratio<0
    chain=[S,P,Q,T]
    steps=[distance(x,y) for x,y in zip(chain,chain[1:])]
    assert sum(x[2] for x in steps)==distance(S,T)[2]
    assert [max(x) for x in zip(*steps)]==[150,88,728]
    # Exhaust all five retained high states, not all legal words of the problem.
    for x in (S,P,other):
        for y in (Q,T):
            assert all(i>=j for i,j in zip(distance(x,y),[150,88,728]))
    example=next(row for row in ref if row['word_sha']==sha(P))
    tracks=[]
    sig=signature(a,b)
    for base in [a,b]:
        seq=reorder(a,b,groups[0],example,True)
        assert len(seq)==492
        scores=[]
        for t,path in enumerate([tuple(b[i] for i in groups[0])]+seq):
            word=list(base)
            for pos,x in zip(groups[0],path):
                word[pos]=x
            check_given(word,sig)
            row=metrics(problem,word,False)
            scores.append(None if row is None else row[-1])
            if t==315:
                assert tuple(word)==(P if base==a else Q)
        tracks.append(dict(other='A' if base==a else 'B',positions=len(scores),
                           over_budget=scores.count(None),through_high=sum(s is not None and s>=low for s in scores),
                           first315_min=str(min(s for s in scores[:316] if s is not None)),
                           last177_min=str(min(s for s in scores[315:] if s is not None))))
    return dict(budget=problem.B,base_milli=problem.Q,first_size=len(groups[0]),second_size=len(groups[1]),
                physical_joins=[(i,j,problem.S[(i-1)*n+j-1],problem.R[(i-1)*n+j-1])
                                for i in (198,114) for j in (320,264)],routes=log,
                delta=deltas[0],penalty_change=str(ratio),steps=steps,slot_steps=[distance(S,AB),distance(AB,T)],
                whole=distance(S,T),tracks=tracks)


def check_projection(case,base_high,a,b,groups,who,watch,joins):
    all_words=[a,b]+[w for _,w in base_high]
    def projected(views):
        return reaches([tuple(tuple(w[i] for i in q) for q in views) for w in all_words])
    chosen=[groups[q] for q in watch]
    contact=[[i if who[i]==c else i+1 for i in joins] for c in watch]
    labels=dict(whole=projected(chosen),contact=projected(contact),
                some_join=any(projected([[i],[i+1]]) for i in joins),
                head=projected([[q[0]] for q in chosen]),tail=projected([[q[-1]] for q in chosen]))
    assert labels['whole']==case['no_local_extension']
    for key,tag in [('head','first'),('tail','last')]:
        assert labels[key]==bool(case['types'].get(tag,0))
    slot_hits=[]
    for c,mate in [watch,watch[::-1]]:
        slots=groups[c]
        known=[({a[z]},{b[z]}) for z in slots]
        for cert,w in base_high:
            if cert['block']==mate:
                continue
            side=cert['others']>>mate&1
            for i,z in enumerate(slots):
                known[i][side].add(w[z])
        slot_hits.append(sum(bool(left & right) for left,right in known))
    slots_total=len(chosen[0])*len(chosen[1])
    slots_refuted=slots_total-(len(chosen[0])-slot_hits[0])*(len(chosen[1])-slot_hits[1])
    actual=sum(projected([[i],[j]]) for i in chosen[0] for j in chosen[1])
    assert slots_refuted==actual
    # Independent test of the task-pair product count; no assumption on word score.
    positions=[{x:i for i,x in enumerate(w)} for w in all_words]
    def comparison(p,x,y):
        return p[x]>p[y]
    sizes=[];killed=[];sample=[]
    for u,c in enumerate(watch):
        mate=watch[1-u]
        reverse=[(a[i],a[j]) for i,j in combinations(groups[c],2) if positions[1][a[i]]>positions[1][a[j]]]
        sizes.append(len(reverse))
        bad=0
        example=None
        for x,y in reverse:
            for p,(cert,w) in zip(positions[2:],base_high):
                if cert['block']==mate:
                    continue
                if comparison(p,x,y)!=(cert['others']>>mate&1):
                    bad+=1
                    if example is None:
                        example=(x,y,cert['word_sha'])
                    break
        killed.append(bad)
        sample.append(dict(fixed=reverse[0],refuted=example))
    assert sizes==case['inversions']
    assert sizes[0]*sizes[1]-(sizes[0]-killed[0])*(sizes[1]-killed[1])==case['order_refuted']
    return dict(**labels,slot_hits=slot_hits,slot_total=slots_total,slot_refuted=slots_refuted,task_pairs=sample)


def confirm():
    reports={x['id']:x for x in read_jsonl('audit.jsonl')}
    found=defaultdict(list)
    for w in read_jsonl('witnesses.jsonl'):
        found[w['id']].append(w)
    old={z['word_sha'] for name in ['dev','probes'] for z in read(ROUTES/(name+'-routes.tsv'))}
    same=0
    table=[]
    kept=[]
    for name,cases in sources().items():
        raw=EVIDENCE.parent/'build'/'given-routes'/'native'/(name+'.in')
        assert sha256(raw.read_bytes()).hexdigest()==cases[0][1]['graph']
        g=Instance(raw)
        for i,obs,a,b,gs,who,watch,joins in cases:
            assert gs==independent_components(a,b)
            data=reports[i]
            sig=signature(a,b)
            low=min(metrics(g,w)[-1] for w in (a,b))
            high=[]
            level=Counter()
            unique=set()
            for cert in found[i]:
                group=gs[cert['block']]
                local=reorder(a,b,group,cert)
                current=[y if k!=-1 and cert['others']>>k&1 else x for x,y,k in zip(a,b,who)]
                for slot,x in zip(group,local):
                    current[slot]=x
                current=tuple(current)
                check_given(current,sig)
                digest=sha(current)
                assert digest==cert['word_sha'] and digest not in unique
                unique.add(digest)
                h,c,r,p=metrics(g,current)
                assert (h,c,r)==(cert['H'],cert['C'],cert['R']) and p>=low
                assert local!=tuple(a[j] for j in group) and local!=tuple(b[j] for j in group)
                level['tie' if p==low else 'strict']+=1
                same+=digest in old
                high.append((cert,current))
                kept.append((i,digest,str(p),text(current)))
            assert len(high)==data['statistics'].get('high',0)
            tests=check_projection(data,high,a,b,gs,who,watch,joins)
            table.append(dict(id=i,**tests,levels=level))
            if i==165:
                worked=detail(g,a,b,gs,who,[a,b]+[w for _,w in high],found[i])
    textdata='id\tsha\tscore\tword\n'+''.join(f'{i}\t{sha}\t{p}\t{w}\n' for i,sha,p,w in kept)
    assert gzip.decompress((HERE/'high-words.tsv.gz').read_bytes())==textdata.encode('ascii')
    assert (HERE/'example.json').read_text(encoding='utf8')==json.dumps(worked,indent=2)+'\n'
    out=dict(checked=len(kept),also_recorded=same,distinct=len({t[1] for t in kept}),rows=table)
    assert (HERE/'projection.json').read_text(encoding='utf8')==json.dumps(out,indent=2)+'\n'
    print(len(kept),same,len({t[1] for t in kept}))
    print({tag:sum(x[tag] for x in table) for tag in ['whole','contact','some_join','head','tail','slot_total','slot_refuted']})


if __name__=='__main__':
    confirm()
