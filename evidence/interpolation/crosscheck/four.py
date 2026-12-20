"""Four fixed permutations have additive Q+G and C. The log alone creates a dip."""
from types import SimpleNamespace
from decimal import Decimal as D
from itertools import permutations
import sys
from independent import HERE,sha256,split,direct,levels


def run():
    g=SimpleNamespace(n=4,L=1,B=100,Q=80000,quality=[0]+[20000]*4,
                      p=[0,10,1,1,10],O=[0,0,2,2,0],q=[0,1,1,1,1],
                      edges=[],windows=[None,(1,2),(1,2),(3,4),(3,4)],
                      G=[[0]*5 for _ in range(5)],R=[[0]*5 for _ in range(5)])
    g.G[2][1],g.G[3][4]=19900,20000
    lines=['4 1 100']
    for i in range(1,5):
        lines.append(f'20 {g.O[i]} {g.p[i]} 1')
    for mat in (g.G,g.R):
        lines.extend(' '.join(str(D(x)/1000) for x in row[1:]) for row in mat[1:])
    lines+=['0','1 2','1 2','3 4','3 4']
    data=('\n'.join(lines)+'\n').encode()
    a=(1,2,3,4)
    b=(2,1,4,3)
    assert split(a,b)==([0,0,1,1],2,2)
    words=[w for w in permutations(a) if set(w[:2])=={1,2}]
    assert words==[a,(1,2,4,3),(2,1,3,4),b]
    table=[direct(g,w) for w in words]
    for col in zip(*table):
        assert col[0]+col[3]==col[1]+col[2]
    assert all(c<g.B and not r for c,h,r in table)
    assert all(g.G[i][j]==0 for i in (1,2) for j in (3,4))
    direct_z=levels(table,g.B,1)
    chord_z=levels(table,g.B,1,True)
    assert max(direct_z[1:3])<min(direct_z[0],direct_z[-1])
    assert min(chord_z[1:3])>min(chord_z[0],chord_z[-1])
    report=['word\tcost\tQ+G\trisk\tpoints\tchord_points']
    for w,(c,h,r),x,y in zip(words,table,direct_z,chord_z):
        p=D(100)*h/760000*(-D(c)/100).exp()
        q=D(50)*y.exp()/380000
        assert abs(p-D(50)*x.exp()/380000)<D('1e-65')
        report.append(f"{''.join(map(str,w))}\t{c}\t{D(h)/2000}\t{r}\t{p:.18f}\t{q:.18f}")
    print(*report,sep='\n')
    return {'four.in':data,'four.tsv':('\n'.join(report)+'\n').encode()}


if __name__=='__main__':
    for name,data in run().items():
        if sys.argv[1:]==['--record']: (HERE/name).write_bytes(data)
        else: assert (HERE/name).read_bytes()==data
        print(name,sha256(data).hexdigest())
