import subprocess as sp, csv,sys
from run import root,compileit,cases,score
def measure(tag,count):
    folder=root/tag
    folder.mkdir()
    exe=compileit(folder,'bound')
    with (folder/'bound.csv').open('w',newline='') as f:
        wr=csv.writer(f)
        wr.writerow('name stage k i raw ub real target tou boundgain all fixed anywhere'.split())
        for name,inp,ref in cases('all'):
            with inp.open('rb') as fin:
                r=sp.run([exe,ref,root/'handoff'/f'{name}.0.0.warm.out',str(count)],stdin=fin,capture_output=True,timeout=60,check=True)
            for line in r.stdout.decode().splitlines():wr.writerow([name,*line.split()])
            f.flush()
            print(name,flush=True)
def report(tag):
    d=list(csv.DictReader((root/tag/'bound.csv').open()))
    bases={r['name']:r for r in csv.DictReader((root/'handoff'/'results.csv').open()) if r['arm']=='0'}
    for stage in ('check','beam','warm'):
        v=[r for r in d if r['stage']==stage]
        print(stage,len(v))
        missing=sum(abs(float(r['tou'])+float(bases[r['name']]['warm' if stage=='warm' else 'base']))<1e-7 for r in v)
        print('no matching, matched but negative',missing,sum(float(r['tou'])< -1e-8 for r in v)-missing)
        if stage=='check':
            print('positive all/fixed/anywhere',*[sum(float(r[c])>1e-10 for r in v) for c in ('all','fixed','anywhere')])
            old={(r['name'],r['i']):r for r in csv.DictReader((root/'or12'/'results.csv').open())}
            for r in v:
                prev=old[r['name'],r['i']]
                for x,y in [('all','all'),('fixed','lock')]:
                    assert abs(float(r[x])-float(prev[y]))<1e-9
        for col in ('raw','ub','real','target','tou','boundgain'):
            x=[float(r[col]) for r in v]
            print(col,len(x),sum(z>=-1.e-8 for z in x),sum(z>1.e-8 for z in x),
                sum(z< -1.e-8 for z in x),round(sum(max(0,z)for z in x),6))
if __name__=='__main__':
    if len(sys.argv)>2:measure(sys.argv[1],int(sys.argv[2]))
    report(sys.argv[1])
