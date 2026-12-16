int style,paths,refined,passes;
bool refit(){
    paths++;
    int x[N];bitset<N> done;
    for(int i=1;i<=m;i++){
        x[i]=id[at[i]];
        for(int k=1;k<i;k++)if(pre[x[k]][x[i]])return false;
    }
    struct Row{I f[2];int via[2];};
    vector<Row> v(nstate);
    v.back().f[0]=0;v.back().f[1]=Never;
    for(int state=nstate-2;state>=0;state--){
        int k=state%width;
        auto &row=v[state];
        auto &g=graph[state];
        auto pay=[&](int i){
            return min(F,plane(state)[at[i]]+change[state/width*width+at[i]]);
        };
        for(int a=0;a<=int(style==2);a++){
            row.f[a]=Never;row.via[a]=-3;
            if(a&&(k==0||k==m))continue;
            auto offer=[&](I sum,int op){
                if(sum<row.f[a])row.f[a]=sum,row.via[a]=op;
            };
            if(k<m){
                offer(v[state+1].f[0]+pay(a?k:k+1),-1);
                if(!a&&style==2&&k+1<m&&!pre[x[k+2]][x[k+1]])offer(v[state+1].f[1]+pay(k+2),-2);
            }
            for(int h=0;h<g.n;h++)offer(v[g.to[h]].f[a]+g.cost[h],h);
        }
    }
    I c=v[0].f[0];
    if(c>=Never/2||constant+c>=cheap.c)return false;
    int state=0,a=0,k=0;Plan plan=cheap;int p[N];
    for(int t=1;t<=num;t++){
        int h=v[state].via[a];if(h==-3)return false;
        if(h<0){
            p[t]=-1;
            plan.a[slot[t]]=x[h==-2?k+2:a?k:k+1];
            a=h==-2;state++;k++;
        }else{
            auto &g=graph[state];p[t]=g.item[h];
            plan.a[slot[t]]=z[p[t]];state=g.to[h];
        }
    }
    if(state!=nstate-1||a)return false;
    for(int t=1;t<=n;t++){
        int b=plan.a[t];
        if(done[b]||t<V[b].l||t>V[b].r)return false;
        for(int y:V[b].pre)if(!done[y])return false;
        done[b]=true;
    }
    plan.assess();
    if(plan.c!=constant+c)return false;
    cur=plan;retain();copy_n(p+1,num,original+1);refined++;
    return true;
}
