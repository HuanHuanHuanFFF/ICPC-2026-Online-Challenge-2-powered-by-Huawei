"""Fixed words on the 209 given pairs. The construction never reads scores."""
from collections import Counter
from hashlib import sha256
from pathlib import Path
import csv
import json
import sys

HERE = Path(__file__).resolve().parent
EVIDENCE = HERE.parents[1]
PANEL = EVIDENCE/'interpolation'
ROUTES = EVIDENCE/'given-routes'
sys.path.insert(0,str(ROUTES))
sys.path.insert(0,str(HERE.parent/'extended'))
from route_sources import dev_rows,probe_rows,h10_sources
from history import blocks


def read(path):
    return list(csv.DictReader(path.read_text(encoding='utf8').splitlines(),delimiter='\t'))


def sha(word):
    return sha256((' '.join(map(str,word))+'\n').encode('ascii')).hexdigest()


def sources():
    src = {}
    dev = dev_rows({r['case']:{'sha256':r['graph_sha']} for r in read(ROUTES/'dev-graphs.tsv')})
    for stream in (probe_rows(h10_sources()[1]),dev):
        for case,rows in stream:
            for word,_ in rows.values():
                src[case,sha(word)] = word
    data = {}
    for i,(obs,cert) in enumerate(zip(read(PANEL/'observed.tsv'),read(PANEL/'certificates.tsv'))):
        if int(cert['dip_seams'])==0:
            continue
        assert all(obs[t]==cert[t] for t in ['case','index','arm','k'])
        name = obs['case']
        a,b = (src[name,obs[z]] for z in ('A','B'))
        _,gs,who,_ = blocks(a,b)
        assert len(gs)==int(obs['k'])
        watch = [j for j in range(len(gs)) if int(cert['dip_mask'])>>j&1]
        assert len(watch)==2
        joins = [j for j in range(len(who)-1) if sorted(who[j:j+2])==watch]
        assert joins
        data.setdefault(name,[]).append((i,obs,a,b,gs,who,tuple(watch),joins))
    assert sum(map(len,data.values()))==209
    return data


def terminal_maps(a,b,group,origin):
    start,end = (a,b) if origin==0 else (b,a)
    target = {end[pos]:j for j,pos in enumerate(group)}
    return [target[start[pos]] for pos in group]


def script(t,mirror):
    n = len(t)
    dest = [n-1-x for x in reversed(t)] if mirror else t[:]
    moves = []
    i=n-1
    while i>=0:
        if dest[i]<=i:
            i-=1
            continue
        j=i+1
        while dest[j]>i:
            assert dest[j]==j
            j+=1
        assert dest[i]>=j
        dest[i],dest[j] = dest[j],dest[i]
        moves.append((n-1-j,n-1-i) if mirror else (i,j))
        i=j
    assert dest==list(range(n))
    return moves


def single(t):
    for i,finish in enumerate(t):
        low=len(t)
        for j in range(i+1,finish+1):
            if t[j]>finish:
                break
            if t[j]<=i and t[j]<low:
                yield i,j
            low=min(low,t[j])


def size_report():
    counts = Counter()
    largest = Counter()
    for cases in sources().values():
        for i,obs,a,b,groups,who,watch,joins in cases:
            counts['pairs'] += 1
            mult = 1<<(len(groups)-1)
            for c,group in enumerate(groups):
                if len(group)==2:
                    continue
                for o in (0,1):
                    t = terminal_maps(a,b,group,o)
                    total = [len(script(t,w))-1 for w in (0,1)]
                    one = len(list(single(t)))
                    counts['scripts_before_dedup'] += sum(total)
                    counts['singles_before_dedup'] += one
                    counts['expanded'] += (sum(total)+one)*mult
                    counts['visible' if c in watch else 'hidden'] += (sum(total)+one)*mult
                    largest['local_word'] = max(largest['local_word'],*total)
                    largest['single'] = max(largest['single'],one)
    return dict(counts=counts,largest=largest)


if __name__=='__main__':
    data=size_report()
    print(data)
    assert Path(__file__).with_suffix('.json').read_text(encoding='utf-8')==json.dumps(data,indent=2)+'\n'
