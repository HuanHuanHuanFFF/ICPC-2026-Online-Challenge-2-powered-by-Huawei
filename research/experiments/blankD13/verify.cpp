// Stand-alone stress test for contracted lattice legality, exact MAP and cost.
#define main solver_main
#define D13_TEST
#include "candidate.cpp"
#undef main
#include <cassert>
bool allowed(const Sol& z) {
    int pos[N]={};
    for (int i=0;i<n;i++) {
        int x=z.a[i];
        if (x<0||x>=n||pos[x]||i<lo[x]||i>hi[x]) return false;
        pos[x]=i+1;
    }
    for (int k=0;k<m;k++) if (pos[edges[k].a]>=pos[edges[k].b]) return false;
    return true;
}
double obj(const Sol &z,const Sol &base) {
    return z.h-base.h*z.risk-pressure*max(base.h,1.)*(double(z.c)/B);
}
int main() {
    int checks=0, visits=0;
    for (int t=0;t<400;t++) {
        n=2+pick(7); C0=10000; m=0;
        B=1000000+pick(2000000); Q=30*n; U=Q+100*(n-1);
        Sol base;
        for (int i=0;i<n;i++) {
            base.a[i]=i;
            o[i]=pick(1000); p[i]=pick(1000)+1;
            lo[i]=t%2==0?0:pick(i+1);
            hi[i]=t%2==0?n-1:i+pick(n-i);
            after[i].clear(); before[i].clear(); deg[i]=0;
            for (int j=0;j<n;j++) adj[i][j]={unit()*100,unit()*.002};
            adj[n][i]={};
        }
        for (int i=0;i<n;i++) for (int j=i+1;j<n;j++) if (pick(100)<t%32) {
            edges[m++]={i,j}; after[i].push_back(j); before[j].push_back(i); deg[j]++;
        }
        for (int k=0;k<m;k++) {
            auto [a,b]=edges[k]; lo[b]=max(lo[b],lo[a]+1);
        }
        for (int k=m-1;k>=0;k--) {
            auto [a,b]=edges[k]; hi[a]=min(hi[a],hi[b]-1);
        }
        initialize();
        base.evaluate();
        assert(allowed(base));
        assert(allowed(construct(.5)));
        i64 oldB=B; B=1000000000000000LL;
        Sol perm=base;
        i64 optimum=B;
        do {
            if (allowed(perm)) {
                perm.evaluate(); optimum=min(optimum,perm.c);
            }
        } while (next_permutation(perm.a.begin(),perm.a.begin()+n));
        t0=Clock::now(); cheap.c=0; legal=false;
        B=optimum;
        chainBudget();
        assert(legal && cheap.c==optimum && allowed(cheap));
        B=oldB;
        for (int q=0;q<8;q++) {
            int d=pick(min(4,n)), w=1+pick(min(n-d,8-d));
            double cut=q%2?1:unit();
            Sol z;
            lattice<false>(base,z,w,d,cut,0,0,1);
            assert(allowed(z));
            int b=0,cnt=0;
            for (int i=0;i<n;i++) cnt=max(cnt,block[base.a[i]]+1);
            d=min(d,cnt-1); b=cnt-d; w=min(w,b);
            double want=obj(base,base);
            Sol test;
            auto dfs=[&](auto&& self,int len,int mask) -> void {
                if (len==n) {
                    if (allowed(test)) {
                        ++visits;
                        test.evaluate(); want=max(want,obj(test,base));
                    }
                    return;
                }
                int i=countr_one((u32)mask);
                for (int j=0;j<cnt;j++) {
                    if (((mask>>j)&1) || (j<b && j>=i+w)) continue;
                    auto &a=A[j];
                    for (int k=0;k<a.len;k++) test.a[len+k]=base.a[a.start+k];
                    self(self,len+a.len,mask|(1<<j));
                }
            };
            dfs(dfs,0,0);
            assert(abs(want-obj(z,base))<1e-6);
            lattice<true>(base,z,w,d,cut,.3,5,1);
            assert(allowed(z));
            ++checks;
        }
    }
    printf("MAP exact: %d lattices; legal leaf visits: %d; min-cost exact: 400\n",checks,visits);
    int count=0;
    for (int test=0;test<180;test++) {
        n=10+pick(test%5?110:491);
        Q=n*50; U=Q+100*(n-1); B=100000000000000LL; C0=8888;
        Sol s,z,k;
        m=0;
        for (int i=0;i<n;i++) {
            s.a[i]=i; lo[i]=max(0,i-pick(test%3?100:n*3));
            hi[i]=min(n-1,i+pick(test%4?100:n*3));
            deg[i]=0; before[i].clear(); after[i].clear();
            o[i]=pick(50001); p[i]=pick(10000)+1;
            for (int j=0;j<n;j++) adj[i][j]={unit()*100,unit()*.002};
            adj[n][i]=adj[i][n]={};
        }
        for (int i=0;i<n;i++) for (int j=i+1;j<n;j++) if (pick(n)<test%9) {
            edges[m++]={i,j}; after[i].push_back(j); before[j].push_back(i); deg[j]++;
        }
        for (int i=0;i<n;i++) for (int z:after[i]) lo[z]=max(lo[z],lo[i]+1);
        for (int i=n-1;i>=0;i--) for (int z:after[i]) hi[i]=min(hi[i],hi[z]-1);
        initialize(); meeting.setup();
        s.evaluate(); legal=false; cheap.c=0;
        k=construct(.1);
        assert(allowed(k));
        for (int step=0;step<40;step++) {
            int type=pick(6);
            double T=step%2?10:0;
            if (type==0) { flags=pick(2)?131072:0; orbit.step(s,z,T); }
            else if (type==1) {
                flags=pick(2)?4096:0; ribbon.step(s,z,T);
            } else if (type==2) {
                if (!meeting.meet(s,k,z,T,24)) z=s;
            } else if (type==5) {
                corridor.step(s,z,T);
            } else {
                bridgeMode=pick(3);
                int d=pick(4),w=1+pick(6-d);
                lattice<false>(s,z,w,d,unit()*.9+.01,.3,T,1.);
            }
            assert(allowed(z));
            if (T==0) assert(obj(z,s)+1e-6>=obj(s,s));
            if (step%9==0) k=s;
            s=z;
            ++count;
        }
    }
    printf("Legal strip/orbit/meeting/lattice paths: %d\n",count);
}
