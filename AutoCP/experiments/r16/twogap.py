"""R16 Q3 positive controls. Evaluate actual sources and known legal witnesses."""
from prepare import r,d,a,source,sha
import subprocess as sp,ctypes,itertools,json,sys,csv
p=r/'main'
def generate(k,val):
    n=500
    arcs=[[0]*n for i in range(n)]
    for i in range(n-1):arcs[i][i+1]=val
    blocks=[list(range(x,x+k)) for x in range(2,n,k)]
    edges=[]
    for b in blocks:
        for x,y in zip(b,b[1:]):
            edges.append((x,y));arcs[x-1][y-1]=100
    for x,y in zip(blocks,blocks[1:]):arcs[y[-1]-1][x[0]-1]=100
    rows=[(n,1,10**15)]+[(0,1,n+1-i,1) for i in range(1,n+1)]
    rows+=arcs+[[0]*n]*n+[(len(edges),)]+edges+[(1,1)]+[(2,n-1)]*(n-2)+[(n,n)]
    file=p/f'trap{k}.in'
    file.write_text('\n'.join(' '.join(map(str,x))for x in rows)+'\n')
    return file,[1,*itertools.chain.from_iterable(reversed(blocks)),n]
def evaluate(key,file,solution,expected):
    out=p/(key+'-'+file.stem+'.out')
    out.write_bytes(solution)
    s=sp.check_output([r.parent/'score.exe',file,out],text=True,timeout=10)
    assert 'valid: yes' in s
    seq=list(map(int,solution.split()))
    print(key,file.name,round(float(s.split()[-1]),8),'old',seq==list(range(1,501)),'target',seq==expected,flush=True)
    return float(s.split()[-1])
def run(ids):
    assert ctypes.windll.kernel32.SetProcessAffinityMask(ctypes.c_void_p(-1),12)
    graphs=[generate(1,94),generate(2,90)]
    with (a/'trap.csv').open('a',newline='') as f:
        w=csv.writer(f,lineterminator='\n')
        if not f.tell():
            w.writerow(['version','sha256','case','score','identity','target'])
            for file,order in graphs:
                score=evaluate('witness',file,(' '.join(map(str,order))+'\n').encode(),order)
                w.writerow(['known',sha(file),file.name,score,False,True])
        for i in ids:
            src=source(i) if i[0].isdigit() else p/(i+'.cpp')
            exe=p/('pair-'+i+'.exe')
            sp.run(['g++','-std=gnu++23','-O2',src,'-o',exe],check=True,timeout=120)
            for file,order in graphs:
                data=sp.check_output([exe],input=file.read_bytes(),timeout=7)
                score=evaluate(i,file,data,order)
                ans=list(map(int,data.split()))
                w.writerow([i,sha(src),file.name,score,ans==list(range(1,501)),ans==order])
                f.flush()
if __name__=='__main__':run(sys.argv[1:])
