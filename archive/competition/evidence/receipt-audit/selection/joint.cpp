// Common circular-order reference for a given family of four relative maps.
// This checker consumes only the predeclared endpoint relations and reports counts.
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <numeric>
#include <random>
#include <vector>
using namespace std;
using Map = array<int,501>;
using Counts = array<int,7>;

struct Family {
    int n;
    Map relative[4]{}, original{}, order{}, p{};
    Map mid_index[4]{}, active[4]{};
    Map safe{};
    bool matched;
    bool admitted() const {
        for(int k=1;k<4;++k) {
            int x=0;
            for(int i=1;i<n;++i) {
                x=p[relative[k][x]];
                if(x==0) return false;
            }
        }
        return true;
    }
    void read() {
        cin>>n>>matched;
        assert(n>=3 && n<=501);
        for(int j=0;j<n;++j) cin>>original[j];
        iota(relative[0].begin(),relative[0].end(),0);
        for(int i=1;i<4;++i) for(int j=0;j<n;++j) cin>>relative[i][j];
        for(int k=0;k<4;++k) {
            int left = k%2, right = 2+k/2;
            Map inv{}, sigma{}, done{};
            for(int j=0;j<n;++j) inv[relative[left][j]]=j;
            for(int j=0;j<n;++j) sigma[j]=inv[relative[right][j]];
            for(int j=0;j<n;++j) if(!done[j]) {
                vector<int> v;
                int x=j;
                do { done[x]=1; v.push_back(x); x=sigma[x]; } while(x!=j);
                int m=v.size();
                bool fixed=true;
                if(k==0) for(int u:v)
                    fixed &= relative[1][u]==u && relative[2][u]==relative[3][u];
                for(int i=0;i<m;++i) {
                    active[k][v[i]]=(m>1);
                    if (k==0) safe[v[i]]=fixed;
                    mid_index[k][v[i]]=relative[left][v[(m+1-i)%m]];
                }
            }
        }
        p=original;
        assert(admitted());
        iota(order.begin(),order.end(),0);
    }
    Counts measure() const {
        // Four short-loop counts, their labelled intersection, and how many
        // of the common loops have the same complete cyclic successor list.
        Counts a{};
        Map image[4], short_of[4];
        for(int k=0;k<4;++k) {
            Map z;
            for(int j=0;j<n;++j) image[k][j]=p[mid_index[k][j]];
            for(int j=0;j<n;++j) if(active[k][j]) {
                int x=image[k][j];
                while(!active[k][x]) x=image[k][x];
                z[j]=x;
            }
            for(int j=0;j<n;++j) {
                short_of[k][j]=-1;
                if(active[k][j] && j<=z[j] && z[z[j]]==j) {
                    ++a[k];
                    short_of[k][j]=z[j];
                }
            }
        }
        for(int j=0;j<n;++j) if(short_of[0][j]!=-1 &&
            short_of[0][j]==short_of[1][j] && short_of[0][j]==short_of[2][j] &&
            short_of[0][j]==short_of[3][j]) {
            ++a[4];
            bool all=true;
            int x=j;
            do {
                for(int k=1;k<4;++k) if(image[k][x]!=image[0][x]) all=false;
                x=image[0][x];
            } while (x!=j);
            a[5]+=all;
        }
        for(int j=0;j<n;++j) if(short_of[0][j]!=-1) {
            int y=short_of[0][j];
            if(safe[j] && safe[y] && image[0][j]==y && image[0][y]==j) ++a[6];
        }
        assert(a[6]<=a[5] && a[5]<=a[4]);
        return a;
    }
    void inspect(int serial) {
        auto seen=measure();
        cout<<serial;
        for(int x:seen) cout<<" "<<x;
        int trials=0, successes=0;
        array<int64_t,7> sum{}, sq{};
        mt19937 random(2026122042u+serial);
        bool divergence=false;
        auto check=[&]() {
            ++trials;
            p[order[n-1]]=0;
            for(int j=1;j<n;++j) p[order[j-1]]=order[j];
            if(!admitted()) return;
            ++successes;
            auto count=measure();
            for(int i=0;i<7;++i) {sum[i]+=count[i]; sq[i]+=count[i]*count[i];}
            if(successes==1 || (!divergence && count[4]!=count[5])) {
                cerr<<serial<<" "<<successes;
                for(int x:count) cerr<<" "<<x;
                for(int j=0;j<n;++j) cerr<<" "<<p[j];
                cerr<<'\n';
                if(count[4]!=count[5]) divergence=true;
            }
        };
        if(matched && n<=8) {
            do {check();} while(next_permutation(order.begin()+1,order.begin()+n));
        } else if(matched) {
            while(trials<1048576 && successes<128) {
                for(uint32_t j=n-1;j>1;--j) {
                    uint32_t r;
                    do {r=random();} while(r<(0u-j)%j);
                    swap(order[j],order[1+r%j]);
                }
                check();
            }
        }
        cout<<" "<<trials<<" "<<successes;
        for(auto x:sum) cout<<" "<<x;
        for(auto x:sq) cout<<" "<<x;
        cout<<endl;
    }
};
int main(){
    int serial;
    while(cin>>serial){
        Family f;
        f.read();
        f.inspect(serial);
    }
}
