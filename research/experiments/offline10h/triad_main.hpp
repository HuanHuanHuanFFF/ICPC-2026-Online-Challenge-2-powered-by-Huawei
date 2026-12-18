    int cases;rd(&cases,1);
    while(cases--){
        int rec,r,lim,verify;rd(&rec,1);rd(&r,1);rd(&lim,1);rd(&verify,1);
        assert(rec>=0&&rec<h&&r>=0&&r<=Triad::MAX_R&&(lim==0||lim==1||lim==3));
        Solution one,many,base;
        auto t0=tick();warm(order[rec].data());Triad::reset0(lim);
        auto t1=tick();
        Triad::solve(r,lim,verify,one,many);
        auto t2=tick();
        using namespace Triad;
        if(verify){
            assert(n<=16&&compared==count0);
            check_many(many.delta);
        }
        assert(count0==L(n+1)*n*(n-1)/6);
        int flips=0,invalid=0;
        for(auto &z:walk){
            int p=arm[z.b-z.a],q=arm[z.c-z.b];
            flips+=z.first!=Triad::identity(min(z.a,band)+q);
            flips+=z.middle!=Triad::identity(q+p);
            flips+=z.last!=Triad::identity(p+min(n-z.c,band));
            invalid+=!z.direct;
        }
        printf("%d %d %d %d %lld %lld %lld %lld %lld %lld %lld %lld %lld %lld %d %d %d %d %d %d",
            rec,r,lim,verify,t1-t0,t2-t1,count0,legal0,joined0,checked0,tries0,combinations,passes,sequenceCount,
            int(walk.size()),flips,invalid,single.a,single.b,single.c);
        for(Solution *v:{&one,&many}){
            printf(" %d %d %lld %.14f",v->g,v->e,v->cost,v->val);
            for(int j=1;j<=n;j++)printf(" %d",v->plan[j]);
        }
        puts("");
    }
}
