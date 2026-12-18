// Search terms within the support by growing valid paths instead of switching all cycles.
struct Search {
    int mark[N],ix[N],code[N],why[N];
    int due[N];bool seen[N];
    I enters,reached,legal,branch,pruned;
    int picked=-1,slot,start,len;
    int newtail,newhead;
    double best=-1;int answer[N];
    void visit(int source,int t,int y,I cost,int o,int g,int r,int left,int right,int tail){
        if(!y){
            if(t!=n+1)return;
            ++reached;
            if(cost>cap)return;
            ++legal;
            double score=g*exp(-r*2e-6-double(cost)/cap);
            if(score>best){
                best=score;newtail=tail;newhead=tail<0?-1:A[start];
                memcpy(answer,order,sizeof(answer));
            }
            return;
        }
        if(seen[y]||lo[y]>t||hi[y]<t||t>n||due[t]>(hi[y]==t))return;
        for(int u:pred[y])if(!seen[u])return;
        I nc=cost+I(o)*P[y];if(nc>cap)return;
        order[t]=y;seen[y]=true;due[hi[y]]--;
        follow(y,t+1,nc,o+O[y],g+S[source][y],r+R[source][y],left,right,tail);
        seen[y]=false;due[hi[y]]++;
    }
    void follow(int u,int t,I cost,int o,int g,int r,int left,int right,int tail){
        ++enters;
        auto put=[&](int v){visit(u,t,v,cost,o,g,r,left,right,tail);};
        if(A[u]==B[u]){put(A[u]);return;}
        int c=code[u];
        if(c!=picked){
            if(mark[c]==0){
                ++branch;
                mark[c]=1;put(A[u]);
                mark[c]=2;put(B[u]);
                mark[c]=0;
            }else put(mark[c]==1?A[u]:B[u]);
            return;
        }
        int k=ix[u]-slot;
        if(k<0)k+=len;
        if(left<k)visit(u,t,A[u],cost,o,g,r,left,min(right,k-1),tail);
        if(k<right)visit(u,t,B[u],cost,o,g,r,max(left,k+1),right,tail);
        if(left<=k&&k<=right&&!noarc[u][A[start]]){
            assert(tail<0);
            visit(u,t,A[start],cost,o,g,r,k,k,u);
        }
    }
    void run(int ua,int ub,bool novel){
        memset(mark,0,sizeof(mark));memset(seen,0,sizeof(seen));memset(due,0,sizeof(due));
        for(int i=1;i<=n;i++)++due[hi[i]];
        for(int i=0;i<cnum;i++)for(int j=0;j<int(part[i].size());j++)code[part[i][j]]=i,ix[part[i][j]]=j;
        enters=branch=reached=legal=pruned=0;best=-1;pick0();
        auto t=clock();
        follow(0,1,C0,0,Q,0,-1,-1,-1);
        assert(best>=0.);
        double norm=100./(Q+100000.*(n-1)),base=norm*best;
        I plain=legal,steps0=enters;
        double t0=(clock()-t)*(1./CLOCKS_PER_SEC);
        if(novel)for(picked=0;picked<cnum;picked++){
            auto& v=part[picked];len=int(v.size());
            if(len<3)continue;
            for(slot=0;slot<len;slot++){
                start=v[slot];
                follow(0,1,C0,0,Q,0,1,len-2,-1);
            }
        }
        printf("%d %d %d %d %d %lld %lld %lld %lld %lld %lld %lld %.12f %.12f %.6f %.6f %d %d",ua,ub,novel,cnum,maxlen,
            steps0,steps0,plain,enters,branch,reached,legal,base,best*norm,t0,(clock()-t)*(1./CLOCKS_PER_SEC),newtail,newhead);
        for(int i=1;i<=n;i++)printf(" %d",answer[i]);puts("");
    }
    void pick0(){picked=-1;}
};
Search work;
