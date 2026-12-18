"""Separate near-budget complement from the one-sided overspending donor control."""
from pathlib import Path
p=Path('src')
a=(p/'Overvault-live.cpp').read_text()
needle='int dist(const Plan&a,const Plan&b){int d=0;for(int i=1;i<=n;++i)d+=a.a[i]!=b.a[i];return d;}'
assert a.count(needle)==1
a=a.replace(needle,needle+r'''
int cheapSearch,cheapFound,comboFromCheap,quotaNear,peakDepth;
ll markRefund;
Plan deplete(const Plan&a,double end){
 Plan q=a;cur=a;reset();
 while(cpu()<end){
    for(int i=0;i<256;++i){
       Move v;if(!suggest(v,pick(12))||!v.ok())continue;v.eval();
       if(v.dc>0||(!v.dc&&v.dx.g-max(1,cur.g)*.000002*v.dx.e<-500.))continue;
       v.apply();++cheapSearch;
       if(cur.c<q.c||(cur.c==q.c&&cur.value()>q.value()))q=cur;
    }
 }
 if(q.c<a.c)++cheapFound,markRefund=max(markRefund,a.c-q.c);
 return q;
}
''')
a=a.replace('bool tryStage(Plan& out,const Plan&a,const Plan&thrift,double end){','bool tryStage(Plan& out,const Plan&a,const Plan&bank,double end){')
s='Plan restore=cur;const auto preserve=seed;cur=a;reset();++stages;'
assert a.count(s)==1
a=a.replace(s,r'''
 Plan restore=cur;const auto preserve=seed;cur=a;reset();++stages;
 Plan gentle=deplete(a,min(end-.014,start+.015));gentle.assess();
 if(gentle.c>B||!geometry(gentle))gentle=a;
 Plan thrift=(bank.c<=B&&bank.c<gentle.c&&geometry(bank))?bank:gentle;
 cur=a;reset();
''')
a=a.replace('roof=B+B/9+1;','roof=B+clamp((B-thrift.c)/2,B/640+1,B/10+1);')
a=a.replace('Plan ar[4];double v[4]={-1e60,-1e60,-1e60,-1e60};','Plan ar[5];double v[5]={-1e60,-1e60,-1e60,-1e60,-1e60};')
a=a.replace('const double until=min(end-.018,start+.06);','const double until=min(end-.020,start+.067);')
a=a.replace('const double fee[]={.19,.65,.42};','const double fee[]={.15,.53,.89};')
a=a.replace('const double ax=tilt(cur,fee[outer]);const double av=cur.value();','''const double ax=tilt(cur,fee[outer]);const double av=cur.value();
          if(cur.c>B&&cur.c-B<=(B-thrift.c)*.56&&av>v[4]+1e-13){ar[4]=cur;v[4]=av;++quotaNear;}''')
a=a.replace('''       }
    }
 }
 seed=preserve;''','''       }
       const double av=cur.value();
       if(cur.c<=B&&av>v[3]+1e-13){ar[3]=cur;v[3]=av;}
    }
 }
 seed=preserve;''')
a=a.replace('for(int j=0;j<4&&cpu()+.0045<end;++j){','for(int h=0;h<5&&cpu()+.0045<end;++h){int j=h==0?4:h-1;')
a=a.replace('const Plan& parent=k?thrift:a;','const Plan& parent=k?thrift:a;')
s='hit=true;m=q.value();keep=q;if(z.c>B)++overAdopt;'
assert a.count(s)==1
a=a.replace(s,s+'if(k){++comboFromCheap;peakDepth=max(peakDepth,dist(a,q));}')
s='#ifdef TRACE_CWEIR'
stat=r'''
fprintf(stderr,"VAULTBRIDGE costSteps %d cheap %d maxRefund %lld quotaNear %d feeCross %d maxDepth %d\n",Overvault::cheapSearch,Overvault::cheapFound,Overvault::markRefund,Overvault::quotaNear,Overvault::comboFromCheap,Overvault::peakDepth);
'''
a=a.replace(s,s+stat)
(p/'OvervaultBridge-live.cpp').write_text(a)
head=a.split('int main(){',1)[0];tail=(p/'Overvault-replay.cpp').read_text().rsplit('int main(){',1)[1]
tail=tail.replace(' for(int i=1;i<=n;++i)printf',stat+' for(int i=1;i<=n;++i)printf')
(p/'OvervaultBridge-replay.cpp').write_text(head+'int main(){'+tail)
