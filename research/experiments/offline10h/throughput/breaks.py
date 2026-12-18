from suffix import all_data
from labfast import *
import struct
def covered(p,q):
    idx={x:i for i,x in enumerate(p)};v=[idx[x] for x in q];n=len(v);i=0
    while i<n:
        if v[i]==i:i+=1;continue
        j=v[i];u=i
        while u<n and v[u]==j+(u-i):u+=1
        end=j+u-i
        if j<=i or end>n or v[u:end]!=list(range(i,j)):return False
        i=end
    return True
def fixture():
    starts,_,_,_,_=all_data()
    cases={}
    for r in read(HERE/'suffix.csv'):
        c,t=r['case'],r['stage'];p=starts[c,t];q=p[:]
        for x in r['cuts'].split():
            a,b,d=map(int,x.split(','));q[a:d]=p[b:d]+p[a:b]
        assert covered(p,q)
        cases.setdefault(c,[]).append((t,0,1,p,q))
    cnt=0
    for r in read(HERE.parent.parent/'offline5h/findings/reference/crossings.csv'):
        if not (r['version']=='AL262' and r['source']=='ref' and r['reached']=='True'):continue
        c=r['case'];f=OLD/'runs/ref'/(c+'__AL262__100__6067990547.json')
        j=json.loads(f.read_text());n=len(j['order']);tr=f.with_suffix('.trz')
        assert sha(tr)==j['trace_sha'];raw=zlib.decompress(tr.read_bytes());stride=26+n*2
        prev=j['events']-1-int(r['events_after'])
        def order(i):return list(struct.unpack_from('<'+str(n)+'H',raw,i*stride+26))
        def when(i):return struct.unpack_from('<d',raw,i*stride)[0]
        for i in range(prev+1,j['events']):
            a=order(i-1);b=order(i)
            cases[c].append(('wait' if when(i)-when(i-1)>=1 else 'burst',i,int(covered(a,b)),a,b));cnt+=1
    assert cnt==1665
    p=WORK/'breaks.in'
    with p.open('w') as file:
        for c,x in sorted(cases.items()):
            print(c,len(x[0][3]),len(x),file=file)
            for t,i,k,a,b in x:print(t,i,k,*a,*b,file=file)
    return p
def summarize(rows,dest='breaks.csv'):
    out=[]
    for group in sorted({r['group'] for r in rows}):
      for mode in range(4):
        a=[r for r in rows if r['group']==group and int(r['mode'])==mode and int(r['r'])>0]
        if not a:continue
        x=dict(group=group,mode=mode,n=len(a))
        for k in ['covered','struct','feasible','notzero','match','beats','good']:x[k]=sum(int(r[k]) for r in a)
        for k in ['goal','delta']:x[k]=sum(float(r[k]) for r in a)
        x['r']=statistics.median(int(r['r']) for r in a);x['us']=statistics.median(float(r['us']) for r in a)
        out.append(x)
        if mode==0 or group in ('wait','burst','t440','plateau'):print(group,mode,len(a),x['covered'],x['feasible'],x['match'],x['good'],round(x['goal'],5),round(x['delta'],5),x['r'],x['us'])
    report(out,HERE/dest)
if __name__=='__main__':
    t=time.process_time();inp=fixture()
    code=(HERE/'whole.cpp').read_text().split('int main(){')[0]+(HERE/'break_check.cpp').read_text()
    p=WORK/'break_check.cpp';p.write_text(code)
    exe=p.with_suffix('.exe')
    run(['g++','-O3','-std=gnu++23','-I',str(HERE),str(p),'-o',str(exe)],subprocess.DEVNULL,{},'cc',13)
    with inp.open('rb') as f:s,out,err=run([exe],f,{},'p29',12)
    raw=WORK/'breaks.csv';raw.write_bytes(out)
    data=read(raw)
    assert sum(r['mode']=='0' for r in data)==2497
    print(err.decode(),s,'budget',cost(),'controller',time.process_time()-t)
    summarize(data)
