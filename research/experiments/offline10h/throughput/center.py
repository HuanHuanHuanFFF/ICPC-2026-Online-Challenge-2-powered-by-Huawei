"""Witness or upper-bound the first-step cost of two-layer record transitions."""
from labfast import *
from verify_mosaic import split,info,cmp
def group_data(group):
    keep={(x['case'],int(x['index'])) for x in read(WORK/'layers.csv') if x['group']==group and x['two']=='1' and x['one']=='0'}
    pairs={}
    with (WORK/'breaks.in').open() as f:
        for line in f:
            c,n,z=line.split();n=int(n)
            for i in range(int(z)):
                s,y,flag,*x=next(f).split()
                key=(c,int(y))
                if s==group and key in keep:
                    pairs[key]=(list(map(int,x[:n])),list(map(int,x[n:])))
    assert set(pairs)==keep and len(pairs)==(15 if group=='wait' else 311)
    inp=WORK/('center-'+group+'.in')
    with inp.open('w') as f:
        for (c,y),(p,q) in pairs.items():print(c,len(p),1,group,y,0,*p,*q,file=f)
    return inp,pairs
def main(group):
    t0=time.process_time()
    inp,records=group_data(group)
    pre=(HERE/'whole.cpp').read_text().split('int main(){')[0]+(HERE/'break_check.cpp').read_text().split('void tiny(){')[0]
    pre+=(HERE/'twolayer.cpp').read_text().split('void tiny(){')[0]
    src=pre+(HERE/'center.cpp').read_text()
    p=WORK/'center.cpp';exe=p.with_suffix('.exe')
    if not p.exists() or p.read_text()!=src or not exe.exists():
        p.write_text(src)
        run(['g++','-O3','-std=gnu++23','-I',str(HERE),str(p),'-o',str(exe)],subprocess.DEVNULL,{},'cc',12)
    with inp.open('rb') as f:st,out,err=run([exe],f,{},'p33',12 if group=='wait' else 35)
    print(st,err.splitlines()[0],cost())
    (WORK/('center-'+group+'.txt')).write_bytes(err)
    file=WORK/('center-'+group+'.csv');file.write_bytes(out);rows=read(file)
    assert len(rows)==len(records)
    mids={}
    for line in err.decode().splitlines()[1:]:
        c,i,*v=line.split();mids[c,int(i)]=list(map(int,v))
    previous=None;examples=[]
    for r in rows:
        c=r['case'];k=(c,int(r['index']));p0,q=records[k]
        assert (k in mids)==(r['restored']=='1')
        if k not in mids or r['valid']!='1':continue
        if c!=previous:
            limit,score=info(OLD/'cases'/(c+'.in'));previous=c
        u=mids[k];a=score(p0);b=score(q);d=score(u)
        assert cmp(b,a,limit)[0]>0
        assert int(r['den'])==500000*limit*a[0]
        assert int(r['gap'])==limit*(500000*(d[0]-a[0])-a[0]*(d[1]-a[1]))-500000*a[0]*(d[2]-a[2])
        r['direction']=cmp(d,a,limit)[0];r['vs_goal']=cmp(d,b,limit)[0]
        left=split(p0,u)[0];right=split(u,q)[0]
        if group=='wait':
            r['input_sha']=sha(OLD/'cases'/(c+'.in'))
            examples.append(' '.join(map(str,[c,k[1],len(p0),*p0,*u,*q])))
        r['left']=' '.join(','.join(map(str,t)) for t in left)
        r['right']=' '.join(','.join(map(str,t)) for t in right)
    report(rows,HERE/('center-'+group+'.csv'))
    if examples:(HERE/'center-wait.txt').write_text('\n'.join(examples)+'\n',encoding='ascii',newline='\n')
    print('group',group,'strictly negative',sum(int(x['gap'])<0 for x in rows),'rises',sum(x.get('direction')==1 for x in rows),'orders',len(mids))
    for col in ['states','branches','us','change']:
        v=[float(x[col]) for x in rows]
        print(col,statistics.median(v),max(v),sum(v))
    print('controller',time.process_time()-t0)
if __name__=='__main__':main(sys.argv[1] if len(sys.argv)>1 else 'wait')
