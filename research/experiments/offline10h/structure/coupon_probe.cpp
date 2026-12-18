int main(){
 read(); Trim::run();lists(Q+n*85000.);
 for(int stage=0;stage<3;stage++){
  for(int i=1;i<=n;i++)cur.a[i]=Input::read();
  cur.assess();reset();initW();
  for(int rep=0;rep<24;rep++){
   int x=1+pick(n);
   for(int r=0;r<3;r++){
    int k=1+pick(n);
    if(W[cur.a[k-1]][cur.a[k]]<W[cur.a[x-1]][cur.a[x]])x=k;
   }
   if(rep%2==1)x=max(1,x-1);
   uint64_t orig=seed;
   for(int mode=0;mode<7;mode++){
    seed=orig;
    int L=mode==6?2:1,k=mode==0?1:mode==5?90:32,rad=mode==1?0:2;
    Calendar::Entry a{};
    bool ok=x+L<=n+1&&Calendar::propose(x,L,k,rad,mode==2?0:.98,mode==2||mode==3?0:.85,0.,a);
    printf("%d %d %d %d %d %d %d %d %.8f %.8f %.8f %.8f\n",stage,rep,mode,int(ok),a.changed,a.moves,a.opens,a.cycles,a.raw,a.est,a.worst,a.two);
   }
   seed=orig;rng();
  }
 }
}
