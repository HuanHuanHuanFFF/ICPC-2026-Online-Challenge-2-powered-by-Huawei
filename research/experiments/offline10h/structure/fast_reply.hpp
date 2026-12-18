// Fast choice between the top two first moves. The caller has not mutated the parent yet.
namespace FirstPair {
double now(const Move& a){
 return (log(double(max(1,cur.g+a.dx.g))/max(1,cur.g))-.000002*a.dx.e-invB*a.dc)*price;
}
double quote(Move a,int next,double limit,double base=0.){
 int* p=cur.a;
 Ledger::Book mark;
 for(int t:{a.a,a.b,a.d})mark.mark(W[p[t]][p[t+1]],-Ledger::S);
 if(a.c!=a.b)mark.mark(W[p[a.c]][p[a.c+1]],-Ledger::S);
 Move back{a.a,a.a+a.d-a.c,a.a+a.d-a.b,a.d};
 auto update=[&](Move b){for(int i:{b.a,b.b,b.c,b.d})oldW[p[i]]=W[p[i]][p[i+1]];};
 a.apply();update(back);Ledger::now=1;
 Repair f{};f.pivot=next;f.coeff=cur.g*invB;
 f.scan<true>(limit,base);
 Ledger::now=0;mark.undo();back.eval();back.apply();update(a);
 return max(0.,f.highest);
}
bool win(Repair& r){
 if(r.second< -1e10)return false;
 Move a=r.move,b=r.backup;a.eval();b.eval();
 double x=now(a),y=now(b);
 if(x>=y)return false;
 x+=quote(a,r.next,1e100);
 return y>x+1e-7||y+quote(b,r.alternate,x+1e-7,y)>x+1e-7;
}
}
