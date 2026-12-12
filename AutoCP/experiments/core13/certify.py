from probe import build,root,score,work
import sys,csv,subprocess as sp,math

def run(name):
    d=root/name
    d.mkdir()
    exe=d/'cert.exe'
    sp.run(['g++','-std=gnu++23','-O2',work/'certify.cpp','-o',exe],check=True)
    with (d/'ups.csv').open('w',newline='') as f:
        w=csv.writer(f)
        w.writerow('source instance left cap rotations rotations_scanned ub_log z valid actual_log sec ub_pts'.split())
        for tag,folder,pattern,inputs in [('v5',root,'*.base.out',build),
                        ('v9',root/'scope9','*.0.5.out',build),
                        ('v10',root/'ridgeStage10','*.4.out',root/'ridgeDev'),
                        ('warm',root/'ridgeStage10','*.1.out',root/'ridgeDev')]:
            val=[0.]*3
            pos=0;times=[]
            for ref in sorted(folder.glob(pattern)):
                key=ref.name.split('.')[0]
                case=inputs/(key+'.in')
                start=score(case,ref)
                with case.open('rb') as inp:
                    r=sp.run([exe,ref],stdin=inp,capture_output=True,timeout=6,check=True)
                for i,line in enumerate(r.stderr.decode().splitlines()):
                    items=line.split()
                    pts=start*math.expm1(float(items[3]))
                    val[i]+=pts
                    if i==2:
                        times.append(float(items[-1]))
                        pos+=int(pts>1e-8)
                    w.writerow([tag,key,start,*items,pts])
                f.flush()
            print(tag,'n',len(times),'positive',pos,'ub',val,'max time',max(times),flush=True)

if __name__=='__main__':run(sys.argv[1])
