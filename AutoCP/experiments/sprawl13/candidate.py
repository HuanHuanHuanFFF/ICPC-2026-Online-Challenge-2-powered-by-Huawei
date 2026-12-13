"""Generate a standalone C++23 candidate from the unpacked V16."""
from pathlib import Path
import sys, subprocess as sp, time, csv, statistics, re
sys.dont_write_bytecode=True
import lab
src,work=lab.src,lab.work
indices=[0,1,2,5,6,7,8,9,10]
opened=[0,2,5,6,7,9]
def candidate(ver):
    code=lab.v16.read_text(encoding='utf-8')
    if ver==0: return code
    if ver==75:
        code=candidate(71)
        code=lab.change(code,'if(broad && unrestricted &&','if(broad && chainPath::chains.size()>.75*n && unrestricted &&')
        code=lab.change(code,'int moved=0,steps=0,done=0;','int moved=0,done=0;')
        code=lab.change(code,'done=steps=moved=0;','done=moved=0;')
        return lab.change(code,'                steps+=r;\n','')
    assert ver in (71,72,73,74)
    if ver in (71,72,73):
        pilot=(src/'beam.hpp').read_text(encoding='utf-8')
        pilot=pilot.replace('void warm(double until,int mode)','void warm(double until)')
        if ver!=72:
            pilot=pilot.replace('            rayMode=mode%2==0?53:0;\n','')
            pilot=pilot.replace('                if(mode%10>=3)observed=(steps+.3)/(3*done);\n','')
        else:
            pilot=pilot.replace('rayMode=mode%2==0?53:0;','rayMode=53;')
            pilot=pilot.replace('if(mode%10>=3)observed=','observed=')
            code=lab.insert(code,'constexpr int maxNodes=36;','rays.hpp')
            code=lab.change(code,'        if(style==1){','        if(rayMode)rays::pass(node.h,take,at);\n        else if(style==1){')
        code=lab.change(code,'void optimizeRoute() {',pilot+'\nvoid optimizeRoute() {')
    phase={71:'defect::warm(until(.3182));',72:'defect::warm(until(.23));defect::rayMode=0;',73:'defect::warm(until(.22));',74:''}[ver]
    code=lab.change(code,'    if(!tight && !pins) twin::run(end);',f'''    if(broad && unrestricted && !tight && !pins && n>=96 && n*costScale<=11.5*edgeScale){{
        {phase}
        defect::orbit(timeLimit,0);
        return;
    }}
    if(!tight && !pins) twin::run(end);''')
    return code
def graft(code):
    """Insert only the new branch, accepting upstream changes outside the hooks."""
    plain=candidate(75)
    pilot=plain[plain.index('// Early annealing'):plain.index('void optimizeRoute() {')]
    gate=plain[plain.index('    if(broad && chainPath::chains.size()>.75*n'):plain.index('    if(!tight && !pins) twin::run(end);')]
    code=lab.change(code,'void optimizeRoute() {',pilot+'void optimizeRoute() {')
    hook='    if(!tight && !pins) twin::run(end);'
    return lab.change(code,hook,gate+hook)
def compile_one(ver):
    if not ver:return lab.build(lab.v16,'base')
    path=src/f'sprawl{ver}.cpp'
    path.write_text(candidate(ver),encoding='utf-8')
    return lab.build(path,f'sprawl{ver}')
def compare(tag,versions,rounds,ixs,executables=None):
    if executables is None:executables={v:compile_one(v) for v in versions}
    with (work/f'{tag}.tsv').open('w') as out:
        print('key\trep\tv\twall\tpoints',file=out)
        for rep in range(rounds):
            for i,ii in enumerate(ixs):
                key=lab.wide[ii]
                inp=lab.cases[key]
                for v in versions[::1-2*((i+rep)%2)]:
                    path=work/f'{tag}-{rep}-{ii}-{v}.out'
                    with inp.open('rb') as ins,path.open('wb') as ans:
                        start=time.perf_counter()
                        sp.run([executables[v]],stdin=ins,stdout=ans,check=True,timeout=8)
                        wall=time.perf_counter()-start
                    report=lab.scorer(inp,path)
                    assert 'valid: yes' in report,report
                    points=float(re.search(r'points: ([0-9.]+)',report)[1])
                    print(key,rep,v,round(wall,5),points,sep='\t',file=out,flush=True)
    summary(tag)
def summary(tag):
    data=list(csv.DictReader((work/f'{tag}.tsv').open(),delimiter='\t'))
    keys=list(dict.fromkeys(d['key'] for d in data))
    modes=sorted(set(int(d['v']) for d in data))
    rounds=sorted(set(int(d['rep']) for d in data))
    scores={(d['key'],int(d['v']),int(d['rep'])):float(d['points']) for d in data}
    print('Max wall',max(float(d['wall']) for d in data))
    for v in modes[1:]:
        deltas=[]
        per=[0]*len(rounds)
        for k in keys:
            pair=[scores[k,v,r]-scores[k,modes[0],r] for r in rounds]
            for r,d in enumerate(pair):per[r]+=d
            deltas.append(statistics.mean(pair))
            print(k,v,*[round(d,5) for d in pair],'mean',round(deltas[-1],5))
        print('Total',sum(deltas),'positive',sum(d>0 for d in deltas),'without best',sum(deltas)-max(deltas),'rounds',per)
if __name__=='__main__':
    cmd=sys.argv[1]
    if cmd=='build':
        compile_one(int(sys.argv[2]))
    elif cmd=='graft':
        v=lab.v16.read_text(encoding='utf-8')
        assert graft(v)==candidate(75)
        print('graft matches')
    elif cmd=='scale':
        import os
        exes={}
        for ver in (0,75):
            code=candidate(ver)
            anchor='timeLimit = min(4.20, 0.40 + 0.034 * n);'
            code=lab.change(code,anchor,anchor+' timeLimit*=atof(getenv("SP_SCALE"));')
            path=src/f'scaled{ver}.cpp'
            path.write_text(code,encoding='utf-8')
            exes[ver]=lab.build(path,f'scaled{ver}')
        for factor in sys.argv[2:]:
            os.environ['SP_SCALE']=str(int(factor)/100)
            compare('speed'+factor,[0,75],2,opened,exes)
    elif cmd=='compare':
        compare(sys.argv[2],[0,int(sys.argv[3])],int(sys.argv[4]),opened if int(sys.argv[3])==75 else indices)
    elif cmd=='summary':summary(sys.argv[2])
