"""Independent physical objective/geometry and exhaustive native tiny quartet audit."""
from pathlib import Path
import argparse,hashlib,itertools,json,math,random,subprocess as sp,tempfile
def rawcost(j,L,pi):
    # Pair expansion deliberately different from length recurrence in checker.
    return sum(L*t[2]+t[1]*t[3] for t in j)+sum(j[x][1]*j[y][2] for i,x in enumerate(pi) for y in pi[i+1:])
def bill(p,j,L,S,R,E,W):
    n=len(j);pos=[None]*n
    for i,x in enumerate(p):pos[x]=i
    c=rawcost(j,L,p)
    valid=all(l<=pos[x]<=h for x,(l,h) in enumerate(W)) and all(pos[x]<pos[y] for x,y in E)
    return valid,c,sum(S[x][y] for x,y in zip(p,p[1:])),sum(R[x][y] for x,y in zip(p,p[1:]))
def score(b,Q,n,B):
    ok,c,g,r=b
    den=Q+100000*(n-1)
    return (100*(Q+g)/den if den else 100)*math.exp(-c/B-r/500000)
def dec(x):return str(x//1000)+('.%03d'%(x%1000) if x%1000 else '')
def write(path,j,L,B,S,R,E,W):
    with path.open('w') as f:
        pr=lambda q:f.write(' '.join(map(str,q))+'\n');pr([len(j),L,B])
        for q,o,p,fee in j:pr([dec(q),o,p,fee])
        for M in (S,R):
            for row in M:pr([dec(x) for x in row])
        pr([len(E)])
        for a,b in E:pr([a+1,b+1])
        for a,b in W:pr([a+1,b+1])
def pressure(n,seed,kind):
    r=random.Random(seed);nodes=list(range(n));r.shuffle(nodes)
    A,C,B,D=(n//10-1,3*n//10-1,3*n//5-1,9*n//10-1);seats=[A,C,B,D]
    j=[(100000,0,1,1) for _ in nodes];W=[(0,n-1) for _ in nodes];S=[[0]*n for _ in nodes];R=[[0]*n for _ in nodes];E=[]
    for a in range(n):W[nodes[a]]=(a,a)
    for a in (A,B):W[nodes[a]]=(A,B)
    for a in (C,D):W[nodes[a]]=(C,D)
    if kind=='fee':
        # Four vectors + one nonmoving price-making filler. The two positive
        # unary bills are smaller than the -40e6 determinant correction jointly.
        for a,(o,p) in zip(seats,[(10000,1000),(5000,2000),(30000,5000),(25000,4000)]):j[nodes[a]]=(100000,o,p,1)
        j[nodes[B+1]]=(100000,30000,1,1)
        budget=rawcost(j,1,nodes)
    else:
        E=[(nodes[A],nodes[C]),(nodes[B],nodes[D])]
        # Noncontact static gain at four remote ports; singles AB and CD violate
        # different arrows, although doing them at once is legal.
        p=nodes[:];p[A],p[B]=p[B],p[A];p[C],p[D]=p[D],p[C]
        for a in seats:S[p[a-1]][p[a]]=100000;S[p[a]][p[a+1]]=100000
        budget=rawcost(j,1,nodes)
    return (nodes,j,1,budget,S,R,E,W),(A,C,B,D)
def tiny(n,seed):
    r=random.Random(seed);nodes=list(range(n));r.shuffle(nodes)
    L=r.randrange(1,200000);J=[(r.randrange(100001) if seed%11 else 0,r.randrange(0,50001),r.randrange(1,10001),r.randrange(1,10001)) for _ in nodes]
    W=[(0,0)]*n
    for a,x in enumerate(nodes):
        if seed%5==0:W[x]=(0,n-1)
        elif seed%5==1:W[x]=(a,a)
        else:W[x]=(r.randrange(a+1),r.randrange(a,n))
    E=[]
    for a,x in enumerate(nodes):
        for b in range(a+1,n):
            if seed%7 and r.random()<(.06+.21*(seed%3)):E.append((x,nodes[b]))
    S=[[r.randrange(100001) for _ in nodes] for _ in nodes];R=[[r.randrange(1001) for _ in nodes] for _ in nodes]
    if seed%11==0:
        for x,y in zip(nodes,nodes[1:]):S[x][y]=0
    rootbill=rawcost(J,L,nodes);budget=rootbill if seed%3==0 else rootbill+r.randrange(1,100000001)
    return nodes,J,L,budget,S,R,E,W
def apply(p,pairs):
    z=p[:]
    for a,b in pairs:z[a],z[b]=z[b],z[a]
    return z
def call(d,exe,data,mode):
    nodes,J,L,B,S,R,E,W=data;inp=d/'x.in';out=d/'x.out';write(inp,J,L,B,S,R,E,W);out.write_text(' '.join(str(x+1) for x in nodes)+'\n')
    return json.loads(sp.check_output([exe,inp,out,mode])),hashlib.sha256(inp.read_bytes()).hexdigest(),hashlib.sha256(out.read_bytes()).hexdigest()
def basic(d,exe,N):
    out={'seeds':N,'all_quartet_matchings':0,'native_geometry':0,'native_paid':0,'native_positive':0,'numbers_of_cases_with_positive':0,'budget_rescues':0,'geometry_rescues':0}
    for seed in range(N):
        n=4+seed%9;nodes,J,L,B,S,R,E,W=data=tiny(n,44002000+seed);r,_,_=call(d,exe,data,'micro')
        b=lambda z:bill(z,J,L,S,R,E,W);root=b(nodes);Q=sum(t[0] for t in J);orig=score(root,Q,n,B);cand={}
        for pr in itertools.combinations(range(n),2):
            z=b(apply(nodes,[pr]));cand[pr]=z
        allcount=geom=paid=pos=rescued=br=0;best=0
        for a,b0,c,e in itertools.combinations(range(n),4):
            for x,y in [((a,b0),(c,e)),((a,c),(b0,e)),((a,e),(b0,c))]:
                allcount+=1;z=b(apply(nodes,[x,y]))
                if not z[0]:continue
                geom+=1
                if z[1]>B:continue
                paid+=1;gain=score(z,Q,n,B)-orig
                if gain<=1e-11:continue
                pos+=1;best=max(best,gain)
                if not cand[x][0] or not cand[y][0]:rescued+=1
                if max(cand[x][1],cand[y][1])>B:br+=1
        assert abs(best-r['modes']['all']['gain'])<1e-10 and pos==r['modes']['all']['positive_proposals'],(seed,r,best,pos)
        assert br==r['modes']['budget_unlocked']['positive_proposals'] and rescued==r['modes']['D_unlocked']['positive_proposals']
        for k,v in [('all_quartet_matchings',allcount),('native_geometry',geom),('native_paid',paid),('native_positive',pos),('budget_rescues',br),('geometry_rescues',rescued)]:out[k]+=v
        out['numbers_of_cases_with_positive']+=bool(pos)
    return out
def pressureaudit(d,exe):
    rows=[]
    for n in (50,100,250,500):
      for kind in ('fee','precedence'):
        seed=910731+n*13+(kind=='fee');data,axes=pressure(n,seed,kind);r,ih,oh=call(d,exe,data,'all');nodes,J,L,B,S,R,E,W=data
        A,C,Wb,D=axes;Q=sum(t[0] for t in J);states={}
        for k,c in [('00',[]),('10',[(A,Wb)]),('01',[(C,D)]),('11',[(A,Wb),(C,D)])]:
            z=bill(apply(nodes,c),J,L,S,R,E,W);states[k]={'geometry':z[0],'C':z[1],'G_milli':z[2],'R_milli':z[3],'paid':z[1]<=B,'score_if_feasible':score(z,Q,n,B)}
        # All originally legal windows preserve these four seats; enumerate every native
        # candidate arrangement (at most 24) to check actual domain, not just 2-swap pool.
        seq=nodes[:];maxs=-1;legal=0;alltop=[]
        for perm in itertools.permutations([nodes[a] for a in axes]):
            for a,x in zip(axes,perm):seq[a]=x
            z=bill(seq,J,L,S,R,E,W)
            if not z[0] or z[1]>B:continue
            legal+=1;v=score(z,Q,n,B)
            if v>maxs+1e-11:maxs=v;alltop=[perm]
            elif abs(v-maxs)<1e-11:alltop.append(perm)
        q=r['modes']['long'];assert q['gain']>0 and abs(maxs-r['base']-q['gain'])<1e-10
        assert r['positive_singles']==0 and abs(r['modes']['long_no_contact']['gain']-q['gain'])<1e-10
        assert q['moves']==[[A,Wb],[C,D]] and r['modes']['naive_long']['gain']==0
        if kind=='fee':
            assert not states['10']['paid'] and not states['01']['paid'] and states['11']['paid'] and r['modes']['positive_det_essential']['gain']>0
        else:assert not states['10']['geometry'] and not states['01']['geometry'] and r['modes']['D_unlocked']['gain']>0
        rows.append(dict(kind=kind,n=n,seed=seed,input_sha256=ih,order_sha256=oh,legal_full_native_domain=legal,top_count=len(alltop),states=states,best=q,
                         best_budgeted_open1=r['modes']['seedopen1_long']['gain'],best_starting_from_legal_single=r['modes']['seed64_long']['gain']))
    return rows
if __name__=='__main__':
 ap=argparse.ArgumentParser();ap.add_argument('exe');ap.add_argument('output');ap.add_argument('--seeds',type=int,default=180);a=ap.parse_args()
 with tempfile.TemporaryDirectory(prefix='cf-fee-bridge-audit-') as tmp:
    d=Path(tmp);out={'small':basic(d,a.exe,a.seeds),'pressure':pressureaudit(d,a.exe)}
 Path(a.output).write_text(json.dumps(out,indent=2,sort_keys=True)+'\n');print(out['small']);print([(t['kind'],t['n'],t['best']['gain']) for t in out['pressure']])
