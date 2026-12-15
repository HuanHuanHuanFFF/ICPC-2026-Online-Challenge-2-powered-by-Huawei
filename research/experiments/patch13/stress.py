"""Reprice each developer case so the given feasible snapshot has zero slack."""
import sys,subprocess as sp,csv,re
from run import root,compileit,cases,score
def run(tag):
    folder=root/tag
    folder.mkdir()
    exe=compileit(folder,'probe',True)
    with (folder/'stress.csv').open('w',newline='') as f:
        wr=csv.writer(f)
        wr.writerow('name budget base patch selected matched paid improved tries failed'.split())
        for name,inp,saved in cases('all'):
            raw=inp.read_bytes()
            data=raw.split(None,3)
            n,initial,_=map(int,data[:3])
            jobs=data[3].split(None,4*n)
            length=initial;cost=0
            for x in map(int,saved.read_bytes().split()):
                o,p,q=map(int,jobs[4*x-3:4*x])
                cost+=length*p+o*q;length+=o
            copy=folder/(name+'.in')
            copy.write_bytes(re.sub(br'^(\s*\d+\s+\d+\s+)\d+',lambda m:m[1]+str(cost).encode(),raw,count=1))
            with copy.open('rb') as fin:
                # Offline assertions, five seconds per repriced case. The original
                # run used -.05 and 100 (same 5 s product in probe.cpp).
                r=sp.run([exe,saved,'0','-5','1','48','1'],stdin=fin,capture_output=True,check=True,timeout=10)
            out=folder/(name+'.out')
            out.write_bytes(r.stdout.splitlines()[0]+b'\n')
            base=score(copy,saved);value=score(copy,out)
            assert value>=base-1.e-8
            st=r.stderr.decode().split()
            wr.writerow([name,cost,base,value,*[st[i] for i in (9,10,11,12,17,20)]])
            f.flush()
def report(tag):
    data=list(csv.DictReader((root/tag/'stress.csv').open()))
    print(len(data),*[sum(int(r[k])for r in data) for k in ('selected','matched','paid','improved','tries','failed')])
    print(sum(float(r['patch'])-float(r['base']) for r in data))
if __name__=='__main__':
    if len(sys.argv)>2:run(sys.argv[1])
    report(sys.argv[1])
