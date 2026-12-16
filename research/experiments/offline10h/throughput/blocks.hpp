// Alternating identical clock segments. Each version carries the real state into the next one.
namespace Twin{
    constexpr int M=VARIANT_COUNT;
    int phase,calls,turn,k;
    uint64_t begin;
    struct Block { uint64_t ns,work;int id,n; };
    vector<Block> times;
    uint64_t t0;
    inline uint64_t tick(){return chrono::duration_cast<chrono::nanoseconds>(chrono::steady_clock::now().time_since_epoch()).count();}
    inline void stop(){
        if(!calls)return;
        uint64_t t=tick();
        times.push_back({t-t0,uint64_t(scanned)-begin,turn,calls-k});
    }
    void finish(){
        stop();auto f=fopen(getenv("BLOCKS"),"wb");if(!f)abort();
        fprintf(f,"%d %d\n",M,phase);
        for(auto a:times)fprintf(f,"%llu %llu %d %d\n",a.ns,a.work,a.id,a.n);
        if(fclose(f))abort();
    }
    template<class R>[[gnu::noinline]] void call(Repair& r) {
        static_assert(sizeof(R)==sizeof(Repair));
        static_assert(std::is_trivially_copyable_v<R>&&std::is_trivially_copyable_v<Repair>);
        R t;memcpy(&t,&r,sizeof t);t.scan();memcpy(&r,&t,sizeof t);
    }
    inline void compare(Repair& r){
        if(!(calls&255)){
            stop();
            if(!calls)phase=atoi(getenv("PHASE"));
            unsigned key=(calls>>8)*2654435761u;
            turn=(int((uint64_t(key)*M)>>32)+phase)%M;
            begin=scanned;k=calls;t0=tick();
        }
        calls++;
        switch(turn){
            VARIANT_CALLS
        }
    }
}
