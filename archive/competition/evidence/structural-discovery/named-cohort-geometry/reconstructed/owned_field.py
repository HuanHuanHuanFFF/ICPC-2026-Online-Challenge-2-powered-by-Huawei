from pathlib import Path
from fractions import Fraction
import json, hashlib, random
from ordered_blocks import OrderedBlocks
from projected_fee import FeeGate,raw_full
from tariff_cut import TariffCut
from safe_swaps import SafeSwap
from pin_oracle import Pins
D=Path(__file__).resolve().parent
def two_inputs():
    src=(D/'owned_reference_generator.py').read_bytes()
    assert hashlib.sha1(('blob '+str(len(src))+'\0').encode()+src).hexdigest()=='48d6ee65ccb269d32d8da8028b689340fa4d8dc3'
    local=D/'field-owned';raw=local/'raw';local.mkdir(exist_ok=True)
    if not raw.exists():
        # These two changes restrict only the output root and independent seed loop.
        code=src.decode()
        x="P=Path('inputs/h10-independent')";y=" for arm in range(2):"
        assert code.count(x)==code.count(y)==1
        code=code.replace(x,'P=Path('+repr(str(raw))+')').replace(y,' if t not in (0,5): continue\n for arm in (0,):')
        # Generator's private baseline variable stays in this disposable global namespace.
        exec(compile(code,'owned_two_fixed_seeds','exec'),{})
    paths=[raw/'wide-dag-0.in',raw/'narrow-zip-0.in'];return paths
def parse(path):
    data=path.read_bytes();it=iter(data.splitlines())
    n,L,B=map(int,next(it).split())
    V=[tuple(map(int,next(it).split())) for i in range(n)]
    Qm=sum(v[0] for v in V)*1000;O=[v[1] for v in V];p=[v[2] for v in V];q=[v[3] for v in V]
    G=[[1000*int(s) for s in next(it).split()] for _ in range(n)]
    def permille(s):
        a,b=s.split(b'.');return int(a)*1000+int(b.ljust(3,b'0'))
    R=[[permille(s) for s in next(it).split()] for _ in range(n)]
    edge=[tuple(v-1 for v in map(int,next(it).split())) for _ in range(int(next(it)))]
    win=[tuple(v-1 for v in map(int,next(it).split())) for _ in range(n)]
    assert next(it,None) is None
    return n,L,B,O,p,q,Qm,G,R,edge,win,hashlib.sha256(data).hexdigest()
def single(path):
    n,L,B,O,p,q,Qm,G,R,e,win,sha=parse(path)
    free=OrderedBlocks(win,e,[]);w=free.witness(());assert w
    words=[w[n//3:n//3+2],w[2*n//3:2*n//3+2]]
    S=OrderedBlocks(win,e,words);assert S.valid
    f=FeeGate(S,O,p,q,L);pins=Pins(S);d1,d2=f.dom
    assert all(pins.accepts([(i,x)])==(x in d) for i,d in enumerate(f.dom,1) for x in range(S.c+1))
    total=len(d1)*len(d2);ordered=sum(x<=y for x in d1 for y in d2)
    joint=sum(pins.accepts([(1,x),(2,y)]) for x in d1 for y in d2)
    E=sorted(S.Ext,key=lambda i:(Fraction(O[i],p[i]),i));mid=E[len(E)//2];ratios=[(0,1),(1,1),(O[mid],p[mid])]
    bounds={}
    z=f.solve();bounds['zero_identity']=[z['lower'],z['raw_witness_cost']]
    for u,v in ratios:
        t=TariffCut(f,u,v,True).solve();bounds[f'tariff_{u}/{v}']=[t['lower_ceil'],t['budget_checked_edf_cost'],t['sorted_identity_witness_cost']]
    ext=sorted(S.Ext,key=lambda i:(O[i],-p[i],i));key={u:j for j,u in enumerate(ext)};adj=list(zip(ext,ext[1:]));used=set(adj);rng=random.Random(12190839);rand=[]
    while len(rand)<min(256,S.c*(S.c-1)//2-len(adj)):
        a,b=rng.sample(ext,2)
        if key[a]>key[b]:a,b=b,a
        if (a,b) in used:continue
        rand.append((a,b));used.add((a,b))
    sw=SafeSwap(S,O,p,q,L,B,Qm,G,R)
    def measure(seq):
        d=dict(n=len(seq),known_forced_in_priority=0,known_forced_opposite=0,new_geometry=0,new_fee=0,new_true_score=0)
        for a,b in seq:
            out=sw.certify(a,b)
            if out.get('forced'):d['known_forced_in_priority']+=1
            elif out.get('forced_opposite'):d['known_forced_opposite']+=1
            else:
                d['new_geometry']+=out['geometry'];d['new_fee']+=out['fee'];d['new_true_score']+=out['score']
        return d
    return dict(filename=path.name,sha256=sha,n=n,edges=len(e),original_B=B,dates_only_EDF_actual_cost=raw_full(w,O,p,q,L),
                marked_words_source_IDs_1based=[[u+1 for u in b] for b in words],single_true_counts=[len(d1),len(d2)],
                product=total,after_order_nonoverlap=ordered,actual_joint_geometry=joint,closure_nodes=len(S.G),closure_implications=sum(map(len,S.G)),
                lower_and_labelled_costs=bounds,orientation_certificate_counts={'all_adjacent_in_fee_priority':measure(adj),'fixed_random_other_pairs':measure(rand)})
if __name__=='__main__':
    results=[single(p) for p in two_inputs()]
    print(json.dumps(dict(scope='preregistered two user-owned, nonofficial cases; no baseline search and no generator reference word used in probe',
                          generator_blob='48d6ee65ccb269d32d8da8028b689340fa4d8dc3',cases=results),indent=2))
