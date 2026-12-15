"""No controller checkpoint persisted after the interruption. Use native Program records from verified audit."""
from prepare import r,a,d,sha
import re,json
from skydiscover.optimize.search.base_database import Program
src=d/'R16C2'
out=r/'c2-verified'
(out/'programs').mkdir(parents=True)
programs={}
log=(src.with_suffix('.err')).read_text(encoding='utf8',errors='replace')
rows=[json.loads(line) for line in (src/'run/official.jsonl').read_bytes().splitlines()]
entries=re.findall(r'Iteration (\d+): Program ([-a-f0-9]+) \(parent: ([-a-f0-9]+|None)\) completed',log)
assert len(entries)==len(rows)==4
for (i,uid,parent), row in zip(entries,rows):
    job=src/'run'/row['job']/'candidate.cpp'
    assert row['job']==f'eval{int(i):04d}' and sha(job)==row['sha256']
    if parent=='None':parent=None
    else:assert parent in programs
    metrics={k:row[k] for k in ['validity','combined_score','failures','full']}
    assert row['combined_score']==row['official']
    obj=Program(id=uid,solution=job.read_bytes().decode('utf8'),language='cpp',metrics=metrics,iteration_found=int(i),
        parent_id=parent,generation=1+programs[parent].generation if parent else 0,timestamp=job.stat().st_mtime)
    programs[uid]=obj
    (out/'programs'/(uid+'.json')).write_text(json.dumps(obj.to_dict()),encoding='utf8')
best=max(programs,key=lambda key:programs[key].metrics['combined_score'])
(out/'metadata.json').write_text(json.dumps(dict(best_program_id=best,last_iteration=3)))
print('restored C2',len(programs),programs[best].metrics)

