"""Physical certificate for the sole three-metric tradeoff among the fixed rows."""
from measure import HERE,ORIG,ROOT,Graph,account,Threshold,sha256,gzip,json,sys,native_bytes
from endpoints import Entry,dev_rows,prepare
from itertools import combinations


def cost(word,other):
    first=set(zip(word,word[1:]))
    last=set(zip(other,other[1:]))
    return [sum(u!=v for u,v in zip(word,other)),len(first-last)]


def certify():
    case='dev-chain-braid-01'
    seed=9330259598369933578
    row,=[r for r in (json.loads(t) for t in gzip.open(ORIG/'angles.jsonl.gz','rt'))
          if r['group']=='4' and r['case']==case and int(r['index'])==seed]
    src=dict(dev_rows(prepare('dev')))[case]
    a,b=[src[f'{seed}:{arm}'][0] for arm in (1,4)]
    raw=(ROOT/'build'/'given-routes'/'dev'/(case+'.in')).read_bytes()
    g=Graph(native_bytes(raw,a)[0])
    e=Entry('4',case,(case,seed),g.sha,a,b)
    assert (e.a_hash,e.b_hash)==(row['a'],row['b']) and e.k==8
    bills=account(g,e,{})[0][-1]
    check=Threshold(g,e,bills)
    allowed=[j for j,r in enumerate(bills) if g.points(*r)>=check.low]
    assert allowed==row['high'] and len(allowed)==33
    words={j:tuple(v if x>=0 and j>>x&1 else u for u,v,x in zip(a,b,e.ids)) for j in allowed}
    def measure(u,v):
        return [(u^v).bit_count(),*cost(words[u],words[v])]
    target=[231,255]
    crossing=[]
    heavy=[]
    for u,v in combinations(allowed,2):
        d=measure(u,v)
        if (u^v)&1: heavy.append(d)
        if d[0]<=2 and (u in target)!=(v in target):
            crossing.append([u,v,d])
    assert crossing==[[228,231,[2,169,83]],[252,255,[2,169,83]]]
    assert [min(d[j] for d in heavy) for j in (1,2)]==[161,82]
    witnesses=[]
    for path,goal in [([0,24,216,252,255],[2,169,83]),([0,2,3,31,255],[3,161,82])]:
        assert all(u&v==u for u,v in zip(path,path[1:]))
        costs=[measure(u,v) for u,v in zip(path,path[1:])]
        assert list(map(max,zip(*costs)))==goal
        witnesses.append(dict(path=path,steps=costs,peak=goal,
                              values=[str(g.points(*bills[m])) for m in path]))
    return dict(case=case,seed=seed,graph=g.sha,a=row['a'],b=row['b'],floor=str(check.low),
                high=allowed,cut=target,at_most_two=crossing,witnesses=witnesses)


if __name__=='__main__':
    result=certify()
    print(result['at_most_two'])
    print([r['steps'] for r in result['witnesses']])
    body=(json.dumps(result,indent=2)+'\n').encode()
    file=HERE/'tradeoff.json'
    if sys.argv[1:]==['--record'] and not file.exists(): file.write_bytes(body)
    else: assert file.read_bytes()==body
    print(file.name,sha256(body).hexdigest())
