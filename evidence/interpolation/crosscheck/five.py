"""The fixed 10-task / 32-corner input. Enumerate only its prescribed words."""
from itertools import product, permutations
from types import SimpleNamespace
from decimal import Decimal as D
from independent import HERE, direct, split, check_edges, sha256


def fixed_input():
    g = SimpleNamespace(n=10,L=1,B=10,Q=10000,quality=[0]+[1000]*10,O=[0]*11,
                        p=[0]+[1]*10,q=[0]+[1]*10,edges=[])
    slots = 'BBCCDAADEE'
    g.windows = [(0,0)]+[(slots.index(c)+1, slots.rindex(c)+1) for c in slots]
    g.G = [[10000 if i and j and i!=j else 0 for j in range(11)] for i in range(11)]
    g.R = [[0]*11 for _ in range(11)]
    for i,j,v in ((2,1,8),(4,3,8),(7,6,13),(10,9,5),(1,4,15),
                  (3,8,12),(8,6,8),(8,7,3),(5,10,16)):
        g.G[i][j] = 1000*v
    lines = ['10 1 10'] + ['1 0 1 1']*10
    for mat in (g.G, g.R):
        for row in mat[1:]:
            lines.append(' '.join(str(x//1000) for x in row[1:]))
    lines.append('0')
    lines.extend(f'{l} {r}' for l,r in g.windows[1:])
    data = ('\n'.join(lines)+'\n').encode('ascii')
    assert all(0<=v<=100000 and v%1000==0 for row in g.G for v in row)
    assert all(g.G[i][i]==0 for i in range(1,11))
    a = tuple(range(1,11))
    b = tuple(slots.index(x)+slots.rindex(x)+2-i for i,x in enumerate(slots,1))
    assert b==(2,1,4,3,8,7,6,5,10,9)
    owners,raw,_ = split(a,b)
    assert raw==5 and ''.join('BCDAE'[i] for i in owners)==slots
    check_edges(5,[(i,j) for i,j in zip(owners,owners[1:]) if i!=j])
    return g,slots,a,b,data


def run():
    g,slots,a,b,data = fixed_input()
    out = ['active\tword\tcost\tsum_QG\trisk\tdelta_G\tpoints']
    delta = {}
    for bits in product((0,1), repeat=5):
        A,B,C,Dd,E = bits
        s=''.join(c for c,on in zip('ABCDE',bits) if on)
        r=tuple(y if c in s else x for c,x,y in zip(slots,a,b))
        cost,h,risk = direct(g,r)
        d = 3*A-2*B-2*C-2*Dd-5*E+5*B*C+2*C*Dd-5*A*Dd+6*Dd*E
        assert cost==g.B==10 and risk==0 and h==(100+d)*2000
        delta[s]=d
        points=D(100+d)*100/910*(-D(1)).exp()
        out.append(f"{s or '-'}\t{' '.join(map(str,r))}\t{cost}\t{h//2000}\t{risk}\t{d}\t{points:.15f}")
    route = ('','A','AB','ABC','BC','BCD','BCDE','ABCDE')
    assert all(len(set(x)^set(y))==1 for x,y in zip(route,route[1:]))
    assert [delta[x] for x in route]==[0,3,1,4,1,1,2,0]
    # Directly inspect all 120 one-way orders. No connectivity routine involved.
    minima = []
    for perm in permutations('ABCDE'):
        minima.append(min(delta[''.join(sorted(perm[:j]))] for j in range(6)))
    assert len(minima)==120 and max(minima)==-1
    print('input_sha256',sha256(data).hexdigest())
    print('monotone_minima', {x:minima.count(x) for x in sorted(set(minima))})
    print('allow_returns', [delta[x] for x in route])
    print('raw_gap',D(100)/910*(-D(1)).exp())
    return {'five.in':data, 'five.tsv':('\n'.join(out)+'\n').encode('ascii')}


if __name__=='__main__':
    import sys
    for filename,data in run().items():
        if sys.argv[1:]==['--record']: (HERE/filename).write_bytes(data)
        else: assert (HERE/filename).read_bytes()==data
