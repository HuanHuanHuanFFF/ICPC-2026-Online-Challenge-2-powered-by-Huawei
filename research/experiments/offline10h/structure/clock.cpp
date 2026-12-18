// Main-loop intervention from one fixed archived warm state, no contest IO.
int main(){
 read();
 seed=Input::read();Port::mode=Input::read();budget=Input::read();
 for(int i=1;i<=n;i++)cur.a[i]=Input::read();
 cur.assess();cheap=cur;retain();
 assert(feasible);
 for(int i=0;i<65536;i++)logt[i]=log((i+.5)/65536.);
 Trim::run();reset();lists(Q+n*85000.);initSpan();Flux::rounds=0;
 chained(1.);
 printf("%llu %lld %lld %lld %d\n",(unsigned long long)seed,chains,steps,scanned,Port::counts);
 for(int i=1;i<=n;i++)printf("%d%c",best.a[i]," \n"[i==n]);
}
