namespace FirstPair {
ll count=0,intent=0,changes=0,scans[3]{},timing[3]{},saves=0;
double ref(Move a,int next){
 auto random=seed;
 int old=arcHistory;
 double t0=Ledger::toll[0],t1=Ledger::toll[1];
 Ledger::Book mark;
 int* p=cur.a;
 auto cut=[](Ledger::Book& m,int i){m.mark(W[cur.a[i]][cur.a[i+1]],-Ledger::S);};
 cut(mark,a.a);cut(mark,a.b);cut(mark,a.d);if(a.c!=a.b)cut(mark,a.c);
 a.apply();
 auto refresh=[](int i){oldW[cur.a[i]]=W[cur.a[i]][cur.a[i+1]];};
 refresh(a.a);refresh(a.d);refresh(a.a+a.d-a.b);refresh(a.a+a.d-a.c);
 Repair f{};f.pivot=next;f.coeff=cur.g*invB;
 pairtest=true;Ledger::now=1;
 if(!RESTORE_CHARGE)Ledger::toll[0]=0.;
 Ledger::toll[1]=0.;
 f.scan();
 pairtest=false;Ledger::now=0;Ledger::toll[0]=t0;Ledger::toll[1]=t1;
 mark.undo();arcHistory=old;seed=random;
 Move back{a.a,a.a+a.d-a.c,a.a+a.d-a.b,a.d};back.eval();back.apply();
 refresh(a.a);refresh(a.b);refresh(a.c);refresh(a.d);
 return max(0.,f.highest);
}
void verify(Plan& p,uint64_t key,int history){
 if(key!=seed||history!=arcHistory||Ledger::now||memcmp(p.a,cur.a,(n+2)*sizeof(int))||p.c!=cur.c||p.g!=cur.g||p.e!=cur.e)abort();
 if(count%7)return;
 for(int i=0;i<=n;i++){
  int x=cur.a[i],y=cur.a[i+1];
  if(oldW[x]!=W[x][y]||W[x][y]<-Ledger::S/2)abort();
  if(!i)continue;
  if(ix[x]!=i||po[i]-po[i-1]!=V[x].o||pp[i]-pp[i-1]!=V[x].p||sl[i]!=i-V[x].l||sr[i]!=V[x].r-i)abort();
  int l=V[x].l,r=V[x].r;
  for(int y:V[x].pre)l=max(l,ix[y]+1);
  for(int y:V[x].suc)r=min(r,ix[y]-1);
  if((leftEnd[x]&&l!=leftEnd[x])||(rightEnd[x]&&r!=rightEnd[x]))abort();
 }
}
bool compare(Repair& r){
 ++intent;
 if(r.second< -1.e10)return false;
 Move a=r.move,b=r.backup;a.eval();b.eval();
 double x=now(a),y=now(b);
 if(x>=y)return false;
 ++count;
 Plan before=cur;auto key=seed;int hist=arcHistory;
 double xx[2],yy[2];ll work[3];bool actual=false;
 ll stamp=scanned;
 for(int j=0;j<3;j++){
  int mode=(j+count%3)%3;
  scanned=stamp;
  auto t=std::chrono::steady_clock::now();
  if(!mode){
   xx[0]=ref(a,r.next);
   yy[0]=ref(b,r.alternate);
  }else if(mode==1){
   xx[1]=quote(a,r.next,1.e100);
   yy[1]=quote(b,r.alternate,1.e100);
  }else actual=win(r);
  timing[mode]+=std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now()-t).count();
  work[mode]=scanned-stamp;scans[mode]+=work[mode];
  verify(before,key,hist);
 }
 if(xx[0]!=xx[1]||yy[0]!=yy[1]||work[0]!=work[1]||work[2]>work[1]||actual!=(y+yy[0]>x+xx[0]+1.e-7))abort();
 scanned=stamp+work[2];
 changes+=actual;saves+=work[2]<work[1];
 return actual;
}
void finish(){
 printf("%lld %lld %lld %lld %lld %lld %lld %lld %lld %lld %lld %lld\n",intent,count,changes,saves,scans[0],scans[1],scans[2],timing[0],timing[1],timing[2],steps,chains);
}
}
