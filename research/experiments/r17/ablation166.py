"""2x2 matched ablation of continuation penalty and cutoff. Other C04 mechanisms retained."""
import ctypes,sys,subprocess as sp,hashlib,json,shutil,time
from pathlib import Path
if 'child' in sys.argv:
    assert ctypes.windll.kernel32.SetProcessAffinityMask(ctypes.c_void_p(-1),0x3000)
    ms=int(sys.argv[2])
    for name in ['plain','cut','learn','both']:
        sp.run(['g++','-std=gnu++23','-O2','-DSEARCH_MS='+str(ms),name+'.cpp','-o',name+'.exe'],check=True)
    for j,x in enumerate(sorted(Path('.').glob('*.in'))):
        for rep in range(int(sys.argv[3])):
            order=['both','plain','cut','learn']
            order=order[j%4:]+order[:j%4]
            if rep%2:order.reverse()
            for name in order:
                if Path('STOP').exists():sys.exit(2)
                out=x.stem+'-'+str(rep)+name+'.out'
                t=time.perf_counter()
                with x.open('rb') as i,open(out,'wb') as o:sp.run(['./'+name+'.exe'],stdin=i,stdout=o,check=True,timeout=7)
                sec=time.perf_counter()-t
                score=sp.check_output(['./score.exe',x,out],text=True)
                assert 'valid: yes' in score
                print(json.dumps(dict(case=x.name,rep=rep,method=name,ms=ms,time=sec,score=float(score.split('points:')[1]),details=score.strip(),order=hashlib.sha256(Path(out).read_bytes()).hexdigest())),flush=True)
    sys.exit()
from prepare import a,r,d,source,sha
sys.path.insert(0,str(r.parent/'r15'))
from box import launch,wait
def prep(w):
    shutil.copyfile(__file__,w/'ablation.py')
    shutil.copyfile(r.parent/'score.exe',w/'score.exe')
    orig=source(166).read_text(encoding='utf8')
    for name in ['both','learn','cut','plain']:
        s=orig
        if name in ('plain','learn'):
            s=s.replace('if(!hot && priority<target-.28f-3.f*heat)break;','')
            assert s!=orig
        if name in ('plain','cut'):
            assert s.count('if(e.id==id)a.key+=')==1
            s=s.replace('if(e.id==id)a.key+=','if(false)a.key+=')
        (w/(name+'.cpp')).write_text(s,encoding='utf8')
    cases=sorted(r.parent.glob('bench0-*.in')) if sys.argv[2]!='4500' else sorted((r/'recheck').glob('*.in'))
    assert len(cases)==12
    for x in cases:shutil.copyfile(x,w/x.name)
i,o,p=launch(sys.argv[1],['ablation.py','child',*sys.argv[2:]],prep)
with (a/(sys.argv[1]+'.jsonl')).open('x') as fh:
    for line in o:
        row=json.loads(line)
        print(json.dumps(row),file=fh,flush=True)
assert wait(p)==0
