"""One moving exception. Recompute costs, field, all assignment duals and explicit witnesses."""
from affine import *
import affine_tiny
SW=WORK/'sweep'
BAD=1<<58
def sweep_code(cert=False):
    text=(HERE/'sweep.hpp').read_text()
    a,b=text.split('#ifdef SWEEP_CERT')
    b,c=b.split('#else');c,d=c.split('#endif')
    return a+(b if cert else c)+d
def compile_cert():
    s=al().split('int main(){')[0]+'\n'+sweep_code(True)+r'''
int main(){
    read();cheap.c=1LL<<62;construct(0.);
    Sweep::run(cpu()+50);
    fprintf(stderr,"%.6f\n",cpu());
}
'''
    p=build.SRC/'sweep-driver.cpp'
    p.write_bytes(s.encode())
    build.compile_solver('sweep-driver',p,build.PARENTS['AL262'])
def make_exception(f,n,seed):
    data=make_text(f,n,seed).decode().splitlines()
    win=[list(map(int,line.split())) for line in data[-n:]]
    i=max(range(n),key=lambda j:(win[j][1]-win[j][0],j))
    row=data[1+i].split()
    k=1 if f=='dual' else 2
    old=int(row[k]);bound=50001 if k==1 else 10000
    row[k]=str((old+bound//2-1)%bound+1 if k==2 else (old+bound//2)%bound)
    data[1+i]=' '.join(row)
    return ('\n'.join(data)+'\n').encode(),i+1,old,int(row[k])
def closure(z):
    pred,lo,hi=tighten(z)
    for i in range(z.n):
        pred[i].update(j for j in range(z.n) if i!=j and hi[j]<=lo[i])
    done=set()
    while len(done)<z.n:
        i=next(i for i in range(z.n) if i not in done and pred[i]<=done)
        for j in pred[i].copy():pred[i]|=pred[j]
        done.add(i)
    return pred,lo,hi
def solve_checked(data,small=False):
    pr=subprocess.run([str(BIN/'sweep-driver.exe')],input=data,timeout=56,capture_output=True,creationflags=PRIO)
    if pr.returncode:raise RuntimeError((pr.returncode,pr.stderr[-400:]))
    f=SW/'verify.in';f.write_bytes(data)
    z=bench.parse(f);n=z.n
    if not pr.stdout:return None
    pred,lo,hi=closure(z)
    pins={lo[x]:x for x in range(n) if lo[x]==hi[x]}
    slots=[k for k in range(n) if k not in pins]
    L=np.array([sum(int(z.o[x]) for j,x in pins.items() if j<k) for k in slots],dtype=np.int64)
    R=np.array([sum(int(z.p[x]) for j,x in pins.items() if j>k) for k in slots],dtype=np.int64)
    seq=np.fromstring(pr.stdout.decode(),dtype=np.int64,sep=' ')
    at=0;best=10**18;witness=None;zs=-1;seen=[];missing=uncertain=valid=0;costs={};constant=None
    while at<len(seq):
        t,j,m,ok,C=map(int,seq[at:at+5]);at+=5
        t-=1;j-=1;seen.append(j)
        ids,h,u,v,col=seq[at:at+5*m].reshape(m,5).T;at+=5*m
        ids=ids-1;col=col-1
        assert sorted(col)==list(range(m))
        if len(seen)==1:
            zs=t;rows=ids;potential=h
            assert set(rows)==set(range(n))-set(pins.values())-{zs}
            for i,x in enumerate(ids):
                for l,y in enumerate(ids[:i]):
                    if x not in pred[y] and y not in pred[x]:
                        assert h[i]-h[l]==z.o[x]*z.p[y]-z.o[y]*z.p[x]
            assert m==len(slots)-int(t>=0)
            must_after=np.array([zs>=0 and zs in pred[x] for x in ids])
            must_before=np.array([zs>=0 and x in pred[zs] for x in ids])
            lo0=np.array(lo)[ids];hi0=np.array(hi)[ids]
            core_o=z.o[ids];core_p=z.p[ids]
            M=np.empty((m,m),dtype=np.int64)
            update=range(m)
        else:
            assert t==zs and seen[-1]==seen[-2]+1 and np.array_equal(rows,ids) and np.array_equal(h,potential)
            update=[j-1]
        for c in update:
            k=c+int(c>=j)
            q=slots[k]
            value=h*(m-1-c)+core_o*(R[k]+(z.p[t] if t>=0 and c<j else 0))+core_p*(L[k]+(z.o[t] if t>=0 and c>=j else 0))
            M[:,c]=np.where((lo0<=q)&(q<=hi0)&~(must_before if c>=j else must_after),value,BAD)
        assigned=M[col,np.arange(m)]
        assert np.array_equal(assigned,u[col]+v)
        assert np.all(u[:,None]+v[None,:]<=M)
        if np.any(assigned==BAD):
            assert not ok;missing+=1
        elif ok:
            order=seq[at:at+n].tolist();at+=n
            a=np.array(order)-1
            assert t<0 or a[slots[j]]==t
            assert np.array_equal(np.delete(a[slots],j) if t>=0 else a[slots],ids[col])
            s=bench.score(z,a)
            assert s['status']=='ok' and s['cost']==C
            value=C-int(assigned.sum())-(int(L[j]*z.p[t]+R[j]*z.o[t]) if t>=0 else 0)
            if constant is None:constant=value
            assert constant==value
            costs[slots[j] if t>=0 else -1]=C
            valid+=1
            if C<best:best=C;witness=order
        else:uncertain+=1
    allowed=[i for i,s in enumerate(slots) if lo[zs]<=s<=hi[zs]] if zs>=0 else [len(slots)]
    assert seen==allowed
    if small:
        optimum={}
        for perm in itertools.permutations(range(n)):
            if any(pos<lo[x] or pos>hi[x] or not pred[x]<=set(perm[:pos]) for pos,x in enumerate(perm)):continue
            s=bench.score(z,perm)
            assert s['status']=='ok'
            k=perm.index(zs) if zs>=0 else -1
            optimum[k]=min(optimum.get(k,10**18),s['cost'])
        assert all(optimum[k]==v0 for k,v0 in costs.items())
        if not uncertain:assert costs==optimum
    return dict(cost=best,order=witness,exception=zs+1,slots=len(seen),valid=valid,missing=missing,uncertain=uncertain,
                duration=float(pr.stderr),cert_sha=build.sha(pr.stdout.replace(b'\r\n',b'\n')))
def tiny(count):
    SW.mkdir(exist_ok=True)
    rng=random.Random(691117)
    c=collections.Counter()
    for i in range(count):
        n=3+i%5
        pin=set(rng.sample(range(n),rng.choice([0,0,0,1])))
        z=rng.choice([x for x in range(n) if x not in pin])
        v=[(rng.randrange(100),rng.randrange(1,30) if x in pin or x==z else 9) for x in range(n)]
        edges=[(x,y) for x in range(n) for y in range(x+1,n) if (v[x][0]<=v[y][0] or z in [x,y] or i%6==1) and rng.random()<.19]
        rows=[f'{n} 4 {10**12}']+[f'50 {o} {p} 2' for o,p in v]+[' '.join(['0']*n)]*(2*n)
        rows+=[str(len(edges))]+[f'{x+1} {y+1}' for x,y in edges]
        rows+=[f'{x} {x}' if x-1 in pin else f'{rng.randint(1,x)} {rng.randint(x,n)}' if i%3 else f'1 {n}' for x in range(1,n+1)]
        cert=solve_checked(('\n'.join(rows)+'\n').encode(),True);c['cases']+=1
        if cert is None:c['none']+=1;continue
        for k in ['slots','valid','missing','uncertain']:c[k]+=cert[k]
        c['dynamic']+=bool(cert['exception'])
        c['movable']+=cert['slots']>1
    print(dict(c),flush=True)
def gen(count):
    SW.mkdir(exist_ok=True);OUT.mkdir(exist_ok=True)
    for name,f,n,seed0 in case_specs(count):
        name=name.replace('aff','one')
        data,d,old,new=make_exception(f,n,seed0)
        cert=solve_checked(data)
        if not cert or not cert['order'] or cert['uncertain']:
            print('NO EXACT RESULT',name,cert and cert['uncertain']);continue
        assert cert['exception']==d
        p=casefile(name);data=data.replace(str(10**15).encode(),str(cert['cost']).encode(),1)
        if p.exists():assert p.read_bytes()==data
        else:p.write_bytes(data)
        z=bench.parse(p)
        assert bench.score(z,np.array(cert['order'])-1)['status']=='ok'
        meta=dict(case=name,kind=f,n=n,seed=seed0,sha256=sha(p),B=z.B,m=len(z.edges),old=old,new=new)
        dump(p.with_suffix('.json'),meta)
        dump(SW/(name+'.json'),dict(**meta,**cert))
        print(name,z.B,d,cert['slots'],cert['valid'],cert['missing'],round(cert['duration'],3),flush=True)
def execute_one(label,versions,count,slots,until):
    cases=[name.replace('aff','one') for name,*_ in case_specs(count)]
    jobs=[(v+'-raw',case,4.52,0) for case in cases if casefile(case).exists() for v in versions]
    execute(label,jobs,slots,until,False,timeout=5.)
    brief(label)
if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('--make',action='store_true');p.add_argument('--gen',action='store_true')
    p.add_argument('--tiny',type=int,default=0);p.add_argument('--count',type=int,default=2)
    p.add_argument('--run');p.add_argument('--slots',type=int,default=1);p.add_argument('--label',default='one7');p.add_argument('--until')
    opt=p.parse_args()
    if opt.make:compile_cert()
    if opt.tiny:tiny(opt.tiny)
    if opt.gen:gen(opt.count)
    if opt.run:execute_one(opt.label,opt.run.split(','),opt.count,opt.slots,dt.datetime.fromisoformat(opt.until).timestamp() if opt.until else None)
