from projected_fee import strongly_connected
class Pins:
    """After SCC reachability, simultaneous pins (block b, exterior rank x) test in O(number_pins^2)."""
    def __init__(self,S):
        self.S=S
        if not S.valid:raise ValueError("empty geometry")
        labels=strongly_connected(S.G);dense={v:i for i,v in enumerate(dict.fromkeys(labels))}
        C=self.C=[dense[v] for v in labels];m=len(dense);D=[set() for _ in range(m)];ind=[0]*m
        for u,vs in enumerate(S.G):
            for v in vs:
                a,b=C[u],C[v]
                if a!=b and b not in D[a]:D[a].add(b);ind[b]+=1
        topo=[i for i in range(m) if ind[i]==0]
        for u in topo:
            for v in D[u]:
                ind[v]-=1
                if not ind[v]:topo.append(v)
        assert len(topo)==m
        F=self.F=[1<<i for i in range(m)]
        for u in reversed(topo):
            for v in D[u]:F[u]|=F[v]
    def accepts(self,pins):
        S=self.S;C=self.C;F=self.F;pos=F[C[0]];neg=1<<C[1]
        for b,x in pins:
            if not 1<=b<=S.g or not 0<=x<=S.c:return False
            pos|=F[C[S.node(x,b)]];neg|=1<<C[S.node(x-1,b)]
        return not pos&neg
