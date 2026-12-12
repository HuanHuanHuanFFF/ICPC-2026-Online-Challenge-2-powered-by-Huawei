// Requires V7 globals and prepare(). Units of the log-score, except v7 inputs.
namespace transport13 {
struct Model {
    // D * m_i m_j (z_i-z_j) == (l_i w_j - l_j w_i)/budget.
    double m[N]{},z[N]{},t[N]{},left[N]{},right[N]{},home[N]{},D=0;
    int idx[N]{};
    double S[N]{},F[N]{},I[N]{};
    bitset<N> pre[N],suc[N];
    struct Arc {int u,v; double q,dist;};
    vector<Arc> arcs;
    double K=0, base=0;
    double total(const bitset<N>& b)const{
        double s=0;
        for(int j=b._Find_first();j<=n;j=b._Find_next(j))s+=m[j];
        return s;
    }
    void init(){
        ll P=max(1LL,accumulate(len+1,len+n+1,0LL)),W=max(1LL,accumulate(price+1,price+n+1,0LL));
        D=.5*double(P)*W/budget;
        K=fixedCost/double(budget);
        double at=0;ll sum=0;
        for(int i=1;i<=n;++i){
            idx[i]=i;
            double a=len[i]/double(P),b=price[i]/double(W);
            m[i]=max(1e-16,a+b);t[i]=z[i]=(a-b)/m[i];
            K+=double(sum)*price[i]/budget+D*m[i]*z[i]*(at+.5*m[i]);
            at+=m[i];sum+=len[i];
            pre[i]=before[i];
            for(int j=1;j<=n;++j)if(i!=j&&hi[j]<=lo[i])pre[i][j]=1;
        }
        for(int i=1;i<=n;++i)for(int j=1;j<=n;++j)if(pre[j][i])pre[j]|=pre[i];
        for(int i=1;i<=n;++i)for(int j=1;j<=n;++j)if(pre[j][i])suc[i][j]=1;
        sort(idx+1,idx+n+1,[&](int x,int y){return m[x]<m[y];});
        for(int i=1;i<=n;++i){
            auto side=[&](const bitset<N>& a,const bitset<N>& b,int cnt){
                double v=total(a);
                cnt-=int(a.count());
                for(int k=1;k<=n&&cnt>0;++k){
                    int x=idx[k];
                    if(i!=x&&!a[x]&&!b[x])v+=m[x],--cnt;
                }
                return v;
            };
            left[i]=side(pre[i],suc[i],lo[i]-1);
            right[i]=at-side(suc[i],pre[i],n-hi[i]);
            for(int j=1;j<=n;++j)if(pre[i][j]&&(pre[i]&suc[j]).none())
                arcs.push_back({j,i,0.,.5*(m[i]+m[j])});
        }
        // Dual coordinate ascent of weighted isotonic regression; *any* flows
        // produce valid identities even if this projection has not converged.
        for(int r=0;r<128;r++){
            double step=0;
            for(auto& e:arcs){
                auto [i,j,q,d]=e;
                double y=max(-q,(t[i]-t[j])/(1/m[i]+1/m[j]));
                t[i]-=y/m[i];t[j]+=y/m[j];e.q+=y;step+=abs(y);
            }
            if(step<1e-10)break;
        }
        sort(idx+1,idx+n+1,[&](int x,int y){return t[x]<t[y];});
        base=K;
        for(auto [u,v,q,d]:arcs)base+=D*q*d;
        for(int i=1;i<=n;++i){
            int x=idx[i];
            home[x]=t[x]*S[i-1]-F[i-1];
            S[i]=S[i-1]+m[x];
            F[i]=F[i-1]+m[x]*t[x];
            I[i]=I[i-1]+.5*m[x]*(F[i-1]+F[i]);
            base-=D*m[x]*t[x]*(S[i-1]+.5*m[x]);
        }
    }
    double integ(double x)const{
        int j=clamp(int(upper_bound(S,S+n+1,x)-S-1),0,n-1);
        return I[j]+(x-S[j])*(F[j]+.5*(x-S[j])*t[idx[j+1]]);
    }
    double H(double x,double v)const{
        int j=clamp(int(upper_bound(S,S+n+1,x)-S-1),0,n-1);
        return F[j]+(x-S[j])*t[idx[j+1]]-v*x;
    }
    double block(int x,int y)const{
        // Common mass centre. Apply Jensen to the interval occupied by xy.
        double a=m[x],b=m[y],M=a+b;
        double v=(a*t[x]+b*t[y])/M;
        int i=1,j=n+1;
        while(i<j) {int k=(i+j)>>1;if(t[idx[k]]<v)i=k+1;else j=k;}
        double lo=max(left[x],left[y]-a)+.5*M;
        double c=clamp(S[i-1],lo,max(lo,min(right[x]+b,right[y])-.5*M));
        double d=M*H(c,v)+a*home[x]+b*home[y]+.5*a*b*(t[x]-t[y]);
        return D*max(0.,d);
    }
    double single(int x,double p)const{
        return D*(integ(p+m[x])-integ(p)+m[x]*(home[x]-t[x]*(p+.5*m[x])));
    }
    void diagnose(const Route& s){
        double field=0,offset=0,at=0,x[N]{};
        double Q=max(1,s.quality);
        for(int k=1;k<=n;++k){
            int u=s.a[k];field+=single(u,at);
            x[u]=at+.5*m[u];at+=m[u];
        }
        for(auto [u,v,q,d]:arcs)offset+=D*q*(x[v]-x[u]-d);
        assert(abs(base+offset+field-double(s.cost)/budget)<1e-8);
        static double C[N][N];
        for(int i=0;i<=n;++i)fill(C[i],C[i]+n+1,10.);
        double charge=0;
        for(int u=1;u<=n;++u){
            if(lo[u]==1)C[0][u]=.5*single(u,0);
            if(hi[u]==n)C[u][0]=.5*single(u,at-m[u]);
            for(int v:goodNext[u])if(!pre[u][v]&&(suc[u]&pre[v]).none()&&
                max(left[u],left[v]-m[u])<=min(right[u]-m[u],right[v]-m[u]-m[v])+1e-10)
                C[u][v]=.5*block(u,v)+edge[u][v].risk*2e-6-edge[u][v].gain/Q;
        }
        double val=0;
        for(int i=0;i<=n;++i){
            int u=s.a[i],v=s.a[i+1];
            assert(C[u][v]<5.);
            val+=C[u][v];charge+=C[u][v]-edge[u][v].risk*2e-6+edge[u][v].gain/Q;
        }
        auto a=minAssignment(n+1,[](int i,int j){return C[i][j];});
        double score=exp(s.value())*100/(qsum+100000.*(n-1));
        fprintf(stderr,"pts %.5f c %.5f lb %.5f field %.5f cover %.5f slack %.5f match %.5f gap %.4f t %.3f\n",
            score,s.cost/double(budget),base,field,charge,offset,val-a.first,
            score*expm1(field-charge+offset+val-a.first),elapsed());
    }
};
}
