// Same input and output contract as the strand verifier, specialized to unforced tasks.
struct Search {
    int mark[N],ix[N],code[N];bool seen[N],gone[N];
    I enters,reached,legal,pruned;
    int picked=-1,start,slot,len,newtail,newhead;
    double best=-1;int answer[N];
    I benefit[N][N],maxgain;
    BOUNDS
    struct Gate{
        int type,off,sl,sh,xl,xh;
    };
    void setupGate(){
        auto &nodes=part[picked];len=nodes.size();maxgain=-4000000000000000000LL;
        for(int s=0;s<len;s++){
            int y=nodes[s];
            I income=scoreA[picked]-maximum[picked];
            for(int a=1;a<=len-2;a++){
                income+=marginal(y,B[y])-marginal(y,A[y]);
                y=f[y];
                I gain=income+marginal(y,A[nodes[s]])-marginal(y,A[y]);
                benefit[y][s]=gain;
                maxgain=max(maxgain,gain);
            }
        }
    }
    inline int offset(int a){return a>=len?a-len:a<0?a+len:a;}
    inline int task(int a){return part[picked][offset(a)];}
    inline I used(I c,int out){
        int w=idx0[out>>10];
        return 2*(c-C0)+diagonal+2*I(out)*(w0[w]-sp)-h0[w];
    }
    inline void visit(int x,int t,int y,I c,int out,int g,int r,const Gate& a,int tail){
        if(!y){
            if(t!=n+1||(picked>=0&&tail<0))return;
            reached++;
            if(c>cap)return;
            ++legal;
            double value=g*exp(-2.e-6*r-double(c)/cap);
            if(value>best){
                best=value;newtail=tail;newhead=tail<0?-1:A[task(a.off)];
                memcpy(answer,order,sizeof order);
            }
            return;
        }
        if(seen[y]||t>n)return;
        I cost=c+I(out)*P[y];if(cost>cap)return;
        order[t]=y;seen[y]=true;
        sp+=P[y];diagonal+=I(O[y])*P[y];
        follow(y,t+1,cost,out+O[y],g+S[x][y],r+R[x][y],a,tail);
        sp-=P[y];diagonal-=I(O[y])*P[y];seen[y]=false;
    }
    inline int back(int x){
        int k=1;while(k<len&&!gone[task(x-k)])++k;
        return k;
    }
    inline int forth(int x){
        int k=1;while(k<len&&!gone[task(x+k)])++k;
        return k;
    }
    void follow(int u,int t,I c,int out,int g,int r,const Gate& a,int tail){
        ++enters;
        if(picked>=0&&!(t&3)&&used(c,out)>2*min(degree,spare)){pruned++;return;}
        auto put=[&](int y){visit(u,t,y,c,out,g,r,a,tail);};
        if(A[u]==B[u]){put(A[u]);return;}
        const int p=code[u];
        if(p!=picked){
            if(mark[p]==0){
                I old=spare;
                mark[p]=1;spare=old+scoreA[p]-maximum[p];put(A[u]);
                mark[p]=2;spare=old+scoreB[p]-maximum[p];put(B[u]);
                mark[p]=0;spare=old;
            }else put(mark[p]==1?A[u]:B[u]);
            return;
        }
        const int k=ix[u],h=offset(k-a.off);
        if(a.type==4){put(h<a.xl?B[u]:A[u]);return;}
        gone[u]=true;
        auto plain=[&](bool bit,Gate b){visit(u,t,bit?B[u]:A[u],c,out,g,r,b,tail);};
        auto join=[&](int low,int high){
            const I value=spare-maxgain,bound=used(c,out);
            for(int i=low;i<=high;i++){
                int z=offset(i),head=A[part[picked][z]];
                if(seen[head])continue;
                I offer=value+benefit[u][z];
                if(bound>2*offer)continue;
                spare=offer;
                visit(u,t,head,c,out,g,r,{4,z,0,0,offset(k-z),0},u);
            }
            spare=value+maxgain;
        };
        if(a.type==0){
            plain(false,{1});plain(true,{2});
            join(k+2,k+len-1);
        }else if(a.type==1){
            plain(false,a);
            int f=forth(k),b=back(k);
            if(f>1)plain(true,{3,offset(k-b+1),0,b-1,b,b+f-2});
            join(k-b+1,k-1);
        }else if(a.type==2){
            plain(true,a);
            int f=forth(k),b=back(k);
            if(b>1)plain(false,{3,offset(k+1),0,f-1,len-b,len-2});
            join(k+2,k+f);
        }else{
            assert(a.type==3&&a.sh<a.xl);
            if(h<a.sh)plain(false,{3,a.off,max(a.sl,h+1),a.sh,a.xl,a.xh});
            if(h>a.xl)plain(false,{3,a.off,a.sl,a.sh,a.xl,min(a.xh,h-1)});
            if(h>=a.sl&&h<a.xh)plain(true,{3,a.off,a.sl,min(a.sh,h),max(a.xl,h+1),a.xh});
            if(a.xl<=h&&h<=a.xh)join(a.off+a.sl,a.off+a.sh);
        }
        gone[u]=false;
    }
    void run(int a,int b,bool novel){
        assert(unrestricted);
        memset(mark,0,sizeof mark);memset(seen,0,sizeof seen);memset(gone,0,sizeof gone);
        for(int j=0;j<cnum;j++)for(int i=0;i<int(part[j].size());i++){int x=part[j][i];ix[x]=i;code[x]=j;}
        enters=reached=legal=pruned=0;best=-1;spare=0;sp=0;diagonal=0;
        picked=-1;auto time=clock();setupBound();follow(0,1,C0,0,Q,0,{},-1);
        assert(best>=0.);
        double norm=100./(Q+100000.*(n-1)),base=norm*best;
        I size=legal,visits=enters;
        double t0=(clock()-time)*(1./CLOCKS_PER_SEC);
        if(novel)for(picked=0;picked<cnum;picked++)if(part[picked].size()>=3){
            setupGate();spare=threshold+maxgain;
            if(spare>=0)follow(0,1,C0,0,Q,0,{},-1);
        }
        printf("%d %d %d %d %d %lld %lld %lld %lld %lld %lld %lld %.12f %.12f %.6f %.6f %d %d",a,b,novel,cnum,maxlen,
            visits,visits,size,enters,pruned,reached,legal,base,best*norm,t0,(clock()-time)*(1./CLOCKS_PER_SEC),newtail,newhead);
        for(int i=1;i<=n;i++)printf(" %d",answer[i]);puts("");
    }
};
Search work;
