from probe import work,root,score,build
import csv,subprocess as sp,sys

def check(d,ref,case,width,w):
    name=ref.name[:-4]
    result=sp.run([d/'probe.exe',ref,str(width)],stdin=case.open('rb'),capture_output=True,check=True,timeout=130)
    lines=result.stderr.decode().split()
    duration,cap,pick=lines[:3]
    vals=lines[3:]
    dest=d/(name+'.ans')
    dest.write_bytes(result.stdout)
    real=score(case,dest)-score(case,ref)
    assert abs(real-float(cap))<1.e-7
    for i in range(10):
        w.writerow([name,width,i,duration,*vals[3*i:3*i+3]])
    return real

if __name__=='__main__':
    d=root/sys.argv[1]
    width=int(sys.argv[2])
    d.mkdir()
    sp.run(['g++','-std=gnu++23','-O3',work/'five.cpp','-o',d/'probe.exe'],check=True)
    with (d/'cases.csv').open('w',newline='') as f:
        w=csv.writer(f)
        w.writerow('name width orbit seconds possible hits gain'.split())
        for sub,suf,bank in [('scope9','.0.3.out',build),('ridgeStage10','.4.out',root/'ridgeDev'),
                             ('scope9','.0.2.out',build),('ridgeStage10','.1.out',root/'ridgeDev')]:
            g=[]
            for ref in sorted((root/sub).glob('*'+suf)):
                case=bank/(ref.name.split('.')[0]+'.in')
                g.append(check(d,ref,case,width,w))
                f.flush()
            print(sub,suf,[round(i,5)for i in g],sum(g),flush=True)
