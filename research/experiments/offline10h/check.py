"""Verify single files and local-scorer receipts. Does not access a submission site."""
from bench10 import *
from publish import file,V206,release
import re
ORIGINAL=ROOT/'build/cf2291/files/local_scorer.cpp'
SCORER='b667d71cbbe894311f16f688139922a632a0dd3aace1f9dc83758a8df46cd22e'
def scorer():
    assert sha(ORIGINAL)==SCORER
    return compile_cpp('scorer',ORIGINAL.read_bytes(),('official',SCORER),['-O2','-std=c++17'])
def loc(c):
    if c=='n48':return build.original('n48')
    fs=[p for p in [WORK/'cases'/(c+'.in'),CACHE/'cases'/(c+'.in')] if p.is_file()]
    assert len(fs)==1,c
    return fs[0]
def suite(name):
    if name=='smoke':return dev(0)[:6]+['dev1-blocky480','dev0-blocky480','smoke0-zero1','smoke0-zero54','lock262-262791','hard12-uniform12','n48','lat6-pins','dev1-mix500']
    if name in ('pressure','boundary'):
        lines=read(HERE/'evidence'/'pressure-inputs.csv')
        keys=[x['case'] for x in lines if x['group']==name]
        for x in lines:
            if x['group']==name:assert sha(loc(x['case']))==x['sha'],x
        assert len(keys)==len(set(keys))==(164 if name=='pressure' else 6)
        return keys
    if name.startswith('dev'):return dev(*[int(k) for k in name[3:]])
    raise KeyError(name)
def manifest():
    rows=[]
    for label in ['v206qa','v206new','edge206']:
        for p in sorted((CACHE/'runs'/label).glob('*__V206-raw*.json')):
            r=json.loads(p.read_text());case=r['case']
            if case.startswith('dev'):continue
            assert r['source_sha']==V206 and sha(loc(case))==r['input_sha']
            rows.append(dict(case=case,sha=r['input_sha'],source=label,group='pressure' if label!='edge206' else 'boundary',V206=r['status']))
    assert len(rows)==len({r['case'] for r in rows})==170
    write(HERE/'evidence'/'pressure-inputs.csv',rows)
def build_baselines():
    for k,p,h in [('AL262',AL,PARENT[1]),('V206',release.filename('V206'),V206)]:
        assert sha(p)==h
        compile_cpp(k+'-raw',p.read_bytes(),(k,h))
def check_record(q,exe):
    name=q['version']
    root=WORK/'judged'
    root.mkdir(exist_ok=True)
    path=loc(q['case']);assert sha(path)==q['input_sha']
    if 'order' not in q:return dict(verdict=q['status'],error='',judge_cpu=0,judge_wall=0)
    with tempfile.TemporaryDirectory(dir=root) as td:
        f=Path(td)/'p.txt'
        f.write_text(' '.join(map(str,q['order']))+'\n')
        t,out,err=invoke([exe,path,f],path,timeout=16)
        text=out.decode('ascii');ok='valid: yes' in text
        assert t['exit'] in (0,1) and ok==(q['status']=='ok'),(name,q['case'],q['status'],text[:130],err[:100])
        value=float(text.split('points: ')[1].split()[0])
        if ok:assert int(text.split('cost: ')[1].split()[0])==q['cost']
        assert abs(q['score']-value)<1.e-9
        return dict(verdict='valid' if ok else 'invalid',error=abs(q['score']-value),judge_cpu=t['cpu'],judge_wall=t['wall'])
def certify(label):
    exe=scorer()
    rows=load(label)
    plan=json.loads((prefix_group(label)/'plan.txt').read_text())
    assert len(rows)==len(plan['keys'])
    output=[];cache=WORK/'judged'/label;cache.mkdir(exist_ok=True,parents=True)
    for j in rows:
        name=j['version'];h=j['source_sha'];assert h==plan['source'][name]
        if name.endswith('-raw'):
            p=name[:-4]
            if p=='V213plus':
                import third_panel
                assert build.sha(third_panel.extra(0))==h==exe_info(name)['source_sha']
            else:
                f=AL if p=='AL262' else release.filename(p) if p in release.RELEASES else file(p)
                assert sha(f)==h
        k=run.key((name,j['case'],j['seconds'],j['seed']))
        assert k in plan['keys']
        meta=cache/(k+'.json');identity=sha(prefix_group(label)/(k+'.json'))
        if meta.exists():
            t=json.loads(meta.read_text());assert t['record']==identity and t['scorer']==sha(exe)
        else:
            t=dict(record=identity,scorer=sha(exe),**check_record(j,exe))
            dump(meta,t)
        y={v:j.get(v,'') for v in ['case','version','seed','status','score','cost','B','quality','E','os_lifetime','wall','cpu','peak_ws','input_sha','source_sha','exe_sha']}
        output.append(dict(**y,**t,order=' '.join(map(str,j.get('order',[])))))
    write(HERE/'evidence'/(label+'-judged.csv'),output)
    for v in sorted(set(x['version'] for x in output)):
        p=[r for r in output if r['version']==v]
        print(label,v,len(p),sum(x['verdict']=='valid' for x in p),'ok',max(x['error'] or 0. for x in p),max(x['os_lifetime'] or 0. for x in p),max(x['peak_ws'] for x in p),flush=True)
def main():
    a=argparse.ArgumentParser()
    a.add_argument('--manifest',action='store_true');a.add_argument('--build',action='store_true')
    a.add_argument('--label');a.add_argument('--judge',action='store_true')
    a.add_argument('--versions',default='V207');a.add_argument('--suite');a.add_argument('--slots',type=int,default=1)
    arg=a.parse_args()
    if arg.manifest:manifest()
    if arg.build:build_baselines();scorer()
    if arg.suite:
        g=suite(arg.suite)
        for key in g:assert loc(key).exists(),key
        jobs=panel([v+'-raw' for v in arg.versions.split(',')],g,4.52,[0])
        execute(arg.label,jobs,cap=arg.slots,hard=True)
        report(arg.label,save=True,hard=True)
    if arg.judge:certify(arg.label)
if __name__=='__main__':main()
