// Exhaust only the prescribed finite four-block family, m<=9.
#include <algorithm>
#include <array>
#include <cassert>
#include <iostream>
#include <map>
#include <vector>
using namespace std;
constexpr int maxm=9;
using Vec=array<int,maxm>;
struct Target { int t,d,H,K; };
struct Shape { Vec a; int A; };
int T(int n) {return n*(n+1)/2;}
int price(int t,int d) {
    return T(t)+min({T(d), (t+1)/2+T((d+1)/2), t+1});
}

struct Small {
    int m,M;
    map<Vec,int> index;
    vector<Shape> all;
    vector<Vec> grid,children;
    vector<int> count;
    vector<int> mark;
    int visits=0;
    void append(Vec a,int x,int bound,int sum){
        if(x==m){
            all.push_back({a,M-sum});
            reverse(a.begin(),a.begin()+m);
            index[a]=grid.size();
            grid.push_back(a);
            count.push_back(sum);
            return;
        }
        for(int i=bound;i<=m;i++){
            a[x]=i;
            append(a,x+1,i,sum+i);
        }
    }
    explicit Small(int m):m(m),M(m*m) {
        append({},0,0,0);
        sort(all.begin(),all.end(),[](Shape x, Shape y) {
            return x.A<y.A || (x.A==y.A && x.a<y.a);
        });
        children.resize(grid.size());
        mark.resize(grid.size());
        for(size_t k=0;k<grid.size();k++){
            Vec f=grid[k];
            children[k].fill(-1);
            for(int i=0;i<m;i++)if(f[i]<(i?f[i-1]:m)){
                f[i]++;
                children[k][i]=index.at(f);
                f[i]--;
            }
        }
    }
    bool fillable(int k,int H,const Vec& a,const Vec& b) {
        if(mark[k]==visits)return false;
        mark[k]=visits;
        if(k){
            int area=0;
            for(int i=0;i<m && grid[k][i];i++)
                area+=a[grid[k][i]-1]*(b[i]-(i?b[i-1]:0));
            if(area>H+count[k]-1)return false;
        }
        if(count[k]==M)return true;
        for(int i=0;i<m;i++)if(children[k][i]!=-1 &&
            fillable(children[k][i],H,a,b))return true;
        return false;
    }
    bool prescribed(const Vec& a,const Vec& b,const Target& z) const {
        int t=z.t, d=z.d;
        bool single=z.K==T(t)+T(d);
        bool paired=z.K==T(t)+(t+1)/2+T((d+1)/2);
        bool shifted=z.K==T(t+1);
        int last=1;
        for(int i=0;i<m;i++){
            int u=m-a[i], v=m-b[i], e=v-max(0,t-i);
            single &= u==max(0,d-i) && e==0;
            shifted &= u==0 && v==max(0,t+1-i);
            paired &= u==max(0,(d+1)/2-i) &&
                (i<=t ? ((e==0 || e==1) && (last || e)) : e==0);
            last=e;
        }
        return single || paired || shifted;
    }
    void run(){
        vector<Target> targets;
        int top=0;
        for(int t=1;t<=m-2;t++)for(int d=0;d<m;d++){
            targets.push_back({t,d,m*(m-t)-d,price(t,d)});
            top=max(top,price(t,d));
        }
        vector<int> earliest(targets.size(),M+1),extra(targets.size(),0);
        vector<size_t> begin(top+1);
        for(int k=0;k<=top;k++)while(targets[begin[k]].K<k)begin[k]++;
        bool sent=false;
        for(size_t i=0;i<all.size();i++){
            auto [a,A]=all[i];
            if(2*A>top)break;
            for(size_t j=i;j<all.size();j++){
                auto [b,B]=all[j]; int K=A+B;
                if(K>top)break;
                for(size_t k=begin[K];k<targets.size();k++){
                    const auto& z=targets[k];
                    if(z.K<K)continue;
                    if(T(M-z.H)>M*K-A*B || a[0]*b[0]>z.H)break;
                    visits++;
                    if(!fillable(0,z.H,a,b))break;
                    earliest[k]=min(earliest[k],K);
                    if(z.K==K && !prescribed(a,b,z) && !prescribed(b,a,z)){
                        extra[k]++;
                        if(!sent){
                            cout<<"first non-template optimum candidate m="<<m
                                <<" t="<<z.t<<" d="<<z.d<<" K="<<K<<" a=";
                            for(int q=0;q<m;q++)cout<<a[q];
                            cout<<" b=";
                            for(int q=0;q<m;q++)cout<<b[q];
                            cout<<'\n';
                            sent=true;
                        }
                    }
                }
            }
        }
        int failed=0,other=0;
        for(size_t k=0;k<targets.size();k++){
            const auto &z=targets[k];
            assert(earliest[k]<=z.K);
            if(earliest[k]!=z.K){
                failed++;
                cout<<"falsified t="<<z.t<<" d="<<z.d<<" exact="
                    <<earliest[k]<<" formula="<<z.K<<'\n';
            } else other+=extra[k];
        }
        cout<<"m="<<m<<" profiles="<<all.size()<<" conditions="<<targets.size()
            <<" tested_pairs_with_H="<<visits<<" formula_failures="<<failed
            <<" extra_equalities="<<other<<endl;
    }
};
int main(){for(int m=3;m<=maxm;m++)Small(m).run();}
