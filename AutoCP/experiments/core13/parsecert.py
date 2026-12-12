from probe import root,work,score,build
import subprocess as sp,csv,sys,math

if __name__=='__main__':
    d=root/sys.argv[1]; d.mkdir()
    w=int(sys.argv[2]);exe=d/'test.exe'
    sp.run(['g++','-std=gnu++23','-O3',work/'parsecert.cpp','-o',exe],check=True)
    with (d/'caps.csv').open('w',newline='') as f:
        writer=csv.writer(f)
        writer.writerow('name phase width gain upper_log cells joins time'.split())
        for bank,source,stage in [(build,'scope9','.0.3.out'),(root/'ridgeDev','ridgeStage10','.4.out'),
                              (build,'scope9','.0.2.out'),(root/'ridgeDev','ridgeStage10','.1.out')]:
            g=[]
            for path in sorted((root/source).glob('*'+stage)):
                name=path.name.split('.')[0]
                case=bank/(name+'.in')
                data=sp.check_output([exe,path,str(w)],stdin=case.open('rb'),timeout=90).decode().split()
                gain=score(case,path)*math.expm1(float(data[0]))
                g.append(gain)
                writer.writerow([name,stage,w,gain,*data])
                f.flush()
            print(source,stage,[round(v,5)for v in g],round(sum(g),5),flush=True)
