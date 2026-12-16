"""Seek a proper fractional obstruction even after separating every single-center capacity cut."""
from price_gap import np,random,itertools,argparse
def capacity(a,b,pred):
    n=len(a)
    for i,S in enumerate(pred):
        if len(S)<2:continue
        for h in range(1,n-1):
            c=sorted([int(a[j]>=h)+int(b[j]>=h) for j in S],reverse=True)
            u=max(0,int(a[i])-h);v=max(0,int(b[i])-h)
            if any(sum(c[:s])>min(s,u)+min(s,v) for s in range(1,len(S)+1)):return False
    return True
def local_pair(A,B,pred,succ):
    # For each center independently, embed all its predecessors and successors
    # into two distinct-slot assignments respecting their relation to the center.
    n=len(A)
    for y in range(n):
        tasks=pred[y]+[y]+succ[y]
        if len(tasks)==1:continue
        mark=len(pred[y]);K=len(tasks)
        for mask in range(1<<(K-1)):
            first=[int((A if (mask>>i)&1 else B)[x]) for i,x in enumerate(tasks)]
            if len(set(first))!=K or any(t>=first[mark] for t in first[:mark]) or any(t<=first[mark] for t in first[mark+1:]):continue
            rest=[int((B if (mask>>i)&1 else A)[x]) for i,x in enumerate(tasks)]
            if len(set(rest))==K and all(t<rest[mark] for t in rest[:mark]) and all(t>rest[mark] for t in rest[mark+1:]):break
        else:return False
    return True
def search(lim,lo,strong=False):
    r=random.Random(83969)
    for n in range(lo,9):
        perm=np.array(list(itertools.permutations(range(n))),dtype=np.int16)
        for case in range(lim):
            w=np.array([(r.randrange(i+1),r.randrange(i,n)) for i in range(n)])
            if case%3==0:w[:]=[0,n-1]
            if any(x==y for x,y in w):continue
            a,b=[],[]
            for i in range(n):
                for j in range(i+1,n):
                    if r.random()<.25:a.append(i);b.append(j)
            if not a:continue
            p=perm[((perm>=w[:,0])&(perm<=w[:,1])).all(1)]
            h=p[(p[:,a]<p[:,b]).all(1)]
            if len(h)<3 or (h.max(0)==h.min(0)).any():continue
            ok=np.zeros((n,n),bool);ok[np.arange(n),h]=1
            v=p[ok[np.arange(n),p].all(1)]
            arc=(h[:,:,None]<h[:,None,:]).all(0)
            x,y=np.where(arc)
            pred=[np.flatnonzero(q).tolist() for q in arc.T];succ=[np.flatnonzero(q).tolist() for q in arc]
            invalid=v[~(v[:,x]<v[:,y]).all(1)]
            if not len(invalid):continue
            for _ in range(12):
                o=np.array([r.randrange(15) for i in range(n)],dtype=np.int16)
                best=np.max(h@o);bad=invalid[(invalid@o)>best]
                if not len(bad):continue
                for z in bad[:min(64,len(bad))]:
                    alt=v[v@o>2*best-z@o]
                    u=alt[(np.minimum(alt[:,x],z[x])<np.minimum(alt[:,y],z[y])).all(1)&
                          (np.maximum(alt[:,x],z[x])<np.maximum(alt[:,y],z[y])).all(1)]
                    for t in u:
                        if not capacity(z,t,pred) or not capacity(n-1-z,n-1-t,succ):continue
                        if strong and not local_pair(z,t,pred,succ):continue
                        print('size',n,'case',case,'windows',w.tolist(),'arcs',list(zip(a,b)),'O',o.tolist())
                        print('position vectors',z.tolist(),t.tolist(),'true-best',best,'witness',h[np.argmax(h@o)].tolist())
                        return
        print('none',n,lim,flush=True)
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--search',type=int,default=600);p.add_argument('--lo',type=int,default=5)
    p.add_argument('--strong',action='store_true')
    o=p.parse_args();search(o.search,o.lo,o.strong)
