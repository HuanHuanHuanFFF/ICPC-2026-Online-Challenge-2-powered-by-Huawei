// Paired, offline-only scan probes. Exact outer trace and all sampled scan outputs.
namespace Twin {
    constexpr int M=VARIANT_COUNT;
    uint64_t stream=47710983712091ULL;
    int pick2(int n){stream^=stream<<7;stream^=stream>>9;return int((uint64_t(uint32_t(stream))*n)>>32);}
    uint64_t raw[2][M],wins[2][M],clean[2][M],count[2],nclean[2],work[2];
    void finish(){
      for(int f=0;f<2;++f){
        fprintf(stderr,"%llu %llu %llu ",count[f],nclean[f],work[f]);
        for(int i=0;i<M;i++)fprintf(stderr,"%llu %llu %llu ",raw[f][i],clean[f][i],wins[f][i]);
      }
      fprintf(stderr,"\n");
    }
    inline bool same(const Move& a,const Move& b){return a.a==b.a&&a.b==b.b&&a.c==b.c&&a.d==b.d;}
    struct Stat {
      uint64_t key;
      ll seen,calls,paid,would;
      int hist;
      Repair r;
      bool eq(const Stat& b)const{
        auto& h=b.r;
        return key==b.key&&seen==b.seen&&hist==b.hist&&calls==b.calls&&paid==b.paid&&would==b.would
          &&r.highest==h.highest&&r.second==h.second
          &&(r.highest< -1.e10||(same(r.move,h.move)&&r.next==h.next))
          &&(r.second< -1.e10||(same(r.backup,h.backup)&&r.alternate==h.alternate));
      }
    };
    inline Stat capture(const Repair& r){return {seed,scanned,arcCalls,arcPairs,arcWould,arcHistory,r};}
    template<class R>[[gnu::noinline]] void call(Repair& r) {
      static_assert(sizeof(R)==sizeof(Repair));
      static_assert(std::is_trivially_copyable_v<R>&&std::is_trivially_copyable_v<Repair>);
      R t;memcpy(&t,&r,sizeof t);
      t.scan();
      memcpy(&r,&t,sizeof t);
    }
    [[gnu::noinline]]void sample(Repair& r){
      int l[N],h[N],ord[M];Stat b=capture(r),ref;uint64_t ns[M];
      memcpy(l,leftEnd,sizeof l);memcpy(h,rightEnd,sizeof h);
      for(int j=0;j<M;j++){int k=pick2(j+1);ord[j]=j;swap(ord[k],ord[j]);}
      for(int j=0;j<M;j++){
        int i=ord[j];r=b.r;seed=b.key;scanned=b.seen;arcCalls=b.calls;arcPairs=b.paid;arcWould=b.would;arcHistory=b.hist;
        memcpy(leftEnd,l,sizeof l);memcpy(rightEnd,h,sizeof h);
        auto a=chrono::steady_clock::now();
        switch(i){
            VARIANT_CALLS
        }
        auto z=chrono::steady_clock::now();
        auto c=capture(r);
        if(j==0)ref=c;else if(!c.eq(ref))abort();
        ns[i]=chrono::duration_cast<chrono::nanoseconds>(z-a).count();
      }
      int f=arcCalls!=b.calls;
      count[f]++;work[f]+=scanned-b.seen;
      auto [a,z]=minmax_element(ns,ns+M);
      for(int i=0;i<M;i++){
        raw[f][i]+=ns[i];wins[f][i]+=ns[i]<ns[0];
        if(*z<=*a*3)clean[f][i]+=ns[i];
      }
      nclean[f]+=*z<=*a*3;
    }
    inline void compare(Repair& r){
       if(!pick2(41))sample(r);
       else r.scan();
    }
}
