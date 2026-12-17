namespace Absorb{
long long count0,nodes,better,over;
int hits,mode;
int src,dst;
void sweep(const Plan &base,Plan &winner,double end){
    count0=nodes=better=over=hits=src=dst=0;
    winner=base;Plan plan;
    auto test=[&](int x,int y,bitset<N> g){
        g.set(x);if(y)g.set(y);
        int k=g.count();if(k==n)return;
        if(k==1&&mode)return;
        ++count0;nodes+=(k+1)*(n-k+1);
        if(join(base,g,plan)>1.e-4){
            ++better;
            if(plan.c>B){++over;return;}
            if(plan.value()>base.value()+1.e-14)hits++;
            if(plan.value()>winner.value()+1.e-14)winner=plan,src=x,dst=y;
        }
    };
    for(int x=1;x<=n&&cpu()<end;x++){
        bitset<N> g;
        if(!mode)test(x,0,g);
        if(mode==1)for(int y:V[x].suc)test(x,y,g);
        if(mode==2||mode==3){
            for(int y:(mode==2?V[x].suc:V[x].pre))g.set(y);
            test(x,0,g);
        }
        if(mode==4||mode==5)test(x,0,mode==4?desc[x]:anc[x]);
        if(mode==6)test(base.a[x],base.a[x==n?1:x+1],g);
        if(mode==7){
            for(int y:V[x].pre)g.set(y);
            for(int y:V[x].suc)g.set(y);
            test(x,0,g);
        }
        if(mode==8&&x+1<=n){
            int y=(x*173+7)%n+1;
            if(x!=y)test(x,y,g);
        }
    }
}
void audit(int arm){
    double start=cpu();
    for(int v=0;v<9;v++)if(arm>>v&1){
        mode=v;Plan ans;
        double s=cpu();sweep(cur,ans,1.e20);
        printf("%d %d %.6g %lld %lld %lld %lld %d %d %d %.16g",arm,v,cpu()-s,count0,nodes,better,over,hits,src,dst,ans.value());
        if(src)for(int i=1;i<=n;i++)printf(" %d",ans.a[i]);
        printf("\n");fflush(stdout);
    }
}
}
