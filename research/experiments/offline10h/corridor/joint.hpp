// Combine proposals on disjoint swept intervals, separated by a physical task.
// Only the final exact assessment and budget are used for accepting an output.
namespace Joint {
struct Batch{
    Ribbon::Solver solver;
    Plan q[N];
    int l[N],r[N],head[N],nxt[N],selected[N],count,base,where,sz,clip,work;
    double gain[N],f[N];
    bool solve(const Plan& p,Plan& ans,int* ids,int m,int width,int cap){
        fill_n(head,n+1,-1);count=sz=work=clip=0;base=-1;where=0;
        int k=min(width,m);
        double start=p.value();
        if(k<2)return false;
        for(int a=0;a+k<=m;){
            int t=count;
            ++work;
            if(solver.solve(p,q[t],k,ids+a,cap)){
                l[t]=1;r[t]=n;
                while(p.a[l[t]]==q[t].a[l[t]])++l[t];
                while(p.a[r[t]]==q[t].a[r[t]])--r[t];
                nxt[t]=head[r[t]];head[r[t]]=t;
                gain[t]=q[t].value()-start;
                if(base<0||gain[t]>gain[base])base=t;
                ++count;
            }
            clip+=solver.halt;
            if(a+k==m)break;
            a=min(a+(k+1)/2,m-k);
        }
        if(base<0)return false;
        ans=q[base];sz=1;
        if(count==1)return true;
        f[0]=0.;selected[0]=-1;
        for(int j=1;j<=n;j++){
            f[j]=f[j-1];selected[j]=selected[j-1];
            for(int h=head[j];h>=0;h=nxt[h]){
                double v=f[max(0,l[h]-2)]+gain[h];
                if(v>f[j])f[j]=v,selected[j]=h;
            }
        }
        if(f[n]>gain[base]+1.e-14){
            Plan both=p;
            for(int j=selected[n];j>=0;j=selected[max(0,l[j]-2)]){
                copy_n(q[j].a+l[j],r[j]-l[j]+1,both.a+l[j]);++where;
            }
            both.assess();
            if(both.c<=B&&both.value()>ans.value())ans=both,sz=where;
        }
        return true;
    }
};
}
