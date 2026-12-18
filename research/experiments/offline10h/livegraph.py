"""Compute how much score can be recovered by stitching observed prefixes."""
from lab import *
import living,argparse
DIR=WORK/'livegraph';DIR.mkdir(exist_ok=True)
def buildit():
    f=HERE/'livegraph.cpp'
    compile_cpp('livegraph',f.read_text(),('livegraph',sha(f)),flags=['-O3','-std=gnu++23','-march=native'])
def execute_graph(c,z,sets):
    file=DIR/(c+'.bin')
    with file.open('wb') as f:
        np.array([z.n,z.Q,len(sets)],'<i4').tofile(f)
        np.array([z.L*z.p.sum()+z.o@z.q,z.B],'<i8').tofile(f)
        for x in [z.o,z.p,z.s,z.r]:np.asarray(x,'<i4').tofile(f)
        for order,d in sets:
            np.array([len(order),d],'<i4').tofile(f)
            np.ascontiguousarray(order.T,dtype='<u2').tofile(f)
    st,out,err=invoke([BIN/'livegraph.exe'],file,timeout=160)
    if st['exit']:raise ValueError((st,err))
    data=[]
    for (a,d),line in zip(sets,out.decode().splitlines(),strict=True):
        t=line.split();h=list(map(int,t[:-1]));order=h[7:]
        g=bench.score(z,[v-1 for v in order]);assert g['status'] in ('ok','budget')
        assert h[4]==g['cost'] and h[5]==round(g['quality']*1000)-z.Q and h[6]==round(g['E']*1000)
        data.append(dict(n=len(a),sets=h[0],links=h[1],ops=h[2],ends=h[3],C=h[4],G=h[5],E=h[6],ns=int(float(t[-1])*1e9),denom=int(d),score=float(g['score']),status=g['status'],order=order))
    return data,st
def runone(f):
    dest=DIR/f.name;ex=exe_info('livegraph')['exe_sha']
    if dest.exists():
        v=json.loads(dest.read_text());assert v['exe']==ex and v['src']==sha(f);return v
    j,a,b,times=living.load(f)
    c=j['case'];z,h=run.readcase(c)
    root=np.array(j['order'],np.uint16)
    old=bench.score(z,root.astype(int)-1)
    assert abs(old['score']-j['score'])<1e-8
    den=round(old['quality']*1000)
    cur=b[b['best']==0]['a'];peak=b[b['best']==1]['a']
    options=[('peaks',peak),('tail64',cur[-64:]),('tail256',cur[-256:]),('tail1024',cur[-1024:]),('all',cur),('mix',b['a'])]
    s=[(np.vstack([v,root]),den) for _,v in options]
    out,t=execute_graph(c,z,s)
    for r,(name,v) in zip(out,options):
        r.update(case=c,root=old['score'],label=name,delta=r['score']-old['score'])
        p=np.argsort(root)[np.asarray(r['order'])-1]
        r['new']=int(np.sum(np.diff(p)!=1))
    v=dict(case=c,src=sha(f),exe=ex,records=out,run=t)
    dump(dest,v)
    return v
def main():
    arg=argparse.ArgumentParser();arg.add_argument('--make',action='store_true');arg.add_argument('--dev',default='0,1');arg.add_argument('--count',type=int,default=16)
    opt=arg.parse_args()
    if opt.make:buildit()
    arr=[];tm=[]
    for d in opt.dev.split(','):
        for f in sorted(living.DIR.glob('dev'+d+'*.json'))[:opt.count]:
            if memory()<2450:break
            j=runone(f);arr+=j['records']
            print(j['case'],round(j['run']['cpu'],3),j['run']['peak_ws'],[round(r['delta'],6) for r in j['records']],flush=True)
            tm.append(dict(case=j['case'],**j['run']))
    if not arr:return
    write(HERE/'evidence'/'livegraph.csv',[{k:v for k,v in r.items() if k!='order'} for r in arr])
    write(HERE/'evidence'/'livegraph-time.csv',tm)
    for name in sorted(set(r['label'] for r in arr)):
        q=[r for r in arr if r['label']==name]
        print(name,len(q),sum(x['delta']>1.e-9 for x in q),round(statistics.mean(x['delta'] for x in q),6),round(statistics.mean(x['ns'] for x in q)/1e6,3))
if __name__=='__main__':main()
