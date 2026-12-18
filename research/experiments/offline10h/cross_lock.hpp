namespace LockPair{
double fee[N][N],L[N],R[N];
int l[N],r[N],u[N],v[N];
void finish(){
    if(!feasible||n<5||!best.g||cpu()>LIMIT+.13)return;
    cur=best;reset();
    int *p=cur.a,a=0,b=0,c=0,d=0,t=0,h=n+1;
    double m=cur.g*invB,o=.0001;
    for(int i=1;i<=n;i++){
        int j=n+1-i,x=p[i];
        l[i]=t;if(!sr[i])t=i;
        r[j]=h;if(!sl[j])h=j;
        u[i]=0;v[i]=n+1;
        for(int y:V[x].pre)u[i]=max(u[i],ix[y]);
        for(int y:V[x].suc)v[i]=min(v[i],ix[y]);
        L[i]=R[i]=-1.e80;
        for(int k=u[i];k<v[i];k++)if(k<i-1||k>i){
            Move q=k<i?Move{k,i-1,i-1,i}:Move{i-1,i,i,k};
            q.eval();
            double g=fee[i][k]=q.dx.g-cur.g*(.000002*q.dx.e+q.dc*invB);
            auto &s=k<i?L[i]:R[i];s=max(s,g);
        }
    }
    for(int i=1;i<n&&cpu()<LIMIT+.17;i++)for(int j=i+2;j<=n;j++){
        if(r[i]>n&&!l[j])continue;
        int x=p[i],y=p[j];
        if(desc[x][y])continue;
        double w=m*(ll(V[y].o)*V[x].p-ll(V[x].o)*V[y].p);
        if(R[i]+L[j]+abs(w)<=o)continue;
        for(int z=0;z<2;z++){
            int A=max({i+1,l[j],z?0:r[i]}),B=min({V[x].r,v[i]-1,r[j]-1,z?r[i]-1:n});
            int C=max({V[y].l-1,u[j],l[i]}),D=min({j-2,r[i]-1,z?l[j]-1:n});
            if(A>B||C>D)continue;
            int e=0,f=0;
            double g=-1.e80,k=-1.e80;
            for(int t=A;t<=B;t++)if(t>j||(t<j-1&&t<V[x].r)){
                double q=fee[i][t]+(t>j?w:0.);
                if(q>g)g=q,e=t;
            }
            for(int t=C;t<=D;t++)if(t<i-1||(t>i&&t>=V[y].l)){
                double q=fee[j][t]+(t<i?w:0.);
                if(q>k)k=q,f=t;
            }
            double q=g+k-w;
            if(q>o)o=q,a=i,b=j,c=e,d=f;
        }
    }
    if(a){
        Plan z;
        int t=0;
        for(int i=0;i<=n;i++){
            if(i&&i!=a&&i!=b)z.a[++t]=p[i];
            if(i==c)z.a[++t]=p[a];
            if(i==d)z.a[++t]=p[b];
        }
        z.assess();
        if(z.c<=B&&z.value()>bestVal+1.e-14)best=z,bestVal=z.value();
    }
}
}
