"""Isolate budget-crossing closes; never touch the official scorer."""
from pathlib import Path
import sys,subprocess as sp,json,ctypes,shutil
if 'child' in sys.argv:
    assert ctypes.windll.kernel32.SetProcessAffinityMask(ctypes.c_void_p(-1),0x3000)
    sp.run(['g++','-O2','-std=gnu++23','-DSEARCH_MS='+sys.argv[2],'solve.cpp','-o','p.exe'],check=True)
    for i,x in enumerate(sorted(Path('.').glob('*.in'))):
        for j in (0,1) if i%2==0 else (1,0):
            with x.open('rb') as inp,open('out','wb') as out:
                result=sp.run(['./p.exe',str(j)],stdin=inp,stdout=out,stderr=sp.PIPE,timeout=8,check=True)
            p=sp.run(['./score.exe',x,'out'],capture_output=True,text=True)
            print(json.dumps(dict(case=x.name,mode=j,diag=result.stderr.decode().split(),score=p.stdout.strip())),flush=True)
    sys.exit()
from prepare import a,r,d,sha,source
sys.path.insert(0,str(r.parent/'r15'))
from box import launch,wait
def generate():
    s=source('131.2').read_text(encoding='utf8')
    assert s.count('if(close>answer.key) {')==2
    s=s.replace('double record=-1;','double record=-1;\nint limitClose=0;long long triesQ=0,spill=0,take=0;')
    s=s.replace('if(close>answer.key) {','if(close>answer.key && (!limitClose || t.c+m.charge(t)<=B)) {')
    s=s.replace('cap=depth;','++triesQ;cap=depth;').replace('answer.m.play(cur);','answer.m.play(cur);++take;spill+=cur.c>B;')
    i=s.index('int main()')
    return s[:i]+'''int main(int argc,char **argv){
using namespace routing;
limitClose=atoi(argv[1]);int rc=run();
fprintf(stderr,"%lld %lld %lld %.8f %.8f",triesQ,take,spill,1.-double(cheap.c)/B,1.-double(best.c)/B);
return rc;
}
'''
def prep(w):
    (w/'solve.cpp').write_text(generate(),encoding='utf8')
    shutil.copyfile(__file__,w/'cap.py')
    shutil.copyfile(r.parent/'score.exe',w/'score.exe')
    for x in list((r.parent).glob('bench0-*.in'))+list((r/'main').glob('q3*.in')):
        shutil.copyfile(x,w/x.name)
lab=sys.argv[1]
i,o,p=launch(lab,['cap.py','child',sys.argv[2]],prep)
for line in o:
    item=json.loads(line)
    print(item['case'],item['mode'],item['diag'],item['score'][-32:],flush=True)
    with (a/(lab+'.jsonl')).open('a') as f:print(json.dumps(item),file=f)
assert wait(p)==0
