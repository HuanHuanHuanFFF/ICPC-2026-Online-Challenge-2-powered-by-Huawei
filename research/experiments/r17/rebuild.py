"""Import an interrupted SkyDiscover population from a prior controller of the same lane."""
import json,hashlib,shutil,sys
from pathlib import Path
from prepare import r,d,a,sha
def rebuild(work,lane):
    tag=(r/(lane+'.resume')).read_text(encoding='utf8').strip()
    assert lane[0]==tag[0] and tag.isalnum()
    src=d/('R17'+tag)
    audit=[json.loads(x) for x in src.with_suffix('.audit').read_bytes().splitlines()]
    assert 'exit' in audit[-1],tag
    ck=src/'run/sky/checkpoints/checkpoint_3'
    out=work/'resume'
    (out/'programs').mkdir(parents=True)
    dest=work/'seedReceipts';dest.mkdir()
    seen=set();last=-1;best=-1;first=-1
    for f in (ck/'programs').glob('*.json'):
        item=json.loads(f.read_bytes())
        data=item['solution'].encode()
        h=hashlib.sha256(data).hexdigest()
        receipt=src/'run/receipts'/(h+'.json')
        if not receipt.exists():receipt=src/'seedReceipts'/(h+'.json')
        if not receipt.exists():
            assert not item['metrics'].get('validity',0);continue
        fb=json.loads(receipt.read_bytes())
        assert fb['sha256']==h and fb['account']=='HuanF' and fb['contest']==2291
        assert fb['official']==item['metrics']['combined_score'] and item['id']==f.stem
        shutil.copyfile(f,out/'programs'/f.name)
        shutil.copyfile(receipt,dest/receipt.name)
        last=max(last,item['iteration_found'])
        if fb['official']>best:
            first=item['iteration_found'];best=fb['official']
        seen.add(h)
    assert last>=0
    m=json.loads((ck/'metadata.json').read_bytes())
    m['last_iteration']=last
    assert (out/'programs'/(m['best_program_id']+'.json')).is_file()
    (out/'metadata.json').write_text(json.dumps(m))
    note=dict(source=tag,count=len(seen),last=last,best=best,stalls=last-first)
    assert tag=='G' and last==3 and len(seen)==8 and best==910.289
    (work/'restore.json').write_text(json.dumps(note))
    print(note,flush=True)
