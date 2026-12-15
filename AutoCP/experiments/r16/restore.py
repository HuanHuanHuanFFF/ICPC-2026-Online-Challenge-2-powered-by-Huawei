"""Recover only measured candidates and the last actual successful iteration; never seed an unobserved score."""
from prepare import a,r,d,sha
import json,hashlib,shutil
def recover(work):
    src=d/'R16E3/run'
    cp=src/'sky/checkpoints/checkpoint_35'
    out=work/'resume'
    (out/'programs').mkdir(parents=True)
    dest=work/'seedReceipts'; dest.mkdir()
    official={row['sha256']:row for row in map(json.loads,(src/'official.jsonl').read_bytes().splitlines())}
    assert len(official)==5
    seen=set();last=0
    for f in (cp/'programs').glob('*.json'):
        obj=json.loads(f.read_bytes())
        key=hashlib.sha256(obj['solution'].encode()).hexdigest()
        fact=official[key]
        assert fact['official']==obj['metrics']['combined_score'] and sha(src/fact['job']/'candidate.cpp')==key
        assert obj['id']==f.stem
        seen.add(key)
        last=max(last,obj['iteration_found'])
        shutil.copyfile(f,out/'programs'/f.name)
        shutil.copyfile(src/'receipts'/(key+'.json'),dest/(key+'.json'))
    assert len(seen)==5 and last==3
    m=json.loads((cp/'metadata.json').read_bytes())
    assert (out/'programs'/(m['best_program_id']+'.json')).is_file()
    m['last_iteration']=last
    (out/'metadata.json').write_text(json.dumps(m))
    print('verified 5 programs',last)

