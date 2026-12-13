"""Probe the projection/assignment Lagrangian bound on development outputs.
Also compare every reported upper bound with legal permutation enumeration."""
from probe import root,build,work
import subprocess as sp,csv,sys,random,itertools,math,json,hashlib

def invoke(exe,inp,route,steps,scale):
    with inp.open('rb')as f:
        rows=sp.check_output([exe,route,str(steps),str(scale)],stdin=f,timeout=90).decode().splitlines()
    return [list(map(float,x.split(',')))for x in rows]

def small(d,exe):
    r=random.Random(7979)
    seen=0
    for trial in range(80):
        n=r.randrange(4,9);ids=range(n)
        jobs=[(17,r.randrange(50),r.randrange(1,150),2)for i in ids]
        edges=[(x,y)for x in ids for y in range(x+1,n)if r.random()<.22]
        slots=[(r.randrange(x+1),r.randrange(x,n)) for x in ids] if trial%2 else [(0,n-1)]*n
        gain=[[0 if x==y else r.randrange(100)for y in ids]for x in ids]
        risk=[[0 if x==y else r.randint(0,100)/100 for y in ids]for x in ids]
        def fee(p):
            sz=50;v=0
            for x in p:
                v+=sz*jobs[x][2]+2*jobs[x][1];sz+=jobs[x][1]
            return v
        b=math.ceil(fee(ids)*1.2)
        def merit(p):
            h=17*n+sum(gain[x][y] for x,y in zip(p,p[1:]))
            return math.log(h)-fee(p)/b-.002*sum(risk[x][y] for x,y in zip(p,p[1:]))
        orig=merit(tuple(ids));opt=orig
        for z in itertools.permutations(ids):
            if not all(slots[x][0]<=i<=slots[x][1]for i,x in enumerate(z)):continue
            if any(z.index(i)>z.index(j) for i,j in edges)or fee(z)>b:continue
            opt=max(opt,merit(z));seen+=1
        data=[(n,50,b),*jobs,*gain,*risk,(len(edges),),*((x+1,y+1)for x,y in edges),*((x+1,y+1)for x,y in slots)]
        inp=d/'small.in';out=d/'small.out'
        inp.write_text(''.join(' '.join(map(str,line))+'\n'for line in data))
        out.write_text(' '.join(str(x+1)for x in ids)+'\n')
        rows=invoke(exe,inp,out,18,1.2)
        assert min(x[5]for x in rows)+1.e-8>=opt-orig
    print('enumerated',seen,'legal paths on 80 small cases',flush=True)

if __name__=='__main__':
    d=root/sys.argv[1];d.mkdir();exe=d/'cross.exe'
    sp.run(['g++','-std=gnu++23','-O2',work/'crossdual.cpp','-o',exe],check=True)
    small(d,exe)
    bank=root/'bufferDev17'
    meta=json.loads((bank/'run.json').read_text())
    hashes=json.loads((bank/'hashes.json').read_text())
    with (d/'diagnostic.csv').open('w',newline='')as f:
        w=csv.writer(f);w.writerow('case it width transport seam gap best elapsed'.split())
        for i,key in enumerate(meta['cases']):
            inp=next(p/key for p in [build,root/'dev',root/'ridgeDev'] if (p/key).is_file())
            assert hashlib.sha256(inp.read_bytes()).hexdigest()==hashes['cases'][i]
            result=invoke(exe,inp,bank/f'{i}-0.base.out',24,.18)
            for x in result:w.writerow([key,*x])
            f.flush()
            print(key,round(result[0][4],6),round(result[-1][5],6),flush=True)
