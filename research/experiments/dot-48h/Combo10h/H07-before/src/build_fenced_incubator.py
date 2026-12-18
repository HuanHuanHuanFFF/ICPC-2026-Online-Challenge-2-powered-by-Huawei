from pathlib import Path
p=Path('src')
a=(p/'IncubatorTrace-live.cpp').read_text()
a=a.replace('int tried,early,entered,loser,finished,won,keptShape,swapAt1,swapAt2,external;','int tried,early,entered,loser,finished,won,keptShape,swapAt1,swapAt2,external,fenced,fenceFinished,fenceHeld;')
s=''' bool holds=false;
 double value=-1.e90;
 ~Saved(){if(holds&&value>bestVal){best=champion;bestVal=value;}}'''
assert a.count(s)==1
a=a.replace(s,r''' bool holds=false,clipped=false;
 int origL[N],origR[N];
 double value=-1.e90;
 void open(){
    if(!clipped)return;
    bitset<N> now;for(int i=1;i<=chosenCut;++i)now.set(cur.a[i]);fenceHeld+=now==planned;
    for(int x=1;x<=n;++x)V[x].l=origL[x],V[x].r=origR[x];
    clipped=false;++fenceFinished;reset();for(int i=0;i<=n;++i)oldW[cur.a[i]]=W[cur.a[i]][cur.a[i+1]];
 }
 ~Saved(){open();if(holds&&value>bestVal){best=champion;bestVal=value;}}''')
q='''    reset();for(int i=0;i<=n;++i)oldW[cur.a[i]]=W[cur.a[i]][cur.a[i+1]];
 }
 void leave(){
    if(!holds)return;'''
assert a.count(q)==1
a=a.replace(q,r'''
#ifndef INCUBATOR_NO_FENCE
    bitset<N> current;for(int i=1;i<=chosenCut;++i)current.set(cur.a[i]);
    if(chosenCut&&current==planned&&originalDistance){
       for(int x=1;x<=n;++x){
          origL[x]=V[x].l;origR[x]=V[x].r;
          if(planned[x])V[x].r=min(V[x].r,chosenCut);else V[x].l=max(V[x].l,chosenCut+1);
       }
       ++fenced;clipped=true;
    }
#endif
    reset();for(int i=0;i<=n;++i)oldW[cur.a[i]]=W[cur.a[i]][cur.a[i+1]];
 }
 void leave(){
    if(!holds)return;
    open();''')
s='if(lane==1&&progress>.335){lane=2;parked.leave();}'
a=a.replace(s,'if(lane==1&&progress>.218)parked.open();\n'+s)
stats=r'''
fprintf(stderr,"INCUBATORFENCE set %d cleared %d heldExactly %d\n",Incubator::fenced,Incubator::fenceFinished,Incubator::fenceHeld);
'''
a=a.replace('#ifdef TRACE_CWEIR','#ifdef TRACE_CWEIR'+stats)
(p/'FencedIncubator-live.cpp').write_text(a)
