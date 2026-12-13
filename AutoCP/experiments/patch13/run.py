from pathlib import Path
import argparse, subprocess as sp, csv, statistics, time, os
work=Path(__file__).resolve().parent
build=work.parents[2]/'build'/'cf2291'
root=build/'patch13'
sets=[('ridge',build/'core13'/'ridgeDev',build/'core13'/'ridgeStage13b','*.0.out'),
      ('bench',build,build/'core13'/'scope9','bench0-*.0.1.out')]

def cases(which):
    for group,bank,saved,mask in sets:
        if which not in [group,'all']: continue
        files=sorted(saved.glob(mask))
        assert len(files)==12
        for f in files:
            name=f.name.split('.')[0]
            yield name,bank/(name+'.in'),f
def compileit(folder,src,check=False):
    exe=folder/(src+'.exe')
    opts=['g++','-std=c++23','-O2','-DNDEBUG']
    if check:opts.append('-DPATCH_CHECK')
    env=os.environ.copy()
    env['TMPDIR']=env['TMP']=env['TEMP']=str(folder)
    sp.run([*opts,work/(src+'.cpp'),'-o',exe],check=True,env=env)
    return exe
def score(inp,out):
    pts=float(sp.check_output([build/'score.exe',inp,out]).split()[-1])
    assert pts>0
    return pts
def test():
    a=argparse.ArgumentParser()
    a.add_argument('tag')
    a.add_argument('--which',default='all')
    a.add_argument('--span',type=float,default=-.12)
    a.add_argument('--arms',nargs='+',default=['0','1','2','3','4','5'])
    a.add_argument('--check',action='store_true')
    a.add_argument('--reps',type=int,default=1)
    a.add_argument('--first',type=int,default=0)
    args=a.parse_args()
    folder=root/args.tag
    folder.mkdir(parents=True)
    exe=compileit(folder,'probe',args.check)
    fields='patchTime warmTime finalTime mix pins tight chains rounds offers selected matched paid improved initial terminal slots runs steps options changes failed net loss'.split()
    with (folder/'results.csv').open('w',newline='') as f:
        wr=csv.writer(f)
        wr.writerow('name rep order arm base patch warm final'.split()+fields)
        for rep in range(args.first,args.reps+args.first):
            sums={arm:[0.,0.,0.] for arm in args.arms}
            for idx,(name,inp,saved) in enumerate(cases(args.which)):
                base=score(inp,saved)
                order=args.arms.copy()
                j=idx%len(order);order=order[j:]+order[:j]
                if rep%2:order.reverse()
                vals={}
                for rank,arm in enumerate(order):
                    spec=arm.split('.')
                    m,k,q=spec+['48','100'][len(spec)-1:]
                    with inp.open('rb') as fin:
                        r=sp.run([exe,saved,str(rep),str(args.span),m,k,str(int(q)/100)],
                                 stdin=fin,capture_output=True,check=True,timeout=15)
                    diag=r.stderr.split()
                    assert len(diag)==len(fields)
                    scores=[];cache={b' '.join(saved.read_bytes().split()):base}
                    for phase,line in zip(['patch','warm','final'],r.stdout.splitlines(),strict=True):
                        out=folder/f'{name}.{rep}.{arm}.{phase}.out'
                        out.write_bytes(line+b'\n')
                        if line not in cache:cache[line]=score(inp,out)
                        scores.append(cache[line])
                    wr.writerow([name,rep,rank,arm,base,*scores,*[x.decode() for x in diag]])
                    f.flush()
                    for j,z in enumerate(scores):sums[arm][j]+=z-base
                    vals[arm]=scores[-1]-base
                print(rep,name,*['%+.4f'%vals[a] for a in args.arms],flush=True)
            print(rep,'totals',[(a,[round(x,5) for x in v]) for a,v in sums.items()],flush=True)
if __name__=='__main__':test()
