"""Complete the finite projection sizes for the H/P records needing more than one seam."""
from batch import Data,Graph,evaluate,writeout,np
from independent import (HERE,REFERENCE,word_sha,levels,barrier,mask_of,reachable)
from collections import Counter
from hashlib import sha256
from decimal import Decimal as D
from itertools import combinations
import sys,csv
sys.path.insert(0,str(REFERENCE.parent/'receipt-audit'/'circle-review'))
from pairs import additions


def first_obstruction(mask,k):
    # Only the 27 prescribed finite masks in this panel, all k<=14.
    assert k<=14 and mask[0] and mask[-1]
    cube=np.asarray(mask,dtype=np.bool_).reshape((2,)*k)
    for size in range(2,k+1):
        for keep in combinations(range(k),size):
            hidden=tuple(k-1-j for j in range(k) if j not in keep)
            image=cube.any(axis=hidden).reshape(-1)
            active=int.from_bytes(np.packbits(image,bitorder='little').tobytes(),'little')
            if not reachable(size,active,False):
                return size,sum(1<<j for j in keep)
    raise AssertionError('no projection found')


def run():
    known=list(csv.DictReader((HERE/'holdout.tsv').read_text().splitlines(),delimiter='\t'))
    routes={(word_sha(a),word_sha(b),tags['member']):(a,b) for tags,a,b in additions({})}
    assert len(known)==len(routes)==294
    rows=[]
    cache=''
    for rec in known:
        if not D(rec['real_r']): continue
        fields={key:rec[key] for key in ('panel','case','arm','stage','member','k')}
        if int(rec['exact_seams']):
            assert int(rec['dip_seams']) and rec['best_cut']!='na'
            for label in ('dip','tight'):
                fields[label+'_size']=2
                fields[label+'_mask']=int(rec['best_cut'])
            rows.append(fields)
            continue
        name=rec['case']
        if name!=cache:
            data=(REFERENCE.parents[1]/'build'/'given-routes'/'native'/(name+'.in')).read_bytes()
            assert sha256(data).hexdigest()==rec['graph']
            objects=Data(Graph.parse(data))
            cache=name
        a,b=routes[rec['source'],rec['target'],rec['member']]
        table,meta,_=evaluate(objects,a,b)
        assert meta['ledger']==rec['ledger']
        costs=table[:,0]
        k=int(rec['k'])
        ranks=levels(table[:,:3].tolist(),objects.g.B,1)
        valid=costs<=objects.g.B
        lo=min(ranks[0],ranks[-1])
        z=barrier(k,ranks,mask_of(valid),False)
        assert round(50*(lo.exp()-z.exp())/objects.den,24)==D(rec['real_r'])
        assert z<lo
        for label,condition in [('dip',[v>=lo for v in ranks]),('tight',[v>z for v in ranks])]:
            size,mask=first_obstruction(valid & np.array(condition),k)
            fields[label+'_size']=size
            fields[label+'_mask']=mask
        assert fields['dip_size']<=fields['tight_size']
        rows.append(fields)
    summary={}
    for member in ('H','P'):
        records=[r for r in rows if r['member']==member]
        summary[member]={name:dict(sorted(Counter(r[name+'_size'] for r in records).items()))
                         for name in ('dip','tight')}
    print(summary)
    writeout('hp-support',rows,summary)


if __name__=='__main__':
    run()
