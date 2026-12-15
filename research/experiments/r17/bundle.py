"""Private evidence bundle with byte-level verification, never including browser state or model transcripts."""
from prepare import r,a,cp,sha,source
from pathlib import Path
from zipfile import ZipFile,ZIP_DEFLATED
import csv,hashlib,sys
out=r/'CF2291A-R17-20261215.zip'
files={}
def include(f,name=None):
    assert f.is_file() and not f.is_symlink(),f
    if '__pycache__' in f.parts or f.suffix in {'.pyc','.exe','.dll','.pdb'}:return
    dest=name or f.as_posix()
    assert dest not in files or files[dest]==f
    assert not dest.startswith('/') and '..' not in dest and ':' not in dest
    files[dest]=f
for f in a.rglob('*'):
    if f.is_file():include(f)
for f in [Path('README.md'),Path('AGENTS.md'),*cp.glob('CF2291A*.md'),cp/'CF2291A_versions.csv',a.parent/'cf_versions.py',a.parent/'test_cf_versions.py']:
    include(f)
for f in (cp/'solvers').glob('CF2291A-*'):
    if f.suffix in {'.cpp','.rs'}:include(f)
for f in ['FINAL.md','CATALOG.md','online.csv','points.csv','coverage.csv','lineage.csv']:
    include(a.parent/'r16'/f)
include(a.parent/'round14/online.csv')
for f in [*r.glob('main/pro-q?.zip'),r/'attempts.txt',r/'collector.log',r/'usage.jsonl',r/'quota.json']:
    include(f,'private/'+f.name)
for g in ('holdout','recheck'):
    for f in (r/g).glob('*.in'):include(f,'private/'+g+'/'+f.name)
for f in (r.parent/'rescue13').glob('*.in'):include(f,'private/rescue13/'+f.name)
for k in 'ABCD':
    w=r/'work'/k
    for f in w.rglob('*'):
        if any(x in ('__pycache__','history','.git') for x in f.relative_to(w).parts):continue
        if not f.is_file() or f.name.endswith('.transport.jsonl') or f.name in ('TASK.md','INBOX.md','AGENTS.md'):continue
        if f.suffix in ('.h','.hpp','.inc','.cpp','.py','.jsonl','.csv','.log','.tsv','.orders','.dat','.txt','.md'):
            include(f,'private/work/'+k+'/'+f.relative_to(w).as_posix())
for z in csv.DictReader((a/'versions.csv').open(encoding='utf8')):
    assert sha(files['research/solvers/'+z['source']])==z['sha256']
if 'build' not in sys.argv:
    print('planned',len(files),'bytes',sum(f.stat().st_size for f in files.values()))
    sys.exit()
assert (a/'FINAL.md').exists() and (r/'STOP').exists()
tmp=out.with_suffix('.tmp')
with ZipFile(tmp,'w',compression=ZIP_DEFLATED,compresslevel=5) as z:
    manifest=[]
    for name,f in sorted(files.items()):
        z.write(f,name)
        manifest.append(sha(f)+'  '+name)
    z.writestr('SHA256SUMS.txt','\n'.join(manifest)+'\n')
with ZipFile(tmp) as z:
    assert len(z.namelist())==len(files)+1
    for x in z.read('SHA256SUMS.txt').decode().splitlines():
        h,name=x.split('  ',1)
        assert hashlib.sha256(z.read(name)).hexdigest()==h==sha(files[name])
tmp.replace(out)
out.with_suffix('.sha256').write_text(sha(out)+'  '+out.name+'\n')
print('verified',len(files),out.stat().st_size,sha(out))

