"""Transfer A's bound sharing to C04 and verify with a deterministic search-work clock."""
import sys,subprocess as sp,ctypes,json,time,hashlib,shutil
from pathlib import Path
if 'child' in sys.argv:
    assert ctypes.windll.kernel32.SetProcessAffinityMask(ctypes.c_void_p(-1),0x3000)
    for f in ['control','joint']:
        sp.run(['g++','-std=gnu++23','-O2',f+'.cpp','-o',f+'.exe'],check=True)
    for j,x in enumerate(sorted(Path('.').glob('*.in'))):
        for rep in range(2):
            for f in (['control','joint'] if (rep+j)%2==0 else ['joint','control']):
                with x.open('rb') as i:
                    t=time.perf_counter()
                    z=sp.run(['./'+f+'.exe'],stdin=i,capture_output=True,timeout=15,check=True)
                    duration=time.perf_counter()-t
                print(json.dumps(dict(case=x.name,rep=rep,f=f,seconds=duration,rng=z.stderr.decode(),sha=hashlib.sha256(z.stdout).hexdigest())),flush=True)
    sys.exit()
from prepare import a,r,d,sha
sys.path.insert(0,str(r.parent/'r15'))
from box import launch,wait
base=r/'main/Safe166.cpp'
assert sha(base)=='2369646f14d0a8f8e7234e9d726a1d43a2fe07093c7583742f3d63441d74778a'
v=(r/'work/A/offset6/hoist-review.cpp')
assert sha(v)=='e8204920f9f67b64aec76e3e99498381c95a0869476f9800bfa1940ef8d8e6a4'
orig=base.read_text(encoding='utf8')
src=v.read_text(encoding='utf8')
block=src[src.index('  inline void bounds(int b)'):src.index('  void enumerate()',src.index('  inline void bounds(int b)'))]
block=block.replace('void hoist()', 'void remote()')
assert 'fixedWing' in block and 'void remote()' in block
block=block.replace('>=8','>=7')
(a/'shared_bounds.inc').write_text(block,encoding='utf8')
joint=orig[:orig.index('inline bool possible')]+block+orig[orig.index('void enumerate()',orig.index('inline bool possible')):]
(r/'main/Shared166.cpp').write_text(joint,encoding='utf8',newline='\n')
def controlled(s):
    for key,repl in [
        ('double seconds() {return chrono::','int work=-1; unsigned long long sig=0; double seconds() {if(work>=0)return work*.00016;return chrono::'),
        ('void solve(double end) {','void solve(double end) {work=0;'),
        ('int k=pick(10);\n\t\t\tradius=', '++work; sig=sig*1000003ULL+seed+cur.c+cur.g+indexNoise; int k=pick(10);\n\t\t\tradius='),
        ('return routing::run();','int z=routing::run();fprintf(stderr,"%d %llu %u",routing::work,routing::sig,routing::seed);return z;')]:
        assert s.count(key)==1,key
        s=s.replace(key,repl)
    return s
def prep(w):
    for f,data in [('control',orig),('joint',joint)]: (w/(f+'.cpp')).write_text(controlled(data),encoding='utf8')
    shutil.copyfile(__file__,w/'wing.py')
    for x in r.parent.glob('bench0-*.in'):shutil.copyfile(x,w/x.name)
i,o,p=launch(sys.argv[1],['wing.py','child'],prep)
with (a/(sys.argv[1]+'.jsonl')).open('x') as f:
    for s in o: print(json.dumps(json.loads(s)),file=f,flush=True)
assert wait(p)==0
