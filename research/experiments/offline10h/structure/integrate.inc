bool jumped=false;
if(Port::mode&&progress<.65&&Port::spent<end*.045&&pick(1000)<42){
 double stamp=cpu();++Port::calls;
 int first=r.pivot;if(first==0||(first<n&&(rng()&1)))first++;
 Calendar::Entry a{};
 int size=Port::mode==1?1:Port::mode<=3?32:90;
 bool yes=Calendar::propose(first,1,size,2,Port::mode==2?0:.98,Port::mode==2?0:.85,0.,a);
 if(yes){
  ++Port::generated;
  double pre=a.raw+a.worst+.85*clamp(a.two-.1,0.,.95);
  if(pre>-.7&&(Port::mode!=5||a.moves>=2)){
   Ledger::now=0;
   int succ[N];
   for(int i=0;i<=n;i++)succ[a.p.a[i]]=a.p.a[i+1];
   for(int i=0;i<=n;i++)if(succ[cur.a[i]]!=cur.a[i+1])forbid(i);
   lo=0;hi=n;cur=a.p;reset();
   for(int i=0;i<=n;i++)oldW[cur.a[i]]=W[cur.a[i]][cur.a[i+1]];
   r.pivot=a.piv;
   if(a.two>.10)wait.count=1,wait.x[0]=cur.a[a.next],wait.y[0]=cur.a[a.next+1];
   kbest=cur.value();keep=cur;changed=1;retain();
   jumped=true;++Port::used;Port::multi+=a.moves>=2;
  }
 }
 Port::spent+=cpu()-stamp;
}
