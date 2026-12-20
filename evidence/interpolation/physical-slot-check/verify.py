"""Read the fixed native instance and both endpoint words; check the 12 shared rows."""
from collections import Counter
from decimal import Decimal, localcontext
from hashlib import sha256
from itertools import combinations,permutations
from math import comb
from pathlib import Path
from shutil import which
from tempfile import TemporaryDirectory
import json
import subprocess
import sys

HERE=Path(__file__).resolve().parent
EVIDENCE=HERE.parents[1]
ROOT=EVIDENCE.parent
NATIVE=ROOT/'build'/'given-routes'/'native'/'dev-chain-braid-02.in'
PAIR=EVIDENCE/'window-rigidity'/'other-words'/'worked'
OLD=HERE.parent/'physical'/'observed.json'
sys.path.insert(0,str(EVIDENCE/'structural-discovery'/'scripts'))
from judge import Instance
KIND=('cycle3','cycle4','two_pairs')
DOMAIN=('original','tight_window','common_order','both')


def inputs():
    files=[NATIVE,PAIR/'A.txt',PAIR/'B.txt']
    expected=['faa453451a6e6d43bd3050aaff2bbf3508917de5f09c5f370ac523ebb4d133a6',
              '9ec75dd5c1b162c5349561c7139773375a29cfea67492364262201ffa2925bb0',
              'a563962cf62bde1aced264b38ce3b41f711c13e3d7433cb05b68807ab342c3fb']
    assert [sha256(p.read_bytes()).hexdigest() for p in files]==expected
    graph=Instance(NATIVE)
    words=[tuple(map(int,p.read_bytes().split())) for p in files[1:]]
    assert all(len(w)==463 for w in words)
    return graph,words


def count_patterns():
    allp={}
    for n in (3,4):
        for p in permutations(range(n)):
            if any(i==j for i,j in enumerate(p)):
                continue
            companions=[]
            for i,q in enumerate(p):
                potential=[]
                for j,r in enumerate(p):
                    if (i<j<=q and r>q) or (q<=j<i and r<q):
                        potential.append(j)
                assert len(potential)<=1
                companions.append(potential)
            code=''.join(map(str,p))
            k=0 if n==3 else (2 if all(p[p[i]]==i for i in range(n)) else 1)
            allp[code]=(k,companions)
    assert Counter(k for k,_ in allp.values())=={0:2,1:6,2:3}
    return allp


def direct(g,w,base,peer):
    text=' '.join(map(str,w))+'\n'
    row=g.judge(text)
    assert row['valid']
    loc={x:i for i,x in enumerate(w)}
    end={x:i for i,x in enumerate(peer)}
    tight=all(min(i,end[x])<=loc[x]<=max(i,end[x]) for i,x in enumerate(base))
    common=all(end[x]>end[y] or loc[x]<loc[y] for x,y in combinations(base,2))
    h,c,r=row['quality_milli'],row['cost'],row['risk_milli']
    with localcontext() as ctx:
        ctx.prec=80
        score=Decimal(100)*h/(g.Q+100000*(g.n-1))*(-Decimal(c)/g.B-Decimal(r)/500000).exp()
    assert abs(float(score)-row['score'])<1e-10
    return h,c,r,score,tight,common,sha256(text.encode('ascii')).hexdigest()


def original_code(base,kind,code):
    route=list(base)
    if kind=='two_pairs':
        for i,j in zip(code[::2],code[1::2]):
            route[i],route[j]=base[j],base[i]
    else:
        for i,j in zip(code,code[1:]+code[:1]):
            route[j]=base[i]
    return tuple(route)


def review(g,ends,text):
    published=json.loads(OLD.read_text(encoding='utf-8'))['entries']
    patterns=count_patterns()
    counts={}
    tables={}
    high=[]
    comparisons=None
    raw_count=None
    anchors=[direct(g,w,w,ends[1-i])[3] for i,w in enumerate(ends)]
    for line in text.splitlines():
        tag,*fields=line.split()
        if tag=='M':
            comparisons,raw_count=map(int,fields)
            continue
        if tag=='P':
            e,k,pat,number=fields
            assert patterns[pat][0]==int(k)
            counts['AB'[int(e)]+'-'+pat]=int(number)
            continue
        assert tag in ('S','H')
        e,k,d,*data=map(int,fields)
        if tag=='S':
            structure,legal,gtA,eqA,gtB,eqB,tangent,max_count,*data=data
            assert legal==structure and max_count==1 and eqA==eqB==gtB==0
        h,c,r,*code=data
        n=len(code)//2
        places=code[:n]
        target=code[n:]
        assert len(set(places))==n and places==sorted(places)
        assert patterns[''.join(map(str,target))][0]==k
        base=ends[e]
        w=list(base)
        for i,q in enumerate(target):
            w[places[q]]=base[places[i]]
        cost=direct(g,w,base,ends[e^1])
        assert (h,c,r)==cost[:3]
        val,tw,co,digest=cost[3:]
        active=int(tw)+2*int(co)
        assert (active&d)==d
        row=dict(source='AB'[e],kind=KIND[k],window=tw,common=co,score=str(val),
                 delta_A=str(val-anchors[0]),H=h,C=c,R=r,word_sha=digest,
                 moves=[[base[z],z+1,places[target[i]]+1] for i,z in enumerate(places)])
        if tag=='H':
            assert active==d and anchors[0]<val<anchors[1] and e==1
            row['outside_endpoint_interval']=[[v,lo,hi,w.index(v)+1] for v in base
                for lo,hi in [sorted((base.index(v)+1,ends[e^1].index(v)+1))] if not lo<=w.index(v)+1<=hi]
            po={x:i for i,x in enumerate(w)}
            other={x:i for i,x in enumerate(ends[e^1])}
            row['first_common_failure']=next(([u,v] for u,v in combinations(base,2)
                                            if other[u]<other[v] and po[u]>po[v]),None)
            assert tw==(not row['outside_endpoint_interval']) and co==(row['first_common_failure'] is None)
            high.append(row)
            continue
        if d in (0,3):
            key='AB'[e]+'-'+KIND[k]+('-restricted' if d else '')
            old=published[key]
            assert old['total']==comb(463,n)*(2,6,3)[k]
            assert old['legal']==legal and old['structure']==structure
            assert old['nonnegative_tangent']==tangent
            assert (old['H'],old['C'],old['R'])==(h,c,r)
            assert abs(Decimal(old['highest'])-val)<Decimal('1e-55')
            assert original_code(base,KIND[k],old['code'])==tuple(w)
        key='AB'[e]+'-'+KIND[k]+'-'+DOMAIN[d]
        tables[key]=dict(structural=structure,legal=legal,higher_A=gtA,equal_A=eqA,
                         higher_B=gtB,equal_B=eqB,tangent=tangent,number_of_maxima=max_count,best=row)
    assert len(tables)==24 and len(counts)==22
    for e in 'AB':
        for k,name in enumerate(KIND):
            keep=[p for p,(idx,_) in patterns.items() if idx==k]
            assert sum(counts[e+'-'+p] for p in keep)==tables[e+'-'+name+'-original']['structural']
            for v,domain in enumerate(DOMAIN):
                row=tables[e+'-'+name+'-'+domain]
                assert row['higher_A']==sum(t['source']==e and t['kind']==name and
                    (not v&1 or t['window']) and (not v&2 or t['common']) for t in high)
    assert sum(v['structural'] for k,v in tables.items() if k.endswith('original'))==raw_count
    one=[r for r in high if r['common']]
    assert len(high)==7 and len(one)==1 and one[0]['outside_endpoint_interval']==[[141,294,297,293]]
    # Negative control. A pair can reverse despite neither reaching the other's old slot.
    a=ends[0]
    false_word=a[2:4]+a[:2]+a[4:]
    bad=g.judge(' '.join(map(str,false_word)))
    assert not bad['valid'] and bad['reason']=='precedence'
    return dict(shared_rows=12,score_comparisons=comparisons,structural_replays=raw_count,
                anchors=list(map(str,anchors)),counts=counts,groups=tables,higher_than_A=high,
                missing_pair_test=bad)


def main():
    g,ends=inputs()
    with TemporaryDirectory(dir=HERE) as d:
        exe=Path(d)/'four.exe'
        subprocess.run([which('g++'),'-O3','-std=c++17','-Wall','-Wextra','-Werror',
                        str(HERE/'four.cpp'),'-o',str(exe)],cwd=ROOT,check=True)
        text=subprocess.run([str(exe)],cwd=ROOT,check=True,capture_output=True).stdout.decode('ascii').replace('\r\n','\n')
    data=review(g,ends,text)
    assert (HERE/'raw.txt').read_bytes()==text.encode('ascii')
    assert (HERE/'results.json').read_bytes()==(json.dumps(data,indent=2)+'\n').encode('ascii')
    print(data['shared_rows'],data['structural_replays'],data['score_comparisons'])
    print(data['missing_pair_test'])
    for key,value in data['groups'].items():
        print(key,value['legal'],value['higher_A'],value['best']['score'][:18])
    for row in data['higher_than_A']:
        print(row['kind'],row['moves'],row['window'],row['common'],row['score'][:18])


if __name__=='__main__':
    with localcontext() as scope:
        scope.prec=80
        main()
