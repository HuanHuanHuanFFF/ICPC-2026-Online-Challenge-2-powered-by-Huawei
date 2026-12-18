from pathlib import Path
p=Path('src')
v=(p/'cycle_quotient.inc').read_text().replace('namespace CycleQuotient {','namespace ShadowQuotient {')
z=v.index('bool build(');j=v.index('bool run(',z)
v=v[:z]+(p/'quotient_fast.inc').read_text()+v[j:]
v=v.replace('U need[K],who[K];','U need[K],who[K],conflict[K],ban;')
r=''' for(int x=0;x<nr;++x)for(int y:edges[x])if(part[x]!=part[y])q.need[part[x]]|=U(1)<<part[y];'''
assert v.count(r)==1
v=v.replace(r,r+r'''
 for(int x=1;x<=n;++x){
    int k=q.ids[x];if(k>=0&&(r[x]<V[x].l||r[x]>V[x].r))q.ban|=U(1)<<k;
    for(int y:V[x].suc){
       int l=q.ids[y];
       if(k>=0&&l<0&&r[x]>p[y])q.ban|=U(1)<<k;
       if(l>=0&&k<0&&p[x]>r[y])q.ban|=U(1)<<l;
       if(k>=0&&l>=0&&r[x]>r[y]){
          if(k==l)q.ban|=U(1)<<k;
          else q.conflict[k]|=U(1)<<l,q.conflict[l]|=U(1)<<k;
       }
    }
 }
''')
v=v.replace('if(q.need[i]>>j&1)q.need[i]|=q.need[j];','if(q.need[i]>>j&1)q.need[i]|=q.need[j];\n for(int i=0;i<m;++i)if((q.need[i]&q.ban)||(q.need[i]&q.conflict[i]))q.ban|=U(1)<<i;')
v=v.replace('a.c>B||b.c>B','a.c>B')
v=v.replace('onlyOld?a.value():max(a.value(),b.value())','a.value()')
v=v.replace('if(!(d.need[k]&out))rec','if(!(d.ban&bit)&&!(d.conflict[k]&in)&&!(d.need[k]&out))rec')
(p/'shadow_quotient.inc').write_text(v)
a=(p/'CycleWeirFlex-live.cpp').read_text()
i=a.index('void chained(double end){');a=a[:i]+v+(p/'shadow_swaps.inc').read_text()+a[i:]
r=' Flux::capture(progress);if(Flux::rounds&&progress>=Flux::late){'
assert a.count(r)==1
a=a.replace(r,r'''
 static bool donor=false;
 if(!donor&&progress>.57&&end-now>.24&&n>=50){
    donor=true;Plan q;
    if(ShadowSwaps::run(q,best,min(now+.052,end-.093))&&q.value()>bestVal+1.e-13){
       cur=q;retain();reset();for(int j=0;j<=n;++j)oldW[cur.a[j]]=W[cur.a[j]][cur.a[j+1]];
    }
    now=cpu();if(now>=end)return;progress=(now-start)/(end-start);
 }
'''+r)
stat=r'''
fprintf(stderr,"SHADOW calls %d seen %d individuallyLegal %d individuallyBad %d donors %d over %d badGeometry %d take %d reused %d peak %.8f cpu %.8f\n",ShadowSwaps::calls,ShadowSwaps::scanned,ShadowSwaps::legal,ShadowSwaps::invalid,ShadowSwaps::profiles,ShadowSwaps::over,ShadowSwaps::geometries,ShadowSwaps::taken,ShadowSwaps::reused,ShadowSwaps::peak,ShadowSwaps::paid);
'''
a=a.replace('#ifdef TRACE_CWEIR','#ifdef TRACE_CWEIR'+stat)
(p/'ShadowSwaps-live.cpp').write_text(a)
b=a.split('int main(){',1)[0]+r'''
int main(){read();Plan a,b,q;for(int i=1;i<=n;++i)a.a[i]=Input::read();for(int i=1;i<=n;++i)b.a[i]=Input::read();
 int mode=Input::read();a.assess();b.assess();cur=a;reset();
 const bool ok=mode?ShadowSwaps::run(q,a,cpu()+.16):ShadowQuotient::run(q,a,b,cpu()+.2,true);
 if(!ok)q=a;
'''+stat+r'''
 fprintf(stderr,"SHADOWEXACT groups %d full %d profiles %d natural %d\n",ShadowQuotient::parts,ShadowQuotient::full,ShadowQuotient::profiles,ok);
 for(int i=1;i<=n;++i)printf("%d%c",q.a[i]," \n"[i==n]);
}
'''
(p/'ShadowSwaps-replay.cpp').write_text(b)
