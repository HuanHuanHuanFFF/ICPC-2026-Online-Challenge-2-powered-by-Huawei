"""Read frozen score rows only. All orders use strict integers or verified intervals."""

from collections import Counter,defaultdict
from fractions import Fraction as F
from hashlib import sha256
from itertools import pairwise
from pathlib import Path
import gzip
import json
from signatures import distances

HERE=Path(__file__).resolve().parent
FILES={
    'bills':'c84753e2b726233caff9c34f307e5af3ce3a13be066efd17712557f3ce6e2d8f',
    'words':'2e805451b8b555ecff8d05e8d259536e23c5769c7de01cca1f2566f0b3c8f0bf',
    'nearby':'2e059d6d2ca53f938da4e6e3af0eace1bbc2ac3d028ddd2123f781eeb376b5cb',
}
UNIT=10**32
PREC=10**45
K=(2,3,5,10,20,50)
FILTER={'REC','past-final','clock-end','archived','root','label','ridgeDev','poolDev'}


def frozen(name):
    folder=HERE if name=='nearby' else HERE.parent/'records'
    raw=(folder/(name+'.json.gz')).read_bytes()
    assert sha256(raw).hexdigest()==FILES[name]
    return json.loads(gzip.decompress(raw))


def score(h,d,u,b):
    """Enclose exp(-d/b) by a short alternating series at d/(16 b) and four squares."""
    assert 0<h<=u and 0<=d<=2*b
    top=bot=term=1
    for i in range(1,30):
        top=top*(16*b)*i-term*d
        bot=bot*(16*b)*i
        term*=-d
        if i==28:
            hi=-(-top*PREC//bot)
    lo=top*PREC//bot
    for _ in range(4):
        lo=lo*lo//PREC
        hi=-(-hi*hi//PREC)
    a,v=100*h*UNIT,u*PREC
    lo,hi=a*lo//v,-(-a*hi//v)
    assert 0<=hi-lo<=1
    return lo,hi


def bits(mask):
    while mask:
        one=mask&-mask
        yield one.bit_length()-1
        mask-=one


class Menu:
    def __init__(self,data,nearby=None,words=None):
        self.name=data['name']
        self.kind=data['kind']
        self.zero=not any(data['diagonal'])
        self.tasks=data['n']
        self.b=500000*data['B']
        self.u=data['Q']+100000*(self.tasks-1)
        records=data['readings']
        self.n=len(records)
        keys=sorted(records)
        self.budgets={key:(data['Q']+r['g'],500000*r['C']+data['B']*r['r']) for key,r in records.items()}
        values={key:score(h,d,self.u,self.b) for key,(h,d) in self.budgets.items()}
        self.ids=sorted(keys,key=lambda key:(values[key][0],key),reverse=True)
        self.rows=[records[key] for key in self.ids]
        self.h=[self.budgets[key][0] for key in self.ids]
        self.d=[self.budgets[key][1] for key in self.ids]
        self.l=[values[key][0] for key in self.ids]
        self.hi=[values[key][1] for key in self.ids]
        for j,key in enumerate(self.ids):
            assert abs(F(records[key]['score'])-F(self.l[j],UNIT))<F(1,10**21)
            if j:
                assert self.l[j-1]>self.hi[j] or self.budgets[key]==self.budgets[self.ids[j-1]]
        self.roles=[set(r['roles']) for r in self.rows]
        self.frequency=[sum(r['roles'].values()) for r in self.rows]
        assert sum(self.frequency)==len(data['order'])
        self.groups=[set() for _ in self.ids]
        by_id={x:i for i,x in enumerate(self.ids)}
        source=[Counter() for _ in self.ids]
        for role,identifier,key,clock in data['order']:
            parts=identifier.split('/')
            group=(role,parts[0]) if role in ('label','clock-end','obs-end','HPU') else (
                    (role,parts[1]) if role in ('ridgeDev','poolDev') else (role,''))
            self.groups[by_id[key]].add(group)
            source[by_id[key]][role]+=1
        assert all(row['roles']==occ for row,occ in zip(self.rows,source))
        if nearby is not None:
            assert nearby['m']==self.tasks-1 and nearby['rows']==self.n
            assert nearby['threshold']==max(2,(self.tasks-1)//10)
            self.nearby=[{i:0} for i in range(self.n)]
            for i,j,distance in nearby['pairs']:
                assert 0<=i<j<self.n and 0<distance<self.tasks
                a,b=by_id[keys[i]],by_id[keys[j]]
                self.nearby[a][b]=self.nearby[b][a]=distance
            assert self.n==1 or all(len(x)>1 for x in self.nearby)
        if words is not None:
            owners=defaultdict(int)
            for i,(key,w) in enumerate(zip(keys,words,strict=True)):
                assert sha256((' '.join(map(str,w))+'\n').encode('ascii')).hexdigest()==key
                assert sorted(w)==list(range(1,self.tasks+1))
                for edge in pairwise(w):
                    owners[edge]|=1<<i
            records=[[format(mask,'x'),v] for mask,v in sorted(Counter(owners.values()).items())]
            assert distances(data,records)==nearby

    def distance(self,i,j):
        # Exact below every cutoff, within every 5% component, and for all nearest ties.
        # Unused distant pairs carry the out-of-range sentinel self.tasks.
        return self.nearby[i].get(j,self.tasks)

    def buckets(self,ids=None,last=False):
        """I chooses first true rank among price ties by default, last in the deletion experiment."""
        ids=range(self.n) if ids is None else ids
        eligible=[]
        active=0
        price=[h*self.b for h in self.h]
        for i in sorted(ids,key=lambda i:(self.h[i],i if last else -i)):
            p=self.h[i]
            eligible.append(i)
            active|=1<<i
            lower=active
            for j in sorted(eligible,key=lambda j:(price[j]-p*self.d[j],-j),reverse=True):
                if i==j:
                    break
                lower^=1<<j
                # A must be strictly behind J in linear order and at or above I in true order.
                for a in bits(lower&((1<<min(i+1,j))-1)):
                    assert self.h[j]<self.h[a]<=p and self.d[j]<self.d[a]
                    if not last:
                        assert (a==i)==(self.h[a]==p)
                    assert price[a]-price[j]<p*(self.d[a]-self.d[j])
                    free=(lower&(-1<<(a+1)))&~(1<<i)
                    yield a,i,j,free

    def low(self):
        h,d,b=self.h,self.d,self.b
        return [sum(1<<j for j in range(a+1,self.n) if d[j]<d[a] and
                    (h[a]-h[j])*b<h[a]*(d[a]-d[j])) for a in range(self.n)]


def menus(edges=False,check_words=False):
    data=frozen('bills')['graphs']
    arcs=frozen('nearby') if edges or check_words else {}
    exact=frozen('words') if check_words else {}
    if arcs:
        assert data.keys()==arcs.keys()
    assert len(data)==130
    for key in sorted(data):
        yield Menu(data[key],arcs.get(key),exact.get(key))
