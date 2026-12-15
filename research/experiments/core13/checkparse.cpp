// Exhaust all permutations; forbidden patterns characterize separability.
#define CHECK_PARSE
#include "parsecert.cpp"
bool forbidden(int *a,int m){
    for(int i=0;i<m;++i)for(int j=i+1;j<m;++j)
        for(int k=j+1;k<m;++k)for(int l=k+1;l<m;++l)
            if((a[k]<a[i]&&a[i]<a[l]&&a[l]<a[j])||
               (a[j]<a[l]&&a[l]<a[i]&&a[i]<a[k]))return true;
    return false;
}
bool forest(Route &s,int width){
    int far=0,last=0;
    for(int i=1;i<=n;++i){
        far=max(far,s.a[i]);
        if(far==i){
            if(i-last>width||forbidden(s.a.data()+last+1,i-last))return false;
            last=i;
        }
    }
    return true;
}
int main(){
    long long cases=0,perms=0;
    for(int it=0;it<75;++it){
        n=4+rnd(5);qsum=20000*n;budget=8000000;
        for(int x=1;x<=n;++x){
            len[x]=rnd(1000);price[x]=1+rnd(500);
            lo[x]=1+int(rnd(3)==0)*rnd(x);hi[x]=n-int(rnd(3)==0)*rnd(n+1-x);
            succ[x].clear();pred[x].clear();cur.a[x]=x;
            for(int y=1;y<=n;++y)edge[x][y]={rnd(100000),rnd(1000)};
        }
        for(int x=1;x<n;++x)for(int y=x+1;y<=n;++y)if(!rnd(9))
            succ[x].push_back(y),pred[y].push_back(x);
        cur.a[n+1]=0;
        cur.measure();refresh(1,n);
        double maxgain[N]{};
        Route s=cur;
        do{
            ++perms;
            if(!rescue13::valid(s))continue;
            s.measure();
            double value=(s.quality-cur.quality)/double(cur.quality)
                -(s.risk-cur.risk)*2.e-6-(s.cost-cur.cost)/double(budget);
            for(int w=1;w<=n;++w)if(forest(s,w))maxgain[w]=max(maxgain[w],value);
        }while(next_permutation(s.a.begin()+1,s.a.begin()+n+1));
        for(int w=1;w<=n;++w){
            double q=gram::bound(w);
            assert(abs(q-maxgain[w])<1e-9);
            ++cases;
        }
    }
    cout<<cases<<" comparisons, "<<perms<<" permutations\n";
}
