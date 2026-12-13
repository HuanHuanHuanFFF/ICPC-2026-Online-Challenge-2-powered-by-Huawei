from probe import root,work,build
import sys,csv,subprocess as sp

if __name__=='__main__':
    folder=root/sys.argv[1]
    folder.mkdir()
    exe=folder/'probe.exe'
    sp.run(['g++','-std=gnu++23','-O2',work/'carry.cpp','-o',exe],check=True)
    width=sys.argv[2]
    with (folder/'stats.csv').open('w',newline='')as f:
        wr=csv.writer(f)
        wr.writerow('bank name phase time steps depth bound true'.split())
        for bank,saved,suffix in [(build,'scope9','.0.3.out'),(root/'ridgeDev','ridgeStage13b','.2.out'),
                    (root/'poolDev','poolStage14','.4.out'),(root/'ridgeDev','ridgeStage13b','.1.out'),
                    (root/'ridgeDev','ridgeStage13b','.0.out')]:
            total=[0.]*5
            for p in sorted((root/saved).glob('*'+suffix)):
                name=p.name.split('.')[0]
                with (bank/(name+'.in')).open('rb')as inp:
                    data=sp.check_output([exe,p,width],stdin=inp,timeout=20).decode().split()
                wr.writerow([saved,name,suffix,*data])
                total=[a+float(x) for a,x in zip(total,data)]
            f.flush()
            print(saved,suffix,*total,flush=True)
