from pathlib import Path
import json,gzip,hashlib
H=Path(__file__).resolve().parent;z=json.loads((H.parent/'stopped-lead-1743.json').read_bytes());raw={j['tag']:j['original_bytes'].encode()for j in(map(json.loads,gzip.open(H/'owned-research-guards.jsonl.gz','rt')))};assert len(raw)==z['recorded']
for r in z['processes']:
 b=raw[r['tag']];assert hashlib.sha256(b).hexdigest()==r['guard_sha256'];q=json.loads(b);assert q['status']=='natural exit' and q['utc_end']<'2026-12-19T18:00:00' and q['utc_end']<=q['deadline'] and q['pid_namespace']==r['pid_namespace']and q['pgid']==r['pgid'] and q['starting_ticks']==r['starting_ticks']
print(len(raw),'process groups naturally returned before their designated deadlines; nonzero returns are not successes:',len(z['nonzero']))
