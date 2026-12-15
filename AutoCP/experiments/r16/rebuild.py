"""Import an interrupted SkyDiscover population from a prior controller of the same lane."""
import json,hashlib,shutil,sys
from pathlib import Path
from prepare import r,d,a,sha
def rebuild(work,lane):
    tag=(r/(lane+'.resume')).read_text(encoding='utf8').strip()
    assert lane[0]==tag[0] and tag.isalnum()
    src=d/('R16'+tag)
    audit=[json.loads(x) for x in src.with_suffix('.audit').read_bytes().splitlines()]
    assert 'exit' in audit[-1],tag
    ck=r/'c2-verified' if tag=='C2' else max((src/'run/sky/checkpoints').glob('checkpoint_*'),key=lambda x:int(x.name.split('_')[-1]))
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
    if tag=='E4':
        strategy=src/'run/sky/search/iteration_1/code.py'
        assert sha(strategy)=='2693663d1afa625d3e58e31566b22d1c9437512f797d9e3811adf2ef3af5c645'
        shutil.copyfile(strategy,work/'strategy.txt')
        note['stalls']=0
    (work/'restore.json').write_text(json.dumps(note))
    print(note)
if __name__=='__main__':
    s=(a/'evochild.py').read_text(encoding='utf8')
    s=s[:s.index('    prepare_ops=CoEvolutionController')]+'''    prepare_ops=CoEvolutionController._generate_variation_operators
    async def interrupted(self,*args,**kwargs):
        await prepare_ops(self,*args,**kwargs)
        if not getattr(self,'resumed_r16',False):
            self.resumed_r16=True
            note=json.loads(Path('restore.json').read_bytes())
            assert len(self.database.programs)==note['count']
            self._last_tracked_best_score=self._get_best_score()
            self._stagnant_count=note['stalls']
            record('meta',event='resume-verified',**note)
            if Path('strategy.txt').is_file():
                code=Path('strategy.txt').read_text(encoding='utf8')
                # Official method validates and installs the exact last active code. No new strategy claim.
                ok=self._switch_to_new_search_algorithm(SimpleNamespace(child_program_dict={'solution':code,'id':'previously-approved-E4'}))
                record('meta',event='reload-previous',ok=ok,after=type(self.database).__module__)
                if not ok:raise ValueError('restore of strategy failed')
            elif self._stagnant_count>=self._switch_interval:
                self._stagnant_count=0
                try:await self._evolve_search(note['last'])
                except Exception as ex:print('Meta failed',str(ex)[:200],file=sys.stderr)
    CoEvolutionController._generate_variation_operators=interrupted
native.main()
'''
    (d/'runtime/continue16.py').write_text(s,encoding='utf8',newline='\n')

