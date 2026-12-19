from fractions import Fraction as F
from itertools import permutations,combinations
from random import Random
import json
from ordered_blocks import OrderedBlocks
from ordered_check import direct_ok
from projected_fee import raw_full
from safe_swaps import SafeSwap

def score_cmp(a,b,Q,B):
    if a==b:return 0
    ca,ga,ra=a;cb,gb,rb=b;A=Q+ga;D=Q+gb
    if min(A,D)==0:return (A>0)-(D>0)
    target=F(ca-cb,B)+F(ra-rb,500000)
    if A==D:return (target<0)-(target>0)
    x=F(A-D,A+D);z=x;partial=F(0)
    for k in range(1,100):
        partial+=2*z/(2*k-1);z*=x*x
        rem=2*abs(z)/((2*k+1)*(1-x*x))
        if partial-rem>target:return 1
        if partial+rem<target:return -1
    raise ArithmeticError("unresolved rational enclosure")

def point(w,O,p,q,L,G,R):
    return raw_full(w,O,p,q,L),sum(G[i][j] for i,j in zip(w,w[1:])),sum(R[i][j] for i,j in zip(w,w[1:]))
def micro():
    rr=Random(202612190850);cases=112;perm=geo=fee=nonpareto=obj=comparisons=actual_loss=hard_states=objectives=0
    for rep in range(cases):
        n=4+rep%4;M=[[n//2]];d=rep%5;w=[(0,n-1) if d<=2 else (rr.randrange(i+1),rr.randrange(i,n)) for i in range(n)]
        edges=[] if d<=2 else [(i,j) for i in range(n) for j in range(i+1,n) if rr.random()<.12]
        O=[rr.randrange(21) for _ in range(n)];p=[rr.randrange(1,12) for _ in range(n)];q=[1]*n;L=1;Q=0 if d==0 else 400000
        if d<=1:p=[7]*n
        G=[[0 if d==0 else rr.randrange(2 if d in (1,3) else 901) for _ in range(n)] for i in range(n)]
        R=[[0 if d in (0,1,3) else rr.randrange(1001) for _ in range(n)] for i in range(n)]
        B=raw_full(tuple(range(n)),O,p,q,L)+rr.randrange(4);S=OrderedBlocks(w,edges,M);assert S.valid
        sw=SafeSwap(S,O,p,q,L,B,Q,G,R);E=sorted(S.Ext,key=lambda i:(O[i],-p[i],i));cert={}
        for u,v in combinations(E,2):
            c=sw.certify(u,v);cert[u,v]=c
            if c.get('forced'):continue
            geo+=c['geometry'];fee+=c['fee'];obj+=c['score'];nonpareto+=c['fee'] and not(O[u]<=O[v] and p[u]>=p[v])
        valid={}
        for a in permutations(range(n)):
            perm+=1;t=direct_ok(a,w,edges,M)
            if t is not None:valid[a]=(t,point(a,O,p,q,L,G,R))
        before={};after={}
        for a,(t,x) in valid.items():
            pos={v:i for i,v in enumerate(a)}
            sortedfee=sortedscore=True
            for (u,v),c in cert.items():
                if pos[u]<pos[v]:continue
                if c['geometry']:
                    b=list(a);b[pos[u]],b[pos[v]]=b[pos[v]],b[pos[u]];b=tuple(b)
                    assert b in valid and valid[b][0]==t
                    y=valid[b][1]
                    if c['fee']:assert y[0]<=x[0];sortedfee=False
                    if c['score']:
                        assert score_cmp(y,x,Q,B)>=0;actual_loss+=y[1]<x[1];comparisons+=1;sortedscore=False
            z=before.setdefault(t,{'cost':10**30,'best':None});z['cost']=min(z['cost'],x[0])
            if x[0]<=B and (z['best'] is None or score_cmp(x,z['best'],Q,B)>0):z['best']=x
            z=after.setdefault(t,{'cost':10**30,'best':None})
            if sortedfee:z['cost']=min(z['cost'],x[0])
            if x[0]<=B and sortedscore and (z['best'] is None or score_cmp(x,z['best'],Q,B)>0):z['best']=x
        for t,a in before.items():
            assert after[t]['cost']==a['cost'];hard_states+=1
            if a['best'] is None:assert after[t]['best'] is None
            else:assert score_cmp(a['best'],after[t]['best'],Q,B)==0;objectives+=1
    return dict(models=cases,original_full_orders=perm,new_pair_geometry_certificates=geo,new_nonincrease_fee=fee,
                fee_safe_pairs_not_componentwise_Pareto=nonpareto,new_score_safe_pairs=obj,actual_inverted_native_score_swaps=comparisons,
                score_safe_swaps_that_lost_positive_raw_synergy=actual_loss,all_start_exact_min_fee_unchanged=hard_states,
                affordable_start_max_nonlinear_score_values_unchanged=objectives)

def fullshape():
    n=500;mark=(249,250);O=[100*i for i in range(n)];p=[10000]*n;q=[1]*n;L=1;B=25_000_000_000_000;Q=n*100000
    G=[[5000+int(j==mark[0] and i%2==1) for j in range(n)] for i in range(n)]
    R=[[1000*int(i==mark[1] and j not in mark) for j in range(n)] for i in range(n)]
    wins=[(0,n-1)]*n;S=OrderedBlocks(wins,[],[mark]);E=S.Ext;A=SafeSwap(S,O,p,q,L,B,Q,G,R)
    certs=[A.certify(u,v) for u,v in zip(E,E[1:])]
    assert all(c['score'] and min(c['score_certificate_margin'].values())>0 for c in certs)
    candidates={};best=None;ties=[];low=high=None
    for x in range(len(E)+1):
        word=tuple(E[:x])+mark+tuple(E[x:]);v=point(word,O,p,q,L,G,R);assert v[0]<=B
        low=v[0] if low is None else min(low,v[0]);high=v[0] if high is None else max(high,v[0])
        if (v[1],v[2]) not in candidates or v[0]<candidates[v[1],v[2]][0]:candidates[v[1],v[2]]=v
        z=1 if best is None else score_cmp(v,best,Q,B)
        if z>0:best=v;ties=[x]
        elif z==0:ties.append(x)
    u,v=10,11;rest=[i for i in E if i not in (u,v)];prefix=[i for i in rest if i<u];suffix=[i for i in rest if i>v]
    old=tuple(prefix+[v]+list(mark)+[u]+suffix);new=tuple(prefix+[u]+list(mark)+[v]+suffix)
    a=point(old,O,p,q,L,G,R);b=point(new,O,p,q,L,G,R)
    assert b[1]==a[1]-1 and a[0]-b[0]==3_000_000 and a[0]<=B and score_cmp(b,a,Q,B)==1
    return dict(n=n,complete_external_order_fixed_by_new_certificates=len(certs),fully_free_geometry_words_before_quotient='499! for one fixed ordered adjacent pair (all originals unconstrained)',all_physical_starts_independently_scored=len(E)+1,
                min_lexicographic_certificate_margin=min(min(c['score_certificate_margin'].values()) for c in certs),
                hard_B=B,raw_cost_range_after_proved_sort=[low,high],distinct_final_synergy_risk_categories=len(candidates),
                globally_optimal_conditional_start_0based=ties,global_attaining_raw_C_Gm_Rm=best,
                actual_swap_old=a,actual_swap_new=b,compare_method='integer Taylor enclosures for log ratios, not floating optimizers',
                scope='Synthetic explicit fixture; general eligibility requires the strict original data certificate. Objective-safe edges on the two owned field probes were zero.')

if __name__=='__main__':print(json.dumps(dict(scope='new small all-order checks plus designed n=500 proof fixture',micro=micro(),special=fullshape()),indent=2))
