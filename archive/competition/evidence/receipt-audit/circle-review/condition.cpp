// Counting only. Input: the cycle lengths of the relative permutation of a stored pair.
// Output: counts of reduced endpoint types, plus an independent circular-order check.
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <map>
#include <numeric>
#include <random>
#include <string>
#include <vector>
using namespace std;

struct Endpoints {
    int n;
    vector<int> sigma, b, a;
    map<vector<int>, array<int,3>> residue;
    explicit Endpoints(const vector<int>& lengths)
        : n(accumulate(lengths.begin(), lengths.end(), 0)), sigma(n), b(n), a(n) {
        int first = 0;
        for (int m : lengths) {
            for (int j=0; j<m; ++j) {
                sigma[first+j] = first+(j+1)%m;
                b[first+j] = first+(m+1-j)%m;
                a[first+j] = first+(m-j)%m;
            }
            first += m;
        }
        for (int i=0; i<n; ++i) assert(b[a[i]] == sigma[i]);
    }

    // Prescribe the arcs in P and Q. Collapse every forced path to its first
    // vertex. A cycle entirely among forced arcs makes completion impossible.
    void count(int x, int y, int kind) {
        const int first = kind == 1 ? y : x;
        const int last = kind == 1 ? x : y;
        int left[501], right[501], reduced[501];
        bool used[501] = {};
        int pc = 0, qc = 0;
        for (int j=0; j<n; ++j) if (j!=x && j!=y) {
            int u=j, v=j;
            while (u==b[x] || u==b[y]) {
                u = (u==b[x] ? first : last);
                ++pc;
            }
            while (v==a[x] || v==a[y]) {
                v = (v==a[x] ? first : last);
                ++qc;
            }
            left[u]=j;  // original terminal of the P-chain -> its first vertex
            right[j]=v;
        }
        if (pc!=1+(x!=y) || qc!=pc) return;
        for (int j=0; j<n; ++j) if (j!=x && j!=y)
            reduced[j]=left[sigma[right[j]]];
        vector<int> lengths;
        for (int j=0; j<n; ++j) if (j!=x && j!=y && !used[j]) {
            int t=j, len=0;
            do {
                assert(t!=x && t!=y && !used[t]);
                used[t]=true;
                t=reduced[t];
                ++len;
            } while(t!=j);
            lengths.push_back(len);
        }
        sort(lengths.begin(), lengths.end());
        ++residue[lengths][kind];
    }

    void check(int seed) {
        mt19937 gen(seed);
        vector<int> order(n), p(n);
        iota(order.begin(),order.end(),0);
        uint64_t tries=0, ok=0, one=0, two=0, fall=0, rings=0, sq=0, tail=0, unique=0;
        auto evaluate=[&]() {
            ++tries;
            for(int j=0; j<n; ++j) p[order[j]]=order[(j+1)%n];
            int v=0;
            for(int j=1; j<n; ++j) {
                v=p[sigma[v]];
                if(v==0) return;
            }
            ++ok;
            // Use Q A, instead of P B, to form the midpoint.
            bool used[501]={};
            int num=0, c1=0, c2=0;
            for(int j=0; j<n; ++j) if(!used[j]) {
                int x=j, len=0;
                do { used[x]=true; x=p[sigma[a[x]]]; ++len; } while(x!=j);
                ++num;
                c1 += len==1;
                c2 += len==2;
            }
            one+=c1; two+=c2; fall+=c1*(c1-1);
            rings+=num; sq+=num*num; unique+=num==1; tail+=num>=8;
        };
        if (n<=8) {
            do { evaluate(); } while(next_permutation(order.begin()+1,order.end()));
        } else {
            while (ok<1024) {
                for (uint32_t j=n-1; j>1; --j) {
                    uint32_t r;
                    do { r=gen(); } while (r < (0u-j)%j);
                    swap(order[j],order[1+r%j]);
                }
                evaluate();
            }
        }
        cout<<tries<<" "<<ok<<" "<<one<<" "<<two<<" "<<fall<<" "<<rings<<" "<<sq<<" "<<tail<<" "<<unique<<"\n";
    }
};

int main(int argc, char **argv) {
    const bool moments_only = argc > 1 && string(argv[1]) == "--moments";
    int k, id;
    while(cin>>id>>k) {
        vector<int> shape(k);
        for(int& x : shape) cin>>x;
        Endpoints model(shape);
        assert(model.n>=3 && model.n<=501 && (model.n-k)%2==0);
        for(int i=0; i<model.n; ++i) {
            model.count(i,i,0);
            for(int j=0; j<i; ++j) {
                model.count(i,j,1);
                model.count(i,j,2);
            }
        }
        cout<<id<<" "<<model.residue.size()<<"\n";
        for(auto& [type, c] : model.residue) {
            cout<<c[0]<<" "<<c[1]<<" "<<c[2];
            for(int m:type) cout<<" "<<m;
            cout<<"\n";
        }
        if (!moments_only) model.check(2026122008u+id);
    }
}
