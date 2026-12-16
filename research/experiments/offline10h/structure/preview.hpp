// Called before changing the first decision only. All position caches are restored by the inverse move.
namespace Second {
struct Quote {double score;Move move;int next;bool take;};
int mode;long long probes,changes,keeps,work;
double delta(const Move& q){
 return (log(double(max(1,cur.g+q.dx.g))/max(1,cur.g))-.000002*q.dx.e-invB*q.dc)*price;
}
Quote see(Move q,int next,double dv){
 auto random=seed;
 int old=arcHistory;
 Ledger::Book temp;
 int* p=cur.a;auto mark=[&](int i){temp.mark(W[p[i]][p[i+1]],-Ledger::S);};
 mark(q.a);mark(q.b);mark(q.d);if(q.b!=q.c)mark(q.c);
 q.apply();
 auto reset=[&](int i){oldW[p[i]]=W[p[i]][p[i+1]];};
 reset(q.a);reset(q.d);reset(q.a+q.d-q.b);reset(q.a+q.d-q.c);
 Repair s{};s.coeff=cur.g*invB;s.pivot=next;
 ll start=scanned;double toll=Ledger::toll[1];
 active=true;Ledger::now=1;Ledger::toll[1]=0.;
 s.scan();
 active=false;Ledger::now=0;Ledger::toll[1]=toll;
 ++probes;work+=scanned-start;
 seed=random;arcHistory=old;temp.undo();
 Move v{q.a,q.a+q.d-q.c,q.a+q.d-q.b,q.d};v.eval();v.apply();
 reset(q.a);reset(q.b);reset(q.c);reset(q.d);
 return {dv+max(0.,s.highest),s.move,s.next,s.highest>0.};
}
void decide(Repair& r,Quote& pending,double stage){
 pending.take=false;
 if(!mode||r.second< -1e10||(mode==4&&stage>.45))return;
 Move a=r.move,b=r.backup;a.eval();b.eval();
 double x=delta(a),y=delta(b);
 if((mode==2||mode==3)&&x>=y)return;
 Quote p=see(a,r.next,x);
 Quote q=mode==2?Quote{y,{},0,false}:see(b,r.alternate,y);
 bool change=q.score>p.score+1.e-7;
 if(change){
  ++changes;r.move=r.backup;r.next=r.alternate;r.highest=r.second;r.second=-1.e100;
 }
 if(mode==5){
  pending=change?q:p;
  if(pending.take)r.second=-1.e100;
 }
}
}
