from phase import roots
from verify_mosaic import split,cmp,info
from labfast import *
def launch():
    pre=(HERE/'whole.cpp').read_text().split('int main(){')[0]
    p=WORK/'label.cpp';p.write_text(pre+(HERE/'label.cpp').read_text())
    run(['g++','-O3','-std=gnu++23','-I',str(HERE),str(p),'-o',str(p.with_suffix('.exe'))],subprocess.DEVNULL,{},'cc',18)
    old=[r for r in read(HERE/'phase.csv') if int(r['cert'])==0]
    order={(c,s):list(z) for c,n,items in roots() for s,t,at,z in items}
    attempts=[];acc=[]
    seeds=[(q['case'],q['stage'],int(q['qg']),int(q['risk']),int(q['fee'])) for q in old]
    for it in range(4):
        f=WORK/'label.in';refs={}
        with f.open('w') as fp:
            for case,stage,price,risk,fee in seeds:
                seq=order[case,stage]
                print(case,stage,len(seq),price,risk,fee,*seq,file=fp)
                refs[case,stage]=(price,risk,fee)
        with f.open('rb') as fp:st,out,err=run([p.with_suffix('.exe')],fp,{},'p24',30)
        print(st,cost())
        next0=[];kept=None
        for line in out.decode().splitlines():
            c,t,i,q,e,fee,up,*a=line.split()
            seq=order[c,t];anchor=refs[c,t]
            x,y,z=map(int,(q,e,fee))
            if i=='0':
                limit,exact=info(OLD/'cases'/(c+'.in'))
                winner=anchor;id0=-1;count=0;parts=[]
            candidate=list(map(int,a));moves,border=split(seq,candidate)
            actual=(x,y,z)
            lead=int(up)
            assert (limit*(500000*(x-anchor[0])-anchor[0]*(y-anchor[1]))>500000*anchor[0]*(z-anchor[2]))==bool(lead)
            if z<=limit:
                assert exact(candidate)==actual
                if cmp(actual,winner,limit)[0]>0:winner=actual;id0=int(i)
            if lead:count+=1
            acc.append((it,c,t,i,x,y,z,lead))
            if lead or actual==anchor:parts.append((it,line))
            if i=='7':
                solved=count<8 and winner==anchor
                attempts.append(dict(case=c,stage=t,round=it,H=anchor[0],E=anchor[1],fee=anchor[2],strict_leaders=count,winner=id0,proved=int(solved)))
                print(c,t,count,id0,solved)
                if not solved and id0>=0:next0.append((c,t,*winner))
                if count==8:print('OPEN',c,t)
                if solved:assert any(tuple(map(int,s.split()[3:6]))==anchor for _,s in parts)
                with (WORK/f'label-{c}-{t}-{it}.txt').open('w') as fp:
                    for _,s in parts:print(it,s,file=fp)
        assert len(acc)==8*len(attempts)
        if not next0:break
        seeds=next0
    write0=[dict(zip('round case stage rank H E cost above'.split(),a)) for a in acc]
    report(write0,HERE/'label-values.csv');report(attempts,HERE/'label-summary.csv')
    with (HERE/'label-orders.txt').open('w',encoding='ascii',newline='\n') as fp:
        for r in attempts:
            f=WORK/("label-{case}-{stage}-{round}.txt".format(**r));fp.write(f.read_text())
    print('rounds',len(attempts),'proved',sum(r['proved'] for r in attempts))
if __name__=='__main__':launch()
