"""Independent valuation of the K7 short-inversion neighborhood at archived development endpoints."""
from labfast import *
from whole import prepare
from verify_positive import info,cmp
def main():
    start=time.process_time();p,_=prepare();data={}
    with p.open() as f:
        for line in f:
            c,n=line.split();n=int(n)
            for _ in range(3):
                t,*x=next(f).split();data[c,t]=list(map(int,x))
    for line in (HERE.parent.parent/'offline5h/findings/reference/frontier.jsonl').read_text().splitlines():
        r=json.loads(line);c=r['case']
        assert (c,'short') in data and sha(OLD/'cases'/(c+'.in'))==r['input_sha']
        data[c,'H5']=r['order']
    folder=HERE.parent/'corridor/data'
    extra={(k,r['case']):r for k in ['c39','c48','c50'] for r in read(folder/(k+'-verified.csv'))}
    for r in read(folder/'frontier-index.csv'):
        c=r['case'];source=r['origin']
        if source=='H5':v=data[c,'H5']
        else:
            q=extra[source,c];assert q['input_sha']==r['input_sha'] and abs(float(q['score'])-float(r['score']))<1e-9
            v=list(map(int,q['order'].split()))
        data[c,'fusion']=v
    assert len(data)==320
    inp=WORK/'end-near.in';stages=['warm','short','long','H5','fusion']
    with inp.open('w') as f:
        for (c,t),p in sorted(data.items()):
            print(c,stages.index(t),len(p),*p,*p,file=f)
    exe=WORK/'near.exe'
    with inp.open('rb') as f:st,out,err=run([exe],f,{},'p39',8)
    print(st,err.decode(),cost())
    (WORK/'end-near.txt').write_bytes(out);rows=[];orders=[];prev=None
    for line in out.decode().splitlines():
        c,i,cover,legal,positive,us,delta,_,*s=line.split()
        if c!=prev:
            limit,score=info(OLD/'cases'/(c+'.in'));prev=c
        t=stages[int(i)];p=data[c,t];v=list(map(int,s));before=score(p)
        if legal=='1':
            after=score(v);direction=cmp(after,before,limit)[0]
            assert (direction==1)==(float(delta)>0)
            if direction==1:
                orders.append(' '.join(map(str,[c,t,*v])))
        else:direction=-1
        rows.append(dict(case=c,stage=t,legal=legal,positive=positive,us=us,delta=delta,direction=direction))
    assert len(rows)==320
    report(rows,HERE/'end-near.csv')
    (HERE/'end-near-orders.txt').write_text('\n'.join(orders)+'\n',encoding='ascii',newline='\n')
    for t in stages:
        s=[r for r in rows if r['stage']==t]
        print(t,len(s),sum(int(r['legal']) for r in s),sum(r['direction']==1 for r in s),
            sum(int(r['positive']) for r in s),sum(float(r['delta']) for r in s if r['direction']==1),
            statistics.median(float(r['us']) for r in s))
    print('controller',time.process_time()-start)
if __name__=='__main__':main()
