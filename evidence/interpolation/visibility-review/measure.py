"""Finite distances and critical components for 943 archived endpoint pairs."""
import sys, io, csv, gzip, json
from collections import Counter
from hashlib import sha256
from pathlib import Path
from decimal import Decimal as D
HERE=Path(__file__).resolve().parent
ORIG=HERE.parent/'visibility'
CONTROL=HERE.parent/'conditional-check'
sys.path.insert(0,str(CONTROL))
sys.dont_write_bytecode=True
from verify import Graph,account,Threshold,raw_bench,data,archived_bench,ROOT,np
from native_input import native_bytes


def keys(e):
    return e.tag,e.graph,'-'.join(map(str,e.group[1:])) if len(e.group)>1 else '-'


def component(edges):
    # Iterate the Boolean adjacency matrix of each predetermined finite set.
    seen=np.zeros(len(edges),dtype=bool)
    frontier=seen.copy()
    frontier[0]=True
    while frontier.any():
        seen|=frontier
        frontier=np.any(edges[frontier],axis=0)&~seen
    return seen


def check_limit(dist):
    lo,hi=-1,int(dist[0,-1])
    while lo+1<hi:
        t=(lo+hi)//2
        if component(dist<=t)[-1]:
            hi=t
        else:
            lo=t
    assert component(dist<=hi)[-1]
    if hi:
        assert not component(dist<hi)[-1]
    return hi


def physical(word):
    # For each task, record its actual immediate successor. The last task
    # has successor zero. A nonexistent edge cannot count as an old edge lost.
    m,n=word.shape
    succ=np.zeros((m,n+1),np.int32)
    succ[np.arange(m)[:,None],word[:,:-1]]=word[:,1:]
    task,arc=[np.zeros((m,m),np.int16) for _ in range(2)]
    for a in range(0,m,32):
        s=slice(a,a+32)
        task[s]=np.count_nonzero(word[s,None,:]!=word[None,:,:],axis=2)
        arc[s]=np.count_nonzero((succ[s,None,:]!=0)&(succ[s,None,:]!=succ[None,:,:]),axis=2)
    assert np.array_equal(arc,arc.T)
    return task,arc


def slot_formula(e,changes):
    # Measure all one-coordinate losses from A only. Decide the predicted
    # loss for every XOR support, then check independently against all high pairs.
    def arcs(w):
        return set(zip(w,w[1:]))
    a,b=e.word_a,e.word_b
    orig=arcs(a)
    price=np.zeros(len(changes),dtype=np.int32)
    single=[]
    for j in range(e.k):
        alt=[y if c==j else x for x,y,c in zip(a,b,e.ids)]
        v=len(orig-arcs(alt))
        price+=v*((changes>>j)&1)
        single.append(v)
    directed=set()
    for i in e.arcs:
        s,t=e.ids[i:i+2]
        assert (s,t) not in directed
        directed.add((s,t))
        price-=((changes>>s)&(changes>>t)&1)
    for j in range(e.k):
        assert np.all(price<=price[changes|(1<<j)])
    return price,single


def individual(e,g,entry,stored):
    k=e.k
    baseline=account(g,e,{})[0][-1]
    gap=Threshold(g,e,baseline)
    _,_,packed=gap.classify(baseline[:,1],baseline[:,2])
    is_high=np.unpackbits(np.frombuffer(packed.to_bytes((len(baseline)+7)//8,'little'),dtype=np.uint8),
                          bitorder='little')[:len(baseline)].astype(bool)
    full=np.arange(1<<k,dtype=np.int32)
    a=full[is_high]
    assert a[0]==0 and a[-1]==(1<<k)-1
    assert entry['a']==e.a_hash and entry['b']==e.b_hash and entry['n']==g.n
    assert entry['k']==k and list(e.ids)==entry['who']
    assert a.tolist()==entry['high']
    wt=[e.ids.count(i) for i in range(k)]
    assert wt==entry['weight']
    assert round(D(entry['gap']),24)==D(stored['true_gap'])
    bit=np.array([1<<j if j>=0 else 0 for j in e.ids],np.int32)
    actual=np.where(a[:,None]&bit,np.asarray(e.word_b,np.int32),np.asarray(e.word_a,np.int32))
    task,arc=physical(actual)
    toggle=np.zeros(1<<k,np.int16)
    moved=np.zeros(1<<k,np.int16)
    classes=[]
    for i in range(k):
        toggle+=(full>>i)&1
        moved+=wt[i]*((full>>i)&1)
        for group in classes:
            if not np.any(((a>>i)^(a>>group[0]))&1):
                group.append(i)
                break
        else:
            classes.append([i])
    price,single=slot_formula(e,full)
    diff=np.bitwise_xor.outer(a,a)
    assert np.array_equal(moved[diff],task)
    assert np.array_equal(price[diff],arc)
    steps=toggle[diff]
    caps=sorted(sum(1<<i for i in cl) for cl in classes)
    d,point,sync_arcs=[int(f[caps].max()) if caps else 0 for f in (toggle,moved,price)]
    r,t,broke=[check_limit(f) for f in (steps,task,arc)]
    assert r>=d and t>=point and broke>=sync_arcs
    lattice=bool(is_high[np.bitwise_and.outer(a,a)].all() and is_high[np.bitwise_or.outer(a,a)].all())
    common=(steps<=r)&(task<=t)&(arc<=broke)
    monotone=(np.bitwise_or.outer(a,a)==a[None,:])
    jointly=bool(component(common)[-1])
    increasing=bool(component(common & monotone)[-1])
    if lattice:
        assert increasing and r==d and t==point and broke==sync_arcs
    assert (r>1)==(D(entry['gap'])>0)
    assert (r==k)==(len(a)==2 or k==0)
    witness=component(steps<=d)
    profile=dict(panel=e.tag,case=e.graph,index=keys(e)[2],k=k,labels=len(classes),above=len(a),
                 lattice=int(lattice),d=d,r=r,sync_tasks=point,r_tasks=t,r_lost=broke,
                 d_component=int(witness.sum()) if r>d else 0,gap=entry['gap'],
                 parts=' '.join(f'{v:x}' for v in caps))
    detail=dict(**profile,sync_arcs=sync_arcs,joint=int(jointly),joint_mono=int(increasing),
                same_floor=int(gap.start==gap.end),pairs=len(a)*(len(a)-1)//2,
                elementary_loss=' '.join(map(str,single)),seams=len(e.arcs),
                all_three=int((r,t,broke)==(d,point,sync_arcs)),
                full_replay_sha=sha256(baseline.astype('<i8',copy=False).tobytes()).hexdigest())
    return profile,detail


def tally(group):
    yes=[q for q in group if q['r']>1]
    first=dict(total=len(group),one=sum(q['k']==1 for q in group),dip=len(yes),
               only_ends=sum(q['above']==2 for q in yes),
               d_equals_r=sum(q['r']==q['d'] for q in yes),
               d1_obstructions=sum(q['d']==1 for q in yes),
               lattice=sum(q['lattice'] for q in yes),
               tasks_exact=sum(q['r_tasks']==q['sync_tasks'] for q in yes),
               radius={str(k):v for k,v in sorted(Counter(q['r'] for q in yes).items())},
               max_gap=max((q['r']-q['d'] for q in yes),default=0),
               max_task_gap=max((q['r_tasks']-q['sync_tasks'] for q in yes),default=0))
    def extra(a):
        return dict(records=len(a),corners=sum(1<<q['k'] for q in a),high=sum(q['above'] for q in a),
                    high_pairs=sum(q['pairs'] for q in a),lattice=sum(q['lattice'] for q in a),
                    equal_arcs=sum(q['r_lost']==q['sync_arcs'] for q in a),
                    max_arc_gap=max((q['r_lost']-q['sync_arcs'] for q in a),default=0),
                    all_three=sum(q['all_three'] for q in a),joint=sum(q['joint'] for q in a),
                    joint_mono=sum(q['joint_mono'] for q in a),
                    tight_but_not_lattice=sum(q['all_three'] and not q['lattice'] for q in a))
    return first,dict(all=extra(group),dip=extra(yes))


def run():
    candidates=list(data())
    ref={(r['panel'],r['case'],r['index']):r for r in csv.DictReader(
        (ORIG/'radius.tsv').read_text('utf8').splitlines(),delimiter='\t')}
    angles={(q['group'],q['case'],q['index']):q for q in
            (json.loads(line) for line in gzip.open(ORIG/'angles.jsonl.gz','rt'))}
    stored={(x['tag'],x['name']):x for x in csv.DictReader(
        (CONTROL/'replay.tsv').read_text('utf8').splitlines(),delimiter='\t')}
    assert len(angles)==len(ref)==len(stored)==len(candidates)==943
    archive={r['name']:r for r in archived_bench()}
    current=None
    details=[]
    for e in sorted(candidates,key=lambda w:w.graph):
        if current!=e.graph:
            if e.calibration:
                arena=raw_bench(archive[e.graph])
            else:
                path=ROOT/'build'/'given-routes'/('probes' if e.tag=='record' else 'dev')/(e.graph+'.in')
                arena,_=native_bytes(path.read_bytes(),e.word_a)
            g=Graph(arena)
            current=e.graph
        assert g.sha==e.graph_sha
        key=keys(e)
        result,detail=individual(e,g,angles.pop(key),stored.pop(e.key))
        expected=ref.pop(key)
        assert {k:str(v) for k,v in result.items()}==expected,(key,result,expected)
        details.append(detail)
    assert not ref and not angles and not stored
    reference=json.loads((ORIG/'radius.json').read_text('utf8'))
    stats={}
    for label in ('record','4','6','H','P','S','Z','total'):
        cohort=[q for q in details if label=='total' or q['panel'].startswith(label)]
        matched,new=tally(cohort)
        assert reference[label]==matched
        stats[label]=new
    print(stats['total'])
    fp=io.StringIO()
    writer=csv.DictWriter(fp,fieldnames=details[0],delimiter='\t',lineterminator='\n')
    writer.writeheader()
    writer.writerows(details)
    return {'checked.tsv':fp.getvalue().encode(),'checked.json':(json.dumps(stats,indent=2)+'\n').encode()}


if __name__=='__main__':
    for file,body in run().items():
        path=HERE/file
        if sys.argv[1:]==['--record'] and not path.exists(): path.write_bytes(body)
        else: assert path.read_bytes()==body
        print(file,sha256(body).hexdigest())
