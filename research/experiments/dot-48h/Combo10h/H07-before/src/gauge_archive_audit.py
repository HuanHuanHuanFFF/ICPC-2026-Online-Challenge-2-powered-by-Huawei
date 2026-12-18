"""Gate the upper-bound claim on identical genuinely archived parent pairs, not teacher hints."""
from pathlib import Path
import json,subprocess,sys,math,statistics
sys.path.insert(0,'bench_evidence')
from judge import Instance
p=Path('bench_evidence/frozen_rack');results=Path('evidence/gauge-archive');results.mkdir(parents=True,exist_ok=True)
archives=[json.loads(x)for x in (p/'archives.jsonl').read_text().splitlines()]
truth={(x['case'],tuple(x['pair'])):x for x in map(json.loads,(p/'replays.jsonl').read_text().splitlines())if x['decoder']=='front'}
rows=[]
for z in archives:
 case=z['case']['file'];I=Instance(p/'inputs'/case);words=z['orders']
 order=sorted(range(len(words)),key=lambda j:(-words[j][1]['score'],j));old=order[0]
 for other in order[1:]:
    payload=(p/'inputs'/case).read_bytes()+words[old][0].encode()+b'\n'+words[other][0].encode()+b'\n'
    rr=subprocess.run(['bin/gaugeenvelope-replay'],input=payload,capture_output=True,check=True,timeout=8)
    q=I.judge(rr.stdout);assert q['valid']
    f=rr.stderr.decode().splitlines();t=f[0].split()[1:];fields=dict(zip(t[::2],t[1::2]))
    sid=truth[case,(old,other)]
    real=q['score'];ref=sid['score'];cert=f[-1].endswith(' 1')
    if int(fields['exactProj']):assert float(fields['gap'])+1e-8>=math.log(ref/real),(case,sid['pair'],f,real,ref)
    if cert:assert abs(math.log(ref/real))<2e-9,(case,sid['pair'],f,real,ref)
    rows.append(dict(case=case,pair=[old,other],strong=words[old][1]['score'],true_optimum=ref,observed=real,late=z['late']['score'],
                     bounds=int(fields['exactProj']),gap=float(fields['gap']),certificate=cert,trace=rr.stderr.decode().strip()))
bounds=[x['gap']for x in rows if x['bounds']]
s=dict(total=len(rows),valid=len(rows),affine_bound=sum(x['bounds']>0 for x in rows),closed=sum(x['certificate']for x in rows),
       bound_gap_median=statistics.median(bounds)if bounds else None,
       beat_direct=sum(x['observed']>x['strong']+1e-9 for x in rows),beat_late=sum(x['observed']>x['late']+1e-9 for x in rows))
(results/'summary.json').write_text(json.dumps(s,indent=2)+'\n')
(results/'rows.jsonl').write_text('\n'.join(map(json.dumps,rows))+'\n');print(json.dumps(s),flush=True)
