from pathlib import Path
p=Path('src')
a=p.joinpath('OrbitSplinter-live.cpp').read_text()
s=a.index('namespace CycleQuotient {')
a=a[:s]+p.joinpath('orbit_escrow.inc').read_text()+a[s:]
old='''    if(j<2&&cpu()+.0045<end&&OrbitSplinter::run(q,a,arc[i].p,min(end,cpu()+.016),false)&&q.value()>best+1.e-13){
       best=q.value();out=q;
    }'''
assert a.count(old)==1
a=a.replace(old,'''    if(j<2&&cpu()+.0045<end&&OrbitEscrow::seek(q,a,arc[i].p,min(end,cpu()+.025))&&q.value()>best+1.e-13){
       best=q.value();out=q;
    }''')
stat=r'''
fprintf(stderr,"ORBITESCROW trials %d cuts %d kept %d pairs %d checked %d won %d joint %d refunded %d exactBudget %d complete %d cpu %.8f peak %.8f\n",OrbitEscrow::trials,OrbitEscrow::cuts,OrbitEscrow::kept,OrbitEscrow::pairs,OrbitEscrow::legal,OrbitEscrow::win,OrbitEscrow::pairWin,OrbitEscrow::payments,OrbitEscrow::hardWin,OrbitEscrow::fully,OrbitEscrow::pay,OrbitEscrow::peak);
'''
a=a.replace('#ifdef TRACE_CWEIR','#ifdef TRACE_CWEIR'+stat)
p.joinpath('OrbitEscrow-live.cpp').write_text(a)
b=a.split('int main(){',1)[0]+r'''
int main(){read();Plan a,b,q;
 for(int i=1;i<=n;++i)a.a[i]=Input::read();
 for(int i=1;i<=n;++i)b.a[i]=Input::read();const int mode=Input::read();
 a.assess();b.assess();
 const bool k=OrbitEscrow::seek(q,a,b,cpu()+.65,mode==0);
 if(!k)q=(b.c<=B&&b.value()>a.value())?b:a;
'''+stat+r'''
 for(int i=1;i<=n;++i)printf("%d%c",q.a[i]," \n"[i==n]);
}
'''
p.joinpath('OrbitEscrow-replay.cpp').write_text(b)
