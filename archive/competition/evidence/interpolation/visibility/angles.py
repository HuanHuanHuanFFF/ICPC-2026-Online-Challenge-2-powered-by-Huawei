"""Tabulate all admissible above-floor masks of the fixed old endpoint pairs."""
from pathlib import Path
from decimal import Decimal as D, localcontext
from collections import defaultdict
import gzip
import csv
import json
import sys

HERE=Path(__file__).resolve().parent
sys.path.insert(0,str(HERE.parent/'other-family'))
from conditional import ledger, additions, panels, route_sha, decompose
from records import panels as more_panels, PAIRS


def table(name):
    with (HERE.parent/name).open(encoding='utf8') as f:
        return list(csv.DictReader(f,delimiter='\t'))


def old_pairs():
    hp={(r['case'],r['member'],r['panel'],r['arm'],int(r['stage'])):r
        for r in table('crosscheck/holdout.tsv')}
    extra=defaultdict(list)
    for tags,a,b in additions({}):
        name,member,panel,arm,stage=[tags[k] for k in ('case','member','panel','arm','stage')]
        extra[name].append((a,b,hp[name,member,panel,arm,stage]))
    recorded={(r['case'],r['arm'],int(r['index'])):r for r in table('certificates.tsv')}
    for tag in ('probes','dev'):
        for case in panels(tag,native=True):
            for arm in (['record'] if tag=='probes' else ['4','6']):
                for i,a,b in case.pairs(6 if arm=='6' else 4):
                    yield arm,case.name,str(i),case.graph,a,b,recorded[case.name,arm,i]['gap']
            for a,b,r in extra[case.name]:
                assert (route_sha(a),route_sha(b))==(r['source'],r['target'])
                yield r['member'],case.name,'-'.join(r[t] for t in ('panel','arm','stage')),case.graph,a,b,r['real_r']
    other={(r['name'],r['kind']):r for r in table('other-family/calibration.tsv')}
    for name,g,words in more_panels():
        for arm,(x,y) in PAIRS.items():
            yield arm,name,'-',g,words[x],words[y],other[name,arm]['depth']


def word_high(tag,name,i,g,a,b,gap):
    _,blocks,who=decompose(a,b)
    C,G,R,ids=ledger(g,a,b,blocks,who)
    left,right=g.judge(a).score,g.judge(b).score
    n,den=len(a),g.Q+100000*(len(a)-1)
    lo=min(left,right)
    high=[]
    for m in range(len(ids)):
        if C[m]>g.B: continue
        p=D(100)*(D(int(G[m]))/den)*(-D(int(C[m]))/g.B-D(int(R[m]))/500000).exp()
        if p>=lo: high.append(m)
    assert 0 in high and len(ids)-1 in high
    return dict(group=tag,case=name,index=i,n=n,k=len(blocks),a=route_sha(a),b=route_sha(b),
                gap=gap,high=high,weight=list(map(len,blocks)),who=who)


def main():
    with localcontext() as ctx:
        ctx.prec=60
        rows=[word_high(*z) for z in old_pairs()]
    assert len(rows)==943
    encoded=('\n'.join(json.dumps(row,separators=(',',':')) for row in rows)+'\n').encode()
    (HERE/'angles.jsonl.gz').write_bytes(gzip.compress(encoded,mtime=0))
    print(len(rows),sum(len(r['high']) for r in rows),max(len(r['high']) for r in rows))
    print(sorted([(len(r['high']),r['group'],r['k']) for r in rows])[-10:])


if __name__=='__main__':
    main()
