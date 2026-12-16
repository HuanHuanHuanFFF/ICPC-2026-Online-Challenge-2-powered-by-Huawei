"""Compare one and two layers to genuine consecutive incumbent transitions."""
from breaks import fixture
from labfast import *
from collections import Counter
def summary(rows):
    totals=[]
    for group in ['wait','burst']:
        a=[x for x in rows if x['group']==group]
        for k in ['all','one','two','both','blocked','longdec','extra']:
            r=[x for x in a if k=='all'
               or k=='longdec' and int(x['dec'])>4
               or k=='blocked' and int(x['dec'])<=4 and x['two']=='0'
               or k=='both' and x['budget']=='1'
               or k=='extra' and x['one']=='0' and x['budget']=='1'
               or k in ('one','two') and x[k]=='1']
            if not r:continue
            aid=[float(x['delta']) for x in r if x['budget']=='1']
            out=dict(group=group,set=k,n=len(r),goal=sum(float(x['goal']) for x in r),
                dec=statistics.median(int(x['dec']) for x in r),width=statistics.median(int(x['largest']) for x in r),
                distinct=statistics.median(int(x['r']) for x in r),
                median_us=statistics.median(float(x['us']) for x in r),max_us=max(float(x['us']) for x in r),
                states=max(int(x['expanded']) for x in r),improve=sum(x>0 for x in aid),
                median_witness_delta=(statistics.median(aid) if aid else None))
            print(out);totals.append(out)
    report(totals,HERE/'layers.csv')
if __name__=='__main__':
    t0=time.process_time()
    pre=(HERE/'whole.cpp').read_text().split('int main(){')[0]+(HERE/'break_check.cpp').read_text().split('void tiny(){')[0]
    p=WORK/'layers.cpp';exe=p.with_suffix('.exe')
    p.write_text(pre+(HERE/'twolayer.cpp').read_text())
    run(['g++','-O3','-std=gnu++23','-I',str(HERE),str(p),'-o',str(exe)],subprocess.DEVNULL,{},'cc',11)
    inp=fixture()
    with inp.open('rb') as fp:st,out,err=run([exe],fp,{},'p32',14)
    raw=WORK/'layers.csv';raw.write_bytes(out)
    rows=read(raw);assert len(rows)==1665
    (WORK/'layers-mid.txt').write_bytes(err)
    print(st,err.splitlines()[0],cost(),time.process_time()-t0)
    assert sum(x['two']=='1' and x['one']=='0' for x in rows)==len(err.splitlines())-1
    summary(rows)
