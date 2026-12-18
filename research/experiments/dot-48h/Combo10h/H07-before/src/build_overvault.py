from pathlib import Path
p=Path('src')
a=p.joinpath('cycle_quotient.inc').read_text()
x=a.index('bool build(');y=a.index('bool run(',x)
q=a[:x]+p.joinpath('quotient_fast.inc').read_text()+a[y:]
assert q.count('a.c>B||b.c>B')==1
q=q.replace('a.c>B||b.c>B','a.c>B')
assert q.count('onlyOld?a.value()')==2
q=q.replace('onlyOld?a.value()','(onlyOld||b.c>B)?a.value()')
s=p.joinpath('CycleWeirFlex-live.cpp').read_text()
x=s.index('void chained(double end){')
s=s[:x]+q+p.joinpath('overvault.inc').read_text()+s[x:]
a=' Flux::capture(progress);if(Flux::rounds&&progress>=Flux::late){'
assert s.count(a)==1
s=s.replace(a,r''' static int ov=0;
 if((ov==0?progress>.265:ov==1&&progress>.585)&&end-now>.29&&n>=34){
    ++ov;Plan q;
    if(Overvault::tryStage(q,best,cheap,min(end-.12,now+(.075+ov*.007)))&&q.value()>bestVal+1.e-13){
#ifndef OVAULT_HOLD
       cur=q;retain();reset();for(int j=0;j<=n;++j)oldW[cur.a[j]]=W[cur.a[j]][cur.a[j+1]];
#endif
    }
    now=cpu();if(now>=end)return;progress=(now-start)/(end-start);
 }
 Flux::capture(progress);if(Flux::rounds&&progress>=Flux::late){''')
stat=r'''
fprintf(stderr,"OVAULT stage %d walks %d generated %d over %d maxOver %.8f quotient %d overAdopt %d promoted %d drop %d thrift %d standalone %d peak %.8f cpu %.8f\n",Overvault::stages,Overvault::walks,Overvault::generated,Overvault::overs,Overvault::overrun,Overvault::quotients,Overvault::overAdopt,Overvault::promoted,Overvault::geometryDrop,Overvault::splitRoots,Overvault::takeovers,Overvault::peak,Overvault::elapsed);
'''
s=s.replace('#ifdef TRACE_CWEIR','#ifdef TRACE_CWEIR'+stat)
p.joinpath('Overvault-live.cpp').write_text(s)
r=s.split('int main(){',1)[0]
r+=r'''
int main(){
 read();Plan a,t,z;for(int i=1;i<=n;++i)a.a[i]=Input::read();
 for(int i=1;i<=n;++i)t.a[i]=Input::read();
 const int mode=Input::read();
 a.assess();t.assess();
 if(!Overvault::geometry(a)||!Overvault::geometry(t))return 19;
 cur=a;reset();lists(Q+n*85000.);for(int i=0;i<65536;++i)logt[i]=log((i+.5)/65536.);
 bool j=mode?Overvault::tryStage(z,a,a,cpu()+.185):CycleQuotient::run(z,a,t,cpu()+.2,true);
 if(!j)z=a;
'''+stat+r'''
 for(int i=1;i<=n;++i)printf("%d%c",z.a[i]," \n"[i==n]);
}
'''
p.joinpath('Overvault-replay.cpp').write_text(r)
