from probe import root,work,build,score
import sys,csv,subprocess as sp

if __name__=='__main__':
    out=root/sys.argv[1];out.mkdir()
    exe=out/'probe.exe'
    sp.run(['g++','-std=gnu++23','-O2',work/'longring.cpp','-o',exe],check=True)
    options=[(14,0,5),(12,1,5),(12,2,5),(12,3,5),(6,0,7),(6,2,7)]
    with (out/'stats.csv').open('w',newline='')as f:
        w=csv.writer(f)
        w.writerow('name phase degree mode k delta paths single promising legal wins diameter time'.split())
        for bank,saved,suffix in [(build,'scope9','.0.3.out'),(root/'ridgeDev','ridgeStage13b','.2.out'),
                       (root/'poolDev','poolStage14','.4.out'),(root/'ridgeDev','ridgeStage13b','.1.out')]:
            total=[0.]*len(options)
            for ref in sorted((root/saved).glob('*'+suffix)):
                name=ref.name.split('.')[0]
                case=bank/(name+'.in');start=score(case,ref)
                for h,args in enumerate(options):
                    dest=out/f'{ref.stem}.{h}.out'
                    with case.open('rb')as inp,dest.open('wb')as g:
                        r=sp.run([exe,ref,*map(str,args)],stdin=inp,stdout=g,stderr=sp.PIPE,timeout=12)
                    if r.returncode:raise ValueError(r.stderr)
                    delta=score(case,dest)-start
                    diag=r.stderr.decode().split()
                    if len(diag)!=7:raise ValueError(diag)
                    w.writerow([name,suffix,*args,delta,*diag]);total[h]+=delta
                f.flush()
            print(saved,suffix,total,flush=True)
