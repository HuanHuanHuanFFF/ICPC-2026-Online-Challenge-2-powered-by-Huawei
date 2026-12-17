namespace TestShift{
using namespace ShiftBox;
struct Check {
    L intervals,placement,perms,relaxed,anchored,larger,larger2,options,options2;
    L total,clear,strict,fixed,unfixed,upper,hyp,old_bad,fix_bad;
};
Check count;
void micro(){
    for(int a=0;a<n;a++)for(int b=a+1;b<=n;b++){
        int width=b-a;
        int q[N];iota(q,q+width,a+1);
        vector<bool> yes[3];
        for(auto &u:yes)u.resize(2*n+1);
        do{
            ::TestShift::count.perms++;
            int idx[N];bool ok=true;
            for(int i=0;i<width;i++)idx[q[i]]=i;
            for(int y=a+1;y<=b;y++)for(int u:pre0[y])if(u>a&&idx[u]>idx[y])ok=false;
            if(!ok)continue;
            for(int h=-a;h<=n-b;h++){
                bool match=true;
                for(int i=0;i<width;i++){
                    int pos0=a+h+i+1;
                    if(pos0<left0[q[i]]||pos0>right0[q[i]])match=false;
                }
                if(match){
                    yes[1][h+n]=1;
                    if(q[0]==a+1&&q[width-1]==b)yes[2][h+n]=1;
                    if(is_sorted(q,q+width))yes[0][h+n]=1;
                }
            }
        }while(next_permutation(q,q+width));
        for(int k=0;k<3;k++)for(int h=-n;h<=n;h++){
            ::TestShift::count.placement++;
            assert(yes[k][h+n]==boxes[k][a][b].has(h));
        }
    }
}
void inspect(bool tiny){
    ::TestShift::count={};auto &t=::TestShift::count;
    make();
    if(tiny)micro();
    for(int a=0;a<n;a++)for(int b=a+1;b<=n;b++){
        ++t.intervals;
        int d0=boxes[0][a][b].width(),d1=boxes[1][a][b].width(),d2=boxes[2][a][b].width();
        t.relaxed+=d1;t.anchored+=d2;t.larger+=d1>d0;t.larger2+=d2>d0;
        t.options+=d1-d0;t.options2+=d2-d0;
    }
    // No logarithm rounding. Use the precise log tangent of this root.
    static H w[N][N];static int reach[N][N];
    for(int i=0;i<=n;i++){
        for(int j=0;j<=n;j++){
            w[i][j]=weight(root[i],root[j+1])-weight(root[i],root[i+1])-H(d)*500000*(L(sumP[i])*sumO[j]-L(sumO[i])*sumP[j]);
            reach[i][j]=0;
        }
        for(int y:pre0[i])reach[y][i]=1;
    }
    // Fill in a fresh pass because each root overwrites all previous upper cells.
    for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)reach[i][j]+=reach[i-1][j]+reach[i][j-1]-reach[i-1][j-1];
    for(int a=0;a<n;a++)for(int b=a+1;b<n;b++){
        for(int c=b+1;c<=n;c++){
            if(w[a][b]+w[b][c]+w[c][a]<=0)continue;
            ++t.total;
            if(reach[b][c]-reach[a][c]-reach[b][b]+reach[a][b])continue;
            ++t.clear;
            auto s=pairRange(a,b,c,0),f=pairRange(a,b,c,2),u=pairRange(a,b,c,1);
            t.strict+=s.has(0);t.fixed+=f.has(0);t.unfixed+=u.has(0);
            t.upper+=f.width()>0;t.hyp+=u.width()>0;
            t.old_bad+=f.has(0)&&!s.has(0);t.fix_bad+=f.width()>0&&!f.has(0);
        }
    }
}
}
