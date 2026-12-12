from probe import root,work,build
import subprocess as sp,csv,sys

if __name__=='__main__':
    d=root/sys.argv[1];d.mkdir()
    exe=d/'cost.exe'
    name='aligncost.cpp'if sys.argv[2]=='chain'else 'consensus.cpp'
    sp.run(['g++','-std=gnu++23','-O3',work/name,'-o',exe],check=True)
    with (d/'table.csv').open('w',newline='')as f:
        w=csv.writer(f)
        w.writerow('case epoch time gap assignment slack matched norm'.split())
        for folder,pattern,inputs in [(root/'far12','*.1.4.out',root/'ridgeDev'),(root/'scope9','*.5.5.out',build)]:
            for ref in sorted(folder.glob(pattern)):
                case=inputs/(ref.name.split('.')[0]+'.in')
                cmds=[exe,ref,sys.argv[2]]
                res=sp.check_output(cmds,stdin=case.open('rb'),timeout=90).decode().splitlines()
                for line in res:w.writerow([case.stem,*line.split()])
                f.flush()
                print(case.stem,res[0].split()[2],res[-1],flush=True)
