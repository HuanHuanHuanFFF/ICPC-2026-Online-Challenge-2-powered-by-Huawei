"""Read-only integrity checks for archived trials and references."""
from common import *
import re,ast,collections
BASE=('port2','port4','flow2','hall4','anchored','fresh4','jump1','bright','entropy2','edge2','edge4','second2','second4')
EXTRA=('free2','confirm4','salvage2','focus4','d208m1','d208m2','d208m3')
def auxiliary():
    rows=[]
    for label in ('clock','judged','fork','profile','scope','ahead','sparse','priced-time','pairbench',
                  'lift','through','stripe','lift-test','lift-tiny','lift-eta','priced64','flankbench','salvage','omitted',
                  'pair-smoke-1','collect-smoke-1','collect-smoke-3'):
        p=HERE/(label+'.csv')
        if not p.exists():continue
        trial=readcsv(p)
        # scope writes each telemetry sample with all three thresholds. priced64 includes its pilot graphs.
        measured=sum(float(q['cpu']) for q in trial)/(3 if label=='scope' else 1)
        audit=sum(float(q.get('audit',0)) for q in trial)
        rows.append((label,measured,audit))
    print('additional child CPU',sum(q[1] for q in rows),'dual audit CPU',sum(q[2] for q in rows))
    print('partial compilation wall',sum(json.loads(p.read_text()).get('compile_wall',0.) for p in WORK.glob('*.json')))
def check_answers(grouped):
    for c,entries in grouped.items():
        z=bench.parse(fn(c));h=sha(fn(c))
        for r,p in entries:
            assert h==r['input_sha']
            if r['status']!='ok':continue
            guess=json.loads(p.read_text())['order']
            est=bench.score(z,[x-1 for x in guess])
            assert est['status']=='ok'
            for key in ('score','quality','cost','E'):assert abs(est[key]-float(r[key]))<1.e-8,(c,key,est[key],r[key])
    print('checked',len(grouped),'independent inputs')
def check_diagnostics():
    load=lambda x:readcsv(HERE/(x+'.csv'))
    a={(r['case'],r['native'],r['toll']):r for r in load('pairbench')}
    b=load('flankbench')
    assert len(a)==96 and len(b)==64
    common='attempt count changed shortcut original exact pruned steps chains result'.split()
    for r in b:
        s=a[r['case'],r['native'],r['toll']]
        assert all(s[k]==r[k] for k in common)
        assert r['original']==r['exact']==r['full']
        assert max(int(r['cut']),int(r['pruned']))<=int(r['full'])
    u={(r['case'],r['stage']):r for r in load('salvage')}
    w=load('omitted')
    assert len(u)==len(w)==128
    for q in w:
        r=u[q['case'],q['stage']]
        assert sum(int(q[k]) for k in ('left','right','middle'))==int(r['full'])-int(r['tried'])
        assert int(q['direct'])<=int(q['bound'])<=int(q['passed'])-int(q['restored'])
        assert abs(float(q['visible'])-max(float(r['regular']),float(r['other'])))<1e-8
    print('S29/S33 matched',len(b),'S34/S37 matched',len(w))
def main():
    for page in HERE.glob('*.md'):
        for link in re.findall(r'\]\(([^)]+)\)',page.read_text(encoding='utf8')):
            if link.startswith(('http:','https:')):continue
            assert (HERE/link.split('#')[0]).is_file(),(page,link)
    for script in HERE.glob('*.py'):ast.parse(script.read_text(encoding='utf8'))
    print('links',len(list(HERE.glob('*.md'))),'scripts',len(list(HERE.glob('*.py'))))
    print('hall',sha(HERE/'hall.hpp'))
    assert sha(HERE/'hall.hpp')=='3eecbaf05c2cf12368e306d0f96df9d93e82933de92e5c02ca4fe8af579966d7'
    grouped=collections.defaultdict(list)
    total=good=0;cost=wall=peak=0.
    for label in BASE+tuple(x for x in EXTRA if (HERE/(x+'.csv')).exists()):
        rows=readcsv(HERE/(label+'.csv'))
        assert len(rows)==len(set((r['case'],r['seed'],r['mode']) for r in rows))
        if label.startswith('d208m'):
            assert len(set(r['source'] for r in rows))==2
            for k in set(r['mode'] for r in rows):assert len(set(r['source'] for r in rows if r['mode']==k))==1
        else:assert len(set(r['source'] for r in rows))==1
        for r in rows:
            p=WORK/label/(r['case']+'_'+r['seed']+'_'+r['mode']+'.json')
            u=json.loads(p.read_text())
            assert u['source']==r['source'] and u['binary']==r['binary'] and u['input_sha']==r['input_sha']
            assert u['status']==r['status'] and abs(u['score']-float(r['score']))<1.e-8
            grouped[r['case']].append((r,p))
            total+=1;good+=int(r['status']=='ok')
            cost+=float(r['cpu']);wall+=float(r['wall']);peak=max(peak,int(r['peak']))
        print(label,len(rows),sum(r['status']=='ok' for r in rows),max(float(r['wall']) for r in rows))
    print('total',total,'valid',good,'CPU',cost,'wall',wall,'peak',peak)
    auxiliary()
    check_diagnostics()
    if '--orders' in sys.argv:check_answers(grouped)
    print('audit script CPU',time.process_time())
if __name__=='__main__':main()
