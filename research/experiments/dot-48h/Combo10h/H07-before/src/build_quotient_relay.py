from pathlib import Path
p=Path('src')
a=(p/'QuotientSolo-live.cpp').read_text()
x=a.index('namespace QuotientRack {')
a=a[:x]+(p/'quotient_relay.inc').read_text()+a[x:]
i=a.index(' if(best<=v+1.e-13)return false;')
a=a[:i]+r'''
 if(near.size()>=2&&cpu()+.011<end){
    const int j=near[0].second,h=near[1].second;
    const Plan A=arc[j].p,B=arc[h].p;Plan q;
    int mode=0;
#ifdef RELAY_BEST_ONLY
    mode=2;
#endif
    if(QuotientRelay::run(q,A,B,a,end,mode)&&q.value()>best+1.e-13){best=q.value();out=q;}
 }
'''+a[i:]
stat=r'''
fprintf(stderr,"QUOTIENTRELAY calls %d quotient %d visit %d complete %d pockets %d relays %d wins %d fromLower %d solo %d peak %.8f cpu %.8f\n",QuotientRelay::calls,QuotientRelay::groupsFound,QuotientRelay::visited,QuotientRelay::finished,QuotientRelay::pockets,QuotientRelay::relays,QuotientRelay::crossWins,QuotientRelay::fromLower,QuotientRelay::levels,QuotientRelay::gain,QuotientRelay::spent);
'''
a=a.replace('#ifdef TRACE_CWEIR','#ifdef TRACE_CWEIR'+stat)
(p/'QuotientRelay-live.cpp').write_text(a)
b=a.split('int main(){',1)[0]+r'''
int main(){read();Plan a,b,c,q;
 for(int i=1;i<=n;++i)a.a[i]=Input::read();for(int i=1;i<=n;++i)b.a[i]=Input::read();for(int i=1;i<=n;++i)c.a[i]=Input::read();
 const int mode=Input::read();a.assess();b.assess();c.assess();
 bool ok=QuotientRelay::run(q,a,b,c,cpu()+.8,mode,mode==3);
 if(!ok)q=a.value()>b.value()?a:b;if(!ok&&c.value()>q.value())q=c;
'''+stat+r'''
 for(int i=1;i<=n;++i)printf("%d%c",q.a[i]," \n"[i==n]);
}
'''
(p/'QuotientRelay-replay.cpp').write_text(b)
