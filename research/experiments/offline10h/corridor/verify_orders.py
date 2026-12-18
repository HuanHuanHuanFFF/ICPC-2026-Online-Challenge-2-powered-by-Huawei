"""Independent prefix support, input constraints and score check, plus optional official scorer calls."""
from scan import *
import json
from drive import run
def legal_path(a,b,x):
    n=len(x);rank={v:i for i,v in enumerate(b)}
    bitmap=(1<<n)-1
    prefix=ans=0
    for t,(i,j) in enumerate(zip(a,x),1):
        prefix|=1<<rank[i];ans|=1<<rank[j]
        omitted=prefix&~ans
        added=ans&~prefix
        if omitted:
            assert omitted.bit_count()==added.bit_count()
            assert omitted.bit_count()<=(prefix>>t).bit_count()
            assert (prefix&ans).bit_length()<=(omitted&-omitted).bit_length()-1
            beyond=bitmap&~(prefix|ans)
            if beyond:assert added.bit_length()<=(beyond&-beyond).bit_length()-1
    assert ans==bitmap
def verify(full):
    path=out/'wider.csv'
    rows={(r['case'],r['mode'],r['rev']):r for r in read(path)}
    orders={}
    for line in path.with_suffix('.csv.orders').read_text().splitlines():
        c,m,r,*p=line.split();orders[c,m,r]=[int(x)-1 for x in p]
    assert len(rows)==len(orders)==616 and set(rows)==set(orders)
    oldpath=None;winners={}
    for line in (out/'donors.txt').read_text().splitlines():
        c,m,idx,blob,*data=line.split()
        f=(here/blob).resolve()
        if oldpath!=f:z=bench.parse(f);oldpath=f
        n=z.n
        assert len(data)==2+2*n
        a=[int(j)-1 for j in data[1:n+1]]
        b=[int(j)-1 for j in data[n+2:]]
        for p,k in [(a,0),(b,n+1)]:assert abs(float(data[k])-bench.score(z,p)['score'])<1.e-8
        for direction in ['0','1']:
            key=c,m,direction;r=rows[key];x=orders[key]
            legal_path(a,b,x)
            val=bench.score(z,x)
            assert val['status']=='ok' and val['cost']==int(r['cost']) and abs(val['score']-float(r['score']))<1.e-8
            gain=float(r['gain']);winner=winners.get((c,m))
            if gain>1.e-8 and (winner is None or gain>winner[0]):winners[c,m]=(gain,x,r,f)
            a,b=b,a
    print('archive and path checks',len(orders),'strict parent wins',len(winners),flush=True)
    if not full:return
    exe=out/'official.exe'
    src=root/'build/cf2291/files/local_scorer.cpp'
    assert sha(src.read_bytes())=='b667d71cbbe894311f16f688139922a632a0dd3aace1f9dc83758a8df46cd22e'
    assert not run(['g++','-O2','-std=c++17',str(src),'-o',str(exe)],40)
    logs=[];folder=out/'checked';folder.mkdir(exist_ok=True)
    for (c,m),(gain,x,r,f) in sorted(winners.items()):
        seq=folder/(c+'-'+m+'.out')
        seq.write_text(' '.join(str(i+1) for i in x)+'\n',encoding='ascii')
        log=seq.with_suffix('.log')
        assert not run([str(exe),str(f),str(seq)],15,dest=log)
        values=dict(a.split(': ',1) for a in log.read_text().splitlines())
        assert values['valid']=='yes' and abs(float(values['points'])-float(r['score']))<2.e-9
        logs.append(dict(case=c,mode=m,rev=r['rev'],input_sha=sha(f.read_bytes()),cost=r['cost'],score=r['score'],official=values['points'],gain=r['gain'],order=' '.join(str(i+1) for i in x)))
    save(out/'checked.csv',logs)
if __name__=='__main__':verify('--official' in sys.argv)
