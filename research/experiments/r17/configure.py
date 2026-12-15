from pathlib import Path
import shutil
a=Path(__file__).resolve().parent
r=a.parent/'r16'
rt=Path(Path('build/cf2291/r15/runtime.txt').read_text().strip())/'runtime'
native=(rt/'evo16native.py').read_text(encoding='utf8').replace('60000','65000').replace('min(iterations, 10)','min(iterations, 1)')
(rt/'native17.py').write_text(native,encoding='utf8')
child=(r/'evochild.py').read_text(encoding='utf8').replace('evo16native','native17')
child=child[:child.index("if Path('second.cpp')")]+"""CoEvolutionController.DEFAULT_IMPROVEMENT_THRESHOLD=0.0005
old_add=Runner._add_initial_program
async def add(self,*a,**kw):
    original=self.initial_program_solution
    for p in sorted(Path('.').glob('seed*.cpp')):
        self.initial_program_solution=p.read_text(encoding='utf8')
        await old_add(self,*a,**kw)
    self.initial_program_solution=original
    await old_add(self,*a,**kw)
Runner._add_initial_program=add
"""+child[child.index('old=CoEvolutionController'):]
child=child[:child.index("if Path('resume/metadata.json')")]+"native.main()\n"
(rt/'evo17.py').write_text(child,encoding='utf8')
(a/'child.py').write_text(child,encoding='utf8')
edits=(r/'edits.py').read_text(encoding='utf8').replace('59800','64800').replace('59000','64000')
(a/'edits.py').write_text(edits,encoding='utf8')
code=(r/'evo.py').read_text(encoding='utf8')
code=code[:code.index('def install')].replace('R16','R17').replace('from gate16 import Gate,END','from gate import Gate').replace('from prepare import a,r,d,e,source,sha',"""a=Path(__file__).resolve().parent
r=Path('build/cf2291/r17')
d=Path((r.parent/'r15/runtime.txt').read_text().strip())
e=a.parent/'evox'
def source(num):return next((a.parents[1]/'solvers').glob(f'CF2291A-*-V{num}.cpp'))
def sha(x):return hashlib.sha256(x.read_bytes()).hexdigest()""")+"""lane=sys.argv[1]
assert lane[0] in 'EG' and lane.isalnum()
label='R17'+lane
effort='xhigh'
problem=(e/'problem.txt').read_text(encoding='utf8')
vs=['131','44.3','131.2'] if lane[0]=='E' else ['125','114','124','122','130']
def prepare(work):
    (work/'problem.txt').write_text(problem+'\\n'+(a/(lane[0]+'.md')).read_text(encoding='utf8'),encoding='utf8')
    dest=work/'seedReceipts';dest.mkdir()
    for j,num in enumerate(vs):
        x=source(num)
        canonical=x.read_bytes().replace(b'\\r\\n',b'\\n')
        path=work/(f'seed{j}.cpp' if j else 'first.cpp')
        path.write_bytes(canonical)
        sig=sha(path)
        if num=='44.3':
            sid,pts=402052595,910.301
            assert sha(x)=='94652e2183710c6650b06a783d46b5c0b76f142799c4974d4f1c2d0e23d4d679'
        else:
            with (a.parent/'r16/online.csv').open() as fh:
                [z]=[z for z in csv.DictReader(fh) if z['sha256']==sha(x) and z['passed']=='25']
            sid,pts=int(z['submission']),float(z['official'])
        row=dict(sha256=sig,submitted_sha256=sha(x),contest=2291,problem='A',account='HuanF',submission=sid,verdict='PARTIAL',official=pts)
        (dest/(sig+'.json')).write_text(json.dumps(row))
timeout=6200
child='evo17.py'
"""+code[code.index('cmd=[str(rt/child)'):]
code=code.replace("'2' if lane[0] in 'EC' else '3'","'3'").replace("'--iterations','30'","'--iterations','80'")
code=code[:code.index(' and w.resets_at in')]+""":
                metered=json.loads((r/'quota.json').read_bytes())
                if not metered['run'] or w.used_percent>=54 or abs(w.resets_at-metered['window'])>120:raise RuntimeError('weekly reserve')
"""+code[code.index('                break\n            if count==3'):]
code=code[:code.index("        if lane=='E5'")]+code[code.index('        for attempt in range(2)'):]
code=code.replace("if latch.is_set():raise RuntimeError('client failed')","if latch.is_set():raise RuntimeError('client failed')").replace('try:i.close()',"""try:
                if (d/label/'run/receipts').exists():(d/label/'run/receipts/STOP').touch()
                i.close()""")
(a/'evo.py').write_text(code,encoding='utf8')

