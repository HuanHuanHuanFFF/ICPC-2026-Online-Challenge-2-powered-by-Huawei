"""Exhaustively audit cyclic subsequence DP and probe frozen trajectory points."""
from trial import *
from affine import make_text
NEG=-(1<<120)
def compile_dp():
    s=al().split('int main(){')[0]+'\n'+(HERE/'cycle_driver.cpp').read_text()
    p=build.SRC/'ordered-shift.cpp';p.write_bytes(s.encode())
    build.compile_solver('ordered-shift',p,build.PARENTS['AL262'])
def call(input_data,orders):
    raw=input_data+b'\n'+str(len(orders)).encode()+b'\n'
    raw+=b'\n'.join((' '.join(map(str,a))).encode() for a in orders)+b'\n'
    p=subprocess.run([str(BIN/'ordered-shift.exe')],input=raw,capture_output=True,creationflags=PRIO,timeout=90)
    if p.returncode:raise RuntimeError((p.returncode,p.stderr[:800]))
    lines=p.stdout.decode().splitlines()
    assert len(lines)==len(orders)
    for l in lines:
        count,d,v,w,c,g,e,k,*path=l.split()
        assert len(path)==int(k)
        yield float(count),int(d),int(v),int(w),int(c),int(g),int(e),[int(i)-1 for i in path]
def rotate(a,r):
    b=list(a)
    for i,j in zip(r,r[1:]+r[:1]):b[i]=a[j]
    return b
def components(z,a):
    return bench.score(z,[x-1 for x in a])
def verify(z,a,result,brute=False):
    count,d,v,w,c,g,e,path=result
    assert path==sorted(set(path),reverse=(d==-1)) and all(0<=i<z.n for i in path)
    b=rotate(a,path)
    s=components(z,a);q=components(z,b)
    assert s['status']=='ok' and q['status'] in ('ok','budget')
    assert q['cost']==c and round(q['quality']*1000)==g and round(q['E']*1000)==e
    H=round(s['quality']*1000)
    def merit(p):
        return (500000*(round(p['quality']*1000)-H)-H*(round(p['E']*1000)-round(s['E']*1000)))*z.B-H*500000*(p['cost']-s['cost'])
    assert (not path and count==0 and v==NEG) or (path and v==merit(q))
    if brute:
        total=0;top=sw=NEG
        for k in range(2,z.n+1):
            for selection in itertools.combinations(range(z.n),k):
                seq=list(selection)
                for p0 in [seq,seq[::-1]]:
                    info=components(z,rotate(a,p0))
                    if info['status'] not in ('ok','budget'):continue
                    total+=1;top=max(top,merit(info))
                    if k==2:sw=max(sw,merit(info))
        assert count==total and v==top and w==sw,(count,total,v,top,w,sw,a,result)
    return dict(log2=math.log2(count) if count else -1,dir=d,length=len(path),contig=int(bool(path) and max(path)-min(path)+1==len(path)),
                positive=int(v>0),swap_up=int(w>0),valid=int(q['status']=='ok'),linear=v/(max(1,H)*500000*z.B) if path else 0.,
                true_gain=q['score']-s['score'] if q['status']=='ok' else 0.,base=s['score'])
def audit(tests):
    npaths=total=0;file=WORK/'checkshift.in'
    for k in range(tests):
        n=3+k%8
        rng=random.Random(9827451+k)
        a=list(range(1,n+1));rng.shuffle(a)
        price=rng.randrange(1,200001)
        rows=[f'{n} {price} {10**15}']
        for i in range(n):rows.append(f'{rng.randrange(101)} {rng.randrange(50001)} {rng.randrange(1,10001)} {rng.randrange(1,10001)}')
        for typ in range(2):
            for i in range(n):
                rows.append(' '.join('0' if i==j else ('%.3f'%(rng.randrange(1001)/1000) if typ else str(rng.randrange(101))) for j in range(n)))
        edges=[(a[i],a[j]) for i in range(n) for j in range(i+1,n) if rng.random()<[0,.08,.18,.30][k//8%4]]
        rows.append(str(len(edges)));rows.extend('%d %d'%e for e in edges)
        for x in range(1,n+1):
            pos=a.index(x)+1
            rows.append(f'1 {n}' if k%3==0 else f'{rng.randint(1,pos)} {rng.randint(pos,n)}')
        d=('\n'.join(rows)+'\n').encode();file.write_bytes(d);z=bench.parse(file)
        r=list(call(d,[a]))[0];verify(z,a,r,True);npaths+=int(r[0]);total+=2*((1<<n)-n-1)
    print('tiny',tests,total,npaths,flush=True)
def profile(limit,path):
    by={(r['case'],r['seconds'],r['seed']):r for r in load('ref') if r['version']=='AL262'}
    out=[]
    for case,kind,n,seed in list(spec('dev'))[:limit]:
        if (case,100,SEED[7]) not in by:continue
        z,h=readcase(case)
        a=by[case,5,SEED[0]];b=by[case,100,SEED[7]]
        arr=records(a);orders=[]
        times=[.44,.7,1.5,3.,5,100]
        for sec in times[:-2]:
            idx=arr['t'].searchsorted(sec,side='right')-1;assert idx>=0
            orders.append(arr[idx]['a'].tolist())
        orders.extend([a['order'],b['order']])
        result=list(call(inputfile(case).read_bytes(),orders))
        for t,s,r in zip(times,orders,result):
            out.append(dict(case=case,t=t,**verify(z,s,r)))
        print(case,' '.join('%+.5f'%r['true_gain'] for r in out[-6:]),flush=True)
    for t in times:
        a=[r for r in out if r['t']==t]
        print('TOTAL',t,len(a),'up',sum(r['positive'] for r in a),'swap',sum(r['swap_up'] for r in a),
             'true',sum(r['true_gain']>1.e-9 for r in a),'total',sum(max(0.,r['true_gain']) for r in a),
             'novel',sum(r['length']>2 and not r['contig'] and r['true_gain']>1.e-9 for r in a),flush=True)
    if path:
        assert len(out)==limit*6
        table(path,out)
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--make',action='store_true');p.add_argument('--test',type=int)
    p.add_argument('--count',type=int);p.add_argument('--save',type=Path);o=p.parse_args()
    if o.make:compile_dp()
    if o.test:audit(o.test)
    if o.count:profile(o.count,o.save)
