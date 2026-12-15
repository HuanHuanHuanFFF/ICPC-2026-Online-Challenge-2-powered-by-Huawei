"""Trace strong routes and the effect of removing the V21 beam, on development inputs only."""
import csv
import concurrent.futures
from pathlib import Path
import subprocess

cp = Path(__file__).resolve().parents[2]
build = cp.parent/'build/cf2291'
p = build/'r14'/'ablation21'
p.mkdir(exist_ok=True)
old = (cp/'solvers'/'CF2291A-Fusion-Slots-Astra-V21.cpp').read_text(encoding='utf8')
new = (cp/'solvers'/'CF2291A-EvoX-Relay55-Astra-V44.3.cpp').read_text(encoding='utf8')

def probe(clock):
    return r'''
void checkpoint(const char* step) {
    fprintf(stderr,"%s %.6f",step,CLOCK());
    for(int i=1;i<=n;i++)fprintf(stderr," %d",int(best.a[i]));
    fprintf(stderr,"\n");
}
'''.replace('CLOCK',clock)

old = old.replace('void optimizeRoute() {',probe('elapsed')+'void optimizeRoute() {\n    checkpoint("init");')
for text,label in [('    chainPath::solve(false, 76, start + 0.080 * span);','forward'),
                   ('    chainPath::solve(true, 76, start + 0.160 * span);','reverse'),
                   ('        defect::warm(until(.3182));','warm'),
                   ('    int width=policy.bridgeWidth;','first'),
                   ('    if(!tight)defect::orbit(until(width?.876:.948),width);','orbit'),
                   ('    optimizeRoute();','finish')]:
    assert old.count(text)==1
    old=old.replace(text,text+'\n    checkpoint("'+label+'");')
old=old.replace('    if(!tight)defect::orbit(until(width?.876:.948),width);',
                '    checkpoint("beforeOrbit"); if(!tight)defect::orbit(until(width?.876:.948),width);')
skip=old.replace('    prepareChains(rev);','    prepareChains(rev);return;')
assert skip!=old
new=new.replace('void solve(double end) {',probe('seconds')+'''
void solve(double end) {
    int stage=0;
    checkpoint("init");''').replace('        hot=f<.225;', '''        if(!stage&&f>=.225){checkpoint("warm");stage=1;}
        if(stage==1&&f>=.64){checkpoint("late");stage=2;}
        hot=f<.225;''').replace('    Route& ans=record<0','    checkpoint("finish");\n    Route& ans=record<0')

programs={'old':old,'nocover':skip,'new':new}
for name,s in programs.items():
    src=p/(name+'.cpp')
    src.write_text(s,encoding='utf8')
    subprocess.run(['g++','-std=gnu++23','-O2',src,'-o',p/(name+'.exe')],check=True)

def test(task):
    f,prog=task
    r=subprocess.run([p/(prog+'.exe')],input=f.read_bytes(),capture_output=True,check=True,timeout=7)
    result=[]
    for line in r.stderr.decode().splitlines():
        tag,t,*a=line.split()
        file=p/(f.stem+'-'+prog+'-'+tag+'.out')
        file.write_text(' '.join(a)+'\n')
        feedback=subprocess.check_output([build/'score.exe',f,file],text=True)
        assert 'valid: yes' in feedback
        result.append([f.stem,prog,tag,t,feedback.split()[-1]])
    return result

tasks=[]
for d,pattern in [('r14new33','*'),('r14forest','*')]:
    for f in sorted((build/'core13'/d).glob(pattern+'.in')):
        if f.stem.split('-')[0] in ('interlace','needles','chainmix','cloud','pine','fir','maple','willow'):
            tasks.extend((f,code) for code in programs)
with (p/'stage.csv').open('w',newline='') as h, concurrent.futures.ThreadPoolExecutor(3) as pool:
    w=csv.writer(h,lineterminator='\n')
    w.writerow(['case','program','stage','time','points'])
    for rows in pool.map(test,tasks):
        w.writerows(rows)
        h.flush()
