import sys, subprocess as sp, os, time
from pathlib import Path
src=Path('research/experiments/sprawl13')
base=Path('build/cf2291')
work=base/'sprawl13'
work.mkdir(exist_ok=True)
v16=src.parent.parent/'solvers'/'CF2291A-Relay-Search-Astra-V16.cpp'
sets=[base/f'bench{i}-{k}.in' for i in range(3) for k in ('wide','cost')]
sets+=sorted((base/'core13'/'ridgeDev').glob('*.in'))+sorted((base/'core13'/'dev').glob('*.in'))
cases={p.stem:p for p in sets}
wide=['bench0-wide','bench0-cost','runway-35001','scattercost-35001','drift-35001','nodag-313','wide-313','bench1-wide','bench1-cost','bench2-wide','bench2-cost']
def build(path,tag,*args):
    exe=work/f'{tag}.exe'
    sp.run(['g++','-std=c++23','-O3','-DNDEBUG',str(path),'-o',str(exe),*args],check=True)
    return exe
def run(exe,inp,*args):
    ret=sp.run([exe,*map(str,args)],stdin=inp.open('rb'),capture_output=True,check=True)
    if ret.stderr: print(ret.stderr.decode(),file=sys.stderr,end='')
    return ret.stdout.decode().strip()
def scorer(inp,ans):
    return sp.check_output([base/'score.exe',inp,ans]).decode().strip()
def change(code,a,b):
    assert code.count(a)==1,a
    return code.replace(a,b)
def replay_code(code):
    code=code.replace('namespace defect {','long long roots,moveds,levels,states;\nnamespace defect {',1)
    code=change(code,'    int style=lens::style;', '    roots++;\n    int style=lens::style;')
    code=change(code,'        const Node &node=tree[at];','        ++states;\n        const Node &node=tree[at];')
    code=change(code,'            return tree[tail].depth+1;', '            ++moveds;levels+=tree[tail].depth+1;\n            return tree[tail].depth+1;')
    return code[:code.index('int main() {')] + (src/'replay.hpp').read_text(encoding='utf-8')
def contrast(exe,tag,stage,timeout,modes,indices,rounds):
    with (work/f'{tag}.tsv').open('w') as out:
        print('key\tround\tmode\telapsed\tbase\tbest\tdelta\troots\taccept\tsteps\tstates\tdist',file=out)
        total={m:0. for m in modes}
        for rep in range(rounds):
            for i,ii in enumerate(indices):
                key=wide[ii]
                scores={}
                for mode in modes[::1-2*((i+rep)%2)]:
                    target=work/f'{tag}_{ii}_{mode}_{rep}.out'
                    row=run(exe,cases[key],work/f'{key}.{stage}',timeout,mode,target,rep).split()
                    delta=float(row[3])
                    scores[mode]=delta
                    total[mode]+=delta/rounds
                    print(key,rep,mode,*row,sep='\t',file=out,flush=True)
                print(key,' '.join(f'{scores[m]:.4f}' for m in modes))
        print(tag,' '.join(f'{m}={total[m]:.5f}' for m in modes))
def replay(tag,stage,timeout,modes,indices,rounds=1,code=None):
    if code is None: code=v16.read_text(encoding='utf-8')
    tmp=src/f'replay_{tag}.cpp'
    tmp.write_text(replay_code(code),encoding='utf-8')
    contrast(build(tmp,tag),tag,stage,timeout,modes,indices,rounds)
def insert(code,anchor,file):
    return change(code,anchor,(src/file).read_text(encoding='utf-8')+'\n'+anchor)
def addReplay(code,body):
    return change(code,'int main() {','#define CUSTOM_REPLAY\nvoid custom(int mode){'+body+'}\nint main() {')
def thin(code):
    code=insert(code,'constexpr int maxNodes=36;','thin.hpp')
    code=change(code,'        if(style==1){','        if(thinMode)sparse(node.h,take,at);\n        else if(style==1){')
    return addReplay(code,'defect::thinMode=mode;defect::orbit(timeLimit,0);')
def ticket(code):
    code=insert(code,'constexpr int maxNodes=36;','ticket.hpp')
    code=change(code,'        if(style==1){','        if(ticketMode)ticket::pass(node.h,take,at);\n        else if(style==1){')
    code=change(code,'        int target=36;','        ticket::begin();\n        int target=36;')
    return addReplay(code,'defect::ticketMode=mode;defect::orbit(timeLimit,0);')
def surge(code):
    code=insert(code,'void optimizeRoute() {','surge.hpp')
    return addReplay(code,'defect::surge(timeLimit,mode);')
def strand(code):
    code=insert(code,'constexpr int maxNodes=36;','strand.hpp')
    code=change(code,'struct Selector {','extern int strandMode;\nstruct Selector {')
    code=change(code,'    int style=lens::style;','    if(strandMode>=41&&strandMode<=44)return strand(h,limit,discount,jitter,temp);\n    int style=lens::style;')
    code=change(code,'        int i=3;\n        while(i>0', '''        if(strandMode==45) {
            for(int k=0;k<4&&branch[k].rank>-1e20;++k)if(branch[k].p==e.p&&branch[k].q==e.q&&branch[k].r==e.r)return;
        }
        int i=3;
        while(i>0''')
    code=change(code,'        if(finish.rank>1e-6 || at+1==limit) break;',
                '        if((finish.rank>1e-6 && strandMode!=46)|| at+1==limit) break;')
    return '#define CUSTOM_REPLAY\n'+addReplay(code,'defect::strandMode=mode;defect::orbit(timeLimit,0);')
def rays(code):
    code=insert(code,'constexpr int maxNodes=36;','rays.hpp')
    code=change(code,'        if(style==1){','        if(rayMode)rays::pass(node.h,take,at);\n        else if(style==1){')
    return addReplay(code,'defect::rayMode=mode;defect::orbit(timeLimit,0);')
def beam(code):
    code=rays(code)
    code=insert(code,'void optimizeRoute() {','beam.hpp')
    return change(code,'defect::rayMode=mode;defect::orbit(timeLimit,0);',
        'if(mode==60)twin::run(timeLimit);else defect::warm(timeLimit,mode);')
def combo(code):
    code=beam(code)
    return change(code,'if(mode==60)twin::run(timeLimit);else defect::warm(timeLimit,mode);',r'''
    double start=elapsed(),span=timeLimit-start;
    if(mode==70)twin::run(start+span*.3182);
    else if(mode==71)defect::warm(start+span*.3182,61);
    else if(mode==72)defect::warm(start+span*.23,64);
    else if(mode==73)defect::warm(start+span*.22,61);
    else if(mode==74)defect::orbit(start+span*.3182,0);
    defect::rayMode=0;
    defect::orbit(start+span*(mode==70?.948:1.),0);
    if(mode==70)slot13::tail(timeLimit);''')
def freeze():
    code=v16.read_text(encoding='utf-8')
    code=change(code,'void optimizeRoute() {',r'''
void snapshot(const char *name) {
    FILE *out=fopen((string(getenv("SPBASE"))+"."+name).c_str(),"wb");
    for(int t=1;t<=n;t++)fprintf(out,"%d%c",best.a[t],t<n?' ':'\n');
    fclose(out);
    double gap=0.;
    for(int t=0;t<=n;t++)gap+=globalSearch::loss[best.a[t]][best.a[t+1]];
    printf("%s\t%.4f\t%.7f\t%.6f\t%.3f\t%.3f\t%.3f\t%.3f\t",name,elapsed(),
        100*exp(best.value())/(qsum+1e5*(n-1)),best.cost/double(budget),
        (best.cost-chainPath::lower)/double(budget)/edgeScale,gap/edgeScale,
        double(best.quality-qsum)*.001/(n-1),double(best.risk)*.001/(n-1));
}
void optimizeRoute() {''')
    code=change(code,'    cur = best;\n    // DP','    snapshot("beam");\n    cur = best;\n    // DP')
    code=change(code,'    int width=policy.bridgeWidth;', '    snapshot("warm");\n    int width=policy.bridgeWidth;')
    code=change(code,'    slot13::tail(timeLimit);','    snapshot("main");\n    slot13::tail(timeLimit);\n    snapshot("end");')
    code=change(code,'    const auto &ans = best.cost <= budget ? best : cheapest;', '    return 0; const auto &ans=best;')
    file=src/'freeze.cpp'
    file.write_text(code,encoding='utf-8')
    exe=build(file,'freeze')
    with (work/'freeze.tsv').open('w') as out:
        print('input\tstage\telapsed\tpoints\tbudgetFrac\tcGap\tedgeGap\tgain\trisk',file=out)
        for key in wide:
            os.environ["SPBASE"]=str(work/key)
            result=run(exe,cases[key]).split('\t')
            for i in range(0,len(result),8):
                print(key,*result[i:i+8],sep='\t',file=out)
            print(key,result[-8:],scorer(cases[key],work/f'{key}.end'))
def cert(rounds):
    exe=build(src/'cert.cpp','cert')
    with (work/f'cert{rounds}.tsv').open('w') as out:
        print('key\tV16\trawAP\tincidences\tbestUB\tdelta\twall\tmaxLogGainE12',file=out)
        for k in wide:
            print(k,run(exe,cases[k],work/f'{k}.end',rounds),sep='\t',file=out)
    print((work/f'cert{rounds}.tsv').read_text())
def weave(stage,span,timeout,style='weave'):
    exe=build(src/'weave.cpp',style,*(['-DSMART'] if style=='smart' else []))
    output=work/f'{style}{stage}{span}.tsv'
    with output.open('w') as out:
        print('key\tcomplete\tlast\tcalls\ttrials\ttangent\tvalid\tbetter\tbetter5+\tmaxcuts\tmaxspan\tgain\twall',file=out)
        for k in wide:
            print(k,run(exe,cases[k],work/f'{k}.{stage}',span,timeout),sep='\t',file=out)
    print(output.read_text())
if __name__=='__main__':
    if sys.argv[1]=='probe':
        exe=build(src/'probe.cpp','probe')
        with (work/'probe.tsv').open('w') as f:
            print('name\tn\tm\tfreedom\twidth\twindows\tpins\tbudgetFrac\t1000e\tnc/e\tpoints\tunrestricted',file=f)
            for key,p in cases.items():
                print(key,run(exe,p),sep='\t',file=f)
        print((work/'probe.tsv').read_text())
    if sys.argv[1]=='freeze':
        freeze()
    if sys.argv[1]=='cert':
        cert(int(sys.argv[2]))
    if sys.argv[1]=='weave':
        weave(*sys.argv[2:])
    if sys.argv[1]=='baseline':
        replay('baseline','warm',.60,[0,1,2],range(7))
    if sys.argv[1]=='thin':
        replay('thin','warm',.46,[0,11,12,13,14],range(5),code=thin(v16.read_text(encoding='utf-8')))
    if sys.argv[1]=='ticket':
        replay('ticket','warm',.65,[0,21,22,23,24],range(7),code=ticket(v16.read_text(encoding='utf-8')))
    if sys.argv[1]=='surge':
        replay('surge','warm',.67,[0,31,32,33,34],range(7),code=surge(v16.read_text(encoding='utf-8')))
    if sys.argv[1]=='strand':
        replay('strand','warm',.50,[0,41,42,43,44,45,46],range(5),code=strand(v16.read_text(encoding='utf-8')))
    if sys.argv[1]=='rays':
        replay('rays','warm',.7,[0,51,52,53,54],range(7),code=rays(v16.read_text(encoding='utf-8')))
    if sys.argv[1]=='beam':
        replay('beam','beam',.87,[60,61,62,63,64],range(7),code=beam(v16.read_text(encoding='utf-8')))
    if sys.argv[1]=='combo':
        replay('combo','beam',2.05,[70,71,72,73,74],[0,1,2,5,6,7,8],code=combo(v16.read_text(encoding='utf-8')))
