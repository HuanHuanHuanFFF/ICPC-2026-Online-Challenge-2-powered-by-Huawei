"""Recompute all frozen rows with independent identities. Outputs are compared unless --record."""
import sys
import io
import gzip
from collections import Counter,defaultdict
from itertools import combinations
from pathlib import Path
from hashlib import sha256
from decimal import Decimal as D
import csv
import json

sys.dont_write_bytecode=True
from independent import (HERE,REFERENCE,MODES,REFERENCE_FIELDS,direct,split,ledger,
                         levels,mask_of,reachable,barrier,word_sha)

ATLAS = REFERENCE.parent/'given-routes'
sys.path.insert(0,str(ATLAS))
from given_routes import panels

EXTRA = MODES[1:]
ALL = REFERENCE_FIELDS + EXTRA


def rows(name):
    result={}
    for row in csv.DictReader((REFERENCE/name).read_text('utf8').splitlines(),delimiter='\t'):
        key = (row['case'],row['arm'],int(row['index']))
        assert key not in result
        result[key]=row
    return result


def compare(expected,metrics):
    assert set(expected)==set(metrics), (set(expected)^set(metrics))
    for field, recorded in expected.items():
        got = metrics[field]
        if str(got)==recorded: continue
        if field=='lower':
            assert abs(D(recorded)-got)<D('1e-44'), (expected,field,got)
        else:
            assert D(recorded)==D(got), (expected,field,got)


def smallest(a,b):
    return b if a is None or b<a else a


def test_one(case, arm, i, a, b):
    g=case.graph
    ids,raw,prefix=split(a,b)
    k=max(ids)+1
    assert k<=11 and prefix<=k
    t,arcs,count,active=ledger(g,a,b,ids,k)
    full=len(t)-1
    name={'case':case.name,'arm':str(arm),'index':i}
    out=dict(**name,graph=case.sha256,A=word_sha(a),B=word_sha(b),n=g.n,
             moved=sum(v>=0 for v in ids),raw=raw,prefix=prefix,k=k,
             max_block=max((ids.count(x) for x in range(k)),default=0),
             seams=len(arcs), nonzero=active, excess=max(max(r[0]-g.B for r in t),0),
             legal_corners=sum(row[0]<=g.B for row in t), corners_checked=len(t))
    costs=[t[1<<j][0]-t[0][0] for j in range(k)]
    delta=t[-1][0]-t[0][0]
    assert sum(costs)==delta
    groups=list(range(k))
    pivot=max(range(k+1),key=lambda j:k*sum(costs[:j])-j*delta)
    primary=levels(t,g.B,1)
    floor=min(primary[0],primary[-1])
    denom=sum(g.quality)+100000*(g.n-1)
    def points(h):
        return D(50)*h.exp()/denom
    low=points(floor)
    permitted=mask_of(r[0]<=g.B for r in t)
    unbounded=(1<<len(t))-1
    for lab,order in [('natural',groups),('cost',sorted(groups,key=costs.__getitem__)),
                      ('rotated',groups[pivot:]+groups[:pivot])]:
        seq=[sum(1<<j for j in order[:w]) for w in range(k+1)]
        bad=sum(t[x][0]>g.B for x in seq)
        if lab=='natural': out['natural_budget_failures']=bad
        else: assert not bad
        out[lab+'_cut']=max(sum((x>>u^x>>v)&1 for u,v in arcs) for x in seq)
        out[lab+'_loss']='na' if bad else round(low-points(min(primary[x] for x in seq)),12)
    val=dict(**name,k=k,lower=low)
    for label,mono in [('direction_path',True),('direction_backtrack',False)]:
        val[label]=int(reachable(k,permitted,mono,primary))
    h0,h1=t[0][1],t[full][1]
    for mode,j in [('real',1),('add',3)]:
        count['outside_'+mode]=sum(not min(h0,h1)<=row[j]<=max(h0,h1) for row in t)
        count['tangent_'+mode]=count['outside_'+mode] if h0==h1 else 0
        count['outside_legal_'+mode]=sum(row[0]<=g.B and not min(h0,h1)<=row[j]<=max(h0,h1)
                                             for row in t)
    count['illegal']=len(t)-permitted.bit_count()
    count['corners']=len(t)
    count['same_H']=int(h0==h1)
    count['clipped']=int(count['clip_gain']+count['clip_risk']>0)
    count['off_grid']=int(count['half_gain']+count['half_risk']>0)
    count['altered']=int(count['changed_gain']+count['changed_risk']>0)
    count['off_grid_corner']=sum(bool(row[3]%2 or row[4]%2) for row in t)
    count['equal_endpoints']=int(a==b)
    count['different_equal_score']=int(a!=b and primary[0]==primary[-1])
    count['two_plus']=int(k>=2)
    finite={}
    margins={}
    losses={}
    best={}
    tables={'real':primary,'add':levels(t,g.B,3),
            'chord':levels(t,g.B,1,True),'add_chord':levels(t,g.B,3,True)}
    for mode in ALL:
        key=mode.removeprefix('free_') if mode!='free' else 'real'
        if key in tables:
            ranks=tables[key]
        else:
            ranks=levels(t,g.B,3+2*MODES.index(key))
        assert ranks[0]==primary[0] and ranks[-1]==primary[-1]
        allowed=unbounded if mode.startswith('free') else permitted
        if mode in ('real','add','chord','add_chord'):
            ordered=sorted(set(ranks))
            margins[mode+'_log_step']=min((y-x for x,y in zip(ordered,ordered[1:])),default=None)
            margins[mode+'_log_floor']=min((abs(x-floor) for x in ranks if x!=floor),default=None)
        for suffix,mono in [('m',True),('r',False)]:
            peak=barrier(k,ranks,allowed,mono)
            p=points(peak)
            gap=low-p
            assert gap>=0
            field=f'{mode}_{suffix}'
            if gap:
                margins['positive_gap']=smallest(margins.get('positive_gap'),gap)
                assert gap>D('1e-46')
            if mode in REFERENCE_FIELDS:
                val[field]=round(gap,24)
                if mode=='real':
                    val['display_'+suffix]=round(low,10)-round(p,10)
                dist=abs((gap*10**24 % 1)-D('0.5'))/10**24
                margins['round_24']=smallest(margins.get('round_24'),dist)
            losses[field]=gap
            best[field]=peak
            if suffix=='r': assert losses[field]<=losses[mode+'_m']
    assert losses['free_add_chord_m']==0 and losses['free_add_m']==0
    count['strict_mixed_interaction']=int(active>0)
    count['threshold_tie_real']=sum(rank==floor for rank in primary[1:-1])
    count['real_below_tick']=int(0<losses['real_m']<D('1e-10'))
    count['display_different']=int(bool(val['display_m'])!=bool(losses['real_m']))
    count['natural_positive']=int(out['natural_loss']!='na' and out['natural_loss']>0)
    count['natural_invalid']=int(out['natural_loss']=='na')
    count['natural_fixed']=int(count['natural_positive'] and not losses['real_m'])
    count['natural_invalid_valley']=int(count['natural_invalid'] and losses['real_m']>0)
    count['full_improvement']=int(out['natural_loss']!='na' and out['natural_loss']>val['real_m'])
    count['real_over_cent']=int(losses['real_r']>D('0.01'))
    count['direction_m']=val['direction_path']
    count['direction_r']=val['direction_backtrack']
    count['primary_return']=int(losses['real_r']<losses['real_m'])
    count['active_without_loss']=int(active>0 and not losses['real_m'])
    count['loss_without_active']=int(active==0 and losses['real_m']>0)
    count['real_drop_without_budget']=int(losses['real_m']>losses['free_m'])
    count['add_without_budget']=int(losses['add_m']>losses['free_add_m'])
    count['chord_depth_changed']=int(losses['real_m']!=losses['chord_m'])
    count['chord_increased']=int(losses['chord_m']>losses['real_m'])
    count['chord_decreased']=int(losses['chord_m']<losses['real_m'])
    count['no_cut_difference']=int(losses['add_m']!=losses['unclipped_m'])
    count['clip_flag_changed']=int(bool(losses['add_m'])!=bool(losses['unclipped_m']))
    count['any_baseline_changed']=int(any(bool(losses['add_m'])!=bool(losses[x+'_m']) for x in EXTRA))
    count['naive_alias']=int(not active and count['altered'])
    return out,val,t,ids,losses,count,margins


def detailed_summary(cases):
    cnt=sum((x[5] for x in cases),Counter())
    # Preserve zeros when adding Counters.
    for key in cases[0][5]: cnt.setdefault(key,0)
    extrema={}
    for _,_,_,_,losses,_,margin in cases:
        for key,v in margin.items():
            if v is not None: extrema[key]=smallest(extrema.get(key),v)
    stats={}
    for mode in ALL:
        comparison=[(bool(l['real_m']),bool(l[mode+'_m'])) for _,_,_,_,l,_,_ in cases]
        stats[mode]={
            'monotone':sum(y for x,y in comparison),
            'returns':sum(bool(l[mode+'_r']) for _,_,_,_,l,_,_ in cases),
            'removed':sum(x and not y for x,y in comparison),
            'created':sum(y and not x for x,y in comparison),
            'return_better':sum(l[mode+'_r']<l[mode+'_m'] for _,_,_,_,l,_,_ in cases),
            'largest':str(round(max(l[mode+'_m'] for _,_,_,_,l,_,_ in cases),24)),
        }
    def dedup(d):
        return d['graph'],*sorted((d['A'],d['B']))
    unique={dedup(x[0]) : x[4]['real_m'] for x in cases}
    return dict(total=len(cases),unique_unordered=len(unique),
                unique_with_loss=sum(x>0 for x in unique.values()),
                cases=len(set(x[0]['graph'] for x in cases)),counts=dict(sorted(cnt.items())),
                min_margin={k:str(v) for k,v in extrema.items()},modes=stats)


def reference_summary(cases):
    o=[x[0] for x in cases]
    v=[x[1] for x in cases]
    pos=lambda col:sum(r[col]>0 for r in v)
    slots=dict(total=len(o), k={str(k):m for k,m in Counter(r['k'] for r in o).items()},
               plus=sum(r['prefix']<r['k'] for r in o),
               invisible=sum(r['prefix']==1<r['k'] for r in o),
               budget_sensitive=sum(r['excess']>0 for r in o),
               any_mixed_seam=sum(r['nonzero']>0 for r in o),
               budget_fail=sum(r['natural_budget_failures']>0 for r in o),
               checks=sum(r['corners_checked'] for r in o))
    for mode in ('natural_loss','cost_loss','rotated_loss'):
        valid=[r[mode] for r in o if r[mode]!='na']
        slots[mode]=[sum(x>0 for x in valid),float(max(valid))]
    valleys={m:[pos(m+'_m'),pos(m+'_r')] for m in (*REFERENCE_FIELDS,'display')}
    valleys.update(all_steps_in_direction=[pos('direction_path'),pos('direction_backtrack')],
                   max_loss=[str(max(r['real_'+suffix] for r in v)) for suffix in 'mr'],
                   allow_returns_helps=sum(r['real_m']>r['real_r'] for r in v),
                   removed_losses={m:sum(0==r[m+'_m']<r['real_m'] for r in v)
                                   for m in REFERENCE_FIELDS[1:]},
                   more_than_one_cent=sum(r['real_r']>D('.01') for r in v))
    return slots,valleys


def run():
    observed, valley = rows('observed.tsv'),rows('valleys.tsv')
    # Preserve and explicitly diagnose the original k=0 non-Boolean columns.
    # Accommodate the corrected TSV only if both fields are exactly "1".
    original=list(csv.DictReader((HERE/'k0_original.tsv').read_text('utf8').splitlines(),delimiter='\t'))
    assert len(original)==32
    historical=0
    for item in original:
        current=valley[item['case'],item['arm'],int(item['index'])]
        assert item['k']==current['k']=='0'
        assert item['direction_path']==item['direction_backtrack']==item['lower']==current['lower']
        if current['direction_path']==current['direction_backtrack']=='1': continue
        assert all(current[key]==value for key,value in item.items())
        current['direction_path']=current['direction_backtrack']='1'
        historical+=1
    print('original non-Boolean k=0 rows still present:',historical)
    summaries=[json.loads((REFERENCE/x).read_text()) for x in ('observed.json','valleys.json')]
    categories=defaultdict(list)
    digest=io.BytesIO()
    reports=[]
    allcases=[]
    with gzip.GzipFile(fileobj=digest,mode='wb',filename='',mtime=0) as raw:
        cols=['pair','mask','C','2H','2R']
        for j in MODES: cols+=['2H_'+j,'2R_'+j]
        raw.write(('\t'.join(cols)+'\n').encode())
        for dataset in ['probes','dev']:
            for c in panels(dataset,native=True):
                assert sha256(c.path.read_bytes()).hexdigest()==c.sha256
                assert sum(c.graph.quality)==c.graph.Q
                for a0 in ([4] if dataset=='probes' else [4,6]):
                    arm='record' if dataset=='probes' else str(a0)
                    for i,a,b in c.pairs(a0):
                        name=(c.name,arm,i)
                        category=f'{dataset}-{a0}'
                        result=test_one(c,arm,i,a,b)
                        o,v,table,ids,losses,count,margins=result
                        compare(observed.pop(name),o)
                        compare(valley.pop(name),v)
                        seq=len(allcases)+1
                        body=''.join('\t'.join(map(str,(seq,j,*record)))+'\n' for j,record in enumerate(table)).encode()
                        raw.write(body)
                        report=dict(pair=seq,case=c.name,arm=arm,index=i,graph=c.sha256,
                                    A=o['A'],B=o['B'],k=o['k'],slots=' '.join(str(i) for i in ids),
                                    corners_sha256=sha256(body).hexdigest())
                        report.update(count)
                        report.update({key:str(round(x,24)) for key,x in losses.items()})
                        reports.append(report)
                        result=(o,v,None,None,losses,count,margins)
                        categories[category].append(result)
                        allcases.append(result)
                print('read',c.name,'pairs',len(allcases),flush=True)
    assert not observed and not valley and len(allcases)==433
    stats={}
    for label,subset in categories.items():
        for f,g in zip(reference_summary(subset),summaries):
            assert f==g[label],(f,g[label])
        stats[label]=detailed_summary(subset)
    stats['all']=detailed_summary(allcases)
    assert stats['all']['counts']['corners']==18204
    buffer=io.StringIO()
    header = dict.fromkeys(key for report in reports for key in report)
    writer=csv.DictWriter(buffer,fieldnames=list(header),delimiter='\t',lineterminator='\n',restval=0)
    writer.writeheader()
    writer.writerows(reports)
    return {'crosscheck.json':(json.dumps(stats,indent=2)+'\n').encode(),
            'pairs.tsv':buffer.getvalue().encode(),
            'corners.tsv.gz':digest.getvalue()}


if __name__=='__main__':
    assert sys.argv[1:] in ([],['--record'])
    for filename,data in run().items():
        if sys.argv[1:]: (HERE/filename).write_bytes(data)
        elif filename.endswith('.gz'):
            assert gzip.decompress((HERE/filename).read_bytes())==gzip.decompress(data)
        else: assert (HERE/filename).read_bytes()==data
        print(filename,sha256(data).hexdigest())
