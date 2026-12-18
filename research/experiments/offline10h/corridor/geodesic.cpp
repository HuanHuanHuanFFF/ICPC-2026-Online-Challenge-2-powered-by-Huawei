#define main C2testMain
#include "test.cpp"
#undef main
#include "corridor.hpp"
#include "geodesic.hpp"
namespace C {
Corridor::Engine original;
Tide::Engine td;
Tide::Sweep sw;
long long perm=0,bridges=0,routes=0,strict=0,nearest=0;
vector<Plan> radial(const Plan&p,const Plan&q,bool check=false){
    vector<Plan> path(1,p);
    sw.init(p,q);
    for(int t=0;t<n;t++){
        int last=sw.advance(p.a[t+1],q.a[t+1],t);
        if(sw.width>=(int)path.size())path.push_back(path.back());
        for(int k=0;k<=sw.width;k++){
            int i=min(k,last),u=min(k,sw.w);
            int e=sw.edge[i][0].to==u?0:1;
            assert(e<sw.count[i]&&sw.edge[i][e].to==u);
            path[k].a[t+1]=sw.edge[i][e].item;
        }
        if(!check)continue;
        int left[N]={},right[N]={};
        auto ideal=[&](int r,int d,int*z){
            for(int b=0;b<=n;b++)z[b]=0;
            int i=r-d,j=d;
            for(int h=1;h<=n;h++){
                int x=q.a[h];
                if(sw.a[x]<=r&&i>0)z[x]=1,--i;
                if(sw.a[x]>r&&j>0)z[x]=1,--j;
            }
            assert(!i&&!j);
        };
        int cnt[N]={};
        for(int j=0;j<=last;j++){
            ideal(t,j,left);
            int found=0;
            for(int h=0;h<=sw.w;h++){
                ideal(t+1,h,right);
                int z=-1;
                for(int x=1;x<=n;x++){
                    if(left[x]>right[x]){z=-1;break;}
                    if(right[x]>left[x])z=x;
                }
                if(z<0)continue;
                auto g=sw.edge[j][found++];
                assert(found<=2&&g.to==h&&g.item==z);
                ++cnt[h];
            }
            assert(found==sw.count[j]);
        }
        for(int h=0;h<=sw.w;h++)assert(cnt[h]>=1&&cnt[h]<=2);
    }
    for(auto&r:path)r.assess();
    return path;
}
int kendall(const Plan&p,const Plan&q){
    int pos[N],ct=0;for(int i=1;i<=n;i++)pos[q.a[i]]=i;
    for(int i=1;i<=n;i++)for(int j=1;j<i;j++)ct+=pos[p.a[j]]>pos[p.a[i]];
    return ct;
}
int width(const Plan&p,const Plan&q){
    int mask[N]={},w=0,d=0;
    for(int t=1;t<=n;t++){
        int x=p.a[t],y=q.a[t];
        if(++mask[x]>0)++d;
        if(--mask[y]>=0)--d;
        w=max(w,d);
    }
    return w;
}
void init(){
    Q=Cbase=0;B=1LL<<50;invB=1./B;
    for(int i=1;i<=n;i++){
        V[i]={1,n,1,1};
        for(int j=1;j<=n;j++)E[i][j]={};
    }
}
void proof(int limit){
    for(n=1;n<=limit;n++){
        init();Plan p,q;
        iota(p.a+1,p.a+n+1,1);q=p;
        do{
            ++perm;
            auto path=radial(p,q,true);
            int W=width(p,q);
            assert(path.size()==size_t(W+1));
            bridges+=path.size();
            int prev=-1;
            for(int k=0;k<=W;k++){
                auto&r=path[k];assert(r.valid());
                if(k){
                    assert(width(path[k-1],r)==1);
                    original.intervals(p,q,k);
                    for(int t=1;t<=n;t++){
                        int x=r.a[t];
                        int b=sw.b[x]>x?original.right[x]:original.left[x];
                        assert(t==b);
                    }
                    for(int d=0;d<=W-k+1;d++){
                        original.intervals(path[k-1],q,max(1,d));
                        if(!d)continue;
                        auto&target=path[k-1+d];
                        for(int t=1;t<=n;t++){
                            int x=target.a[t],z=sw.b[x];
                            int f=original.left[x]==z||original.right[x]==z?z:
                                abs(original.left[x]-z)<abs(original.right[x]-z)?original.left[x]:original.right[x];
                            assert(t==f);
                        }
                        ++strict;
                    }
                }
                int dist=kendall(r,p);
                assert(dist>prev&&width(p,r)==k&&kendall(r,q)+dist==kendall(p,q));
                prev=dist;
                if(n<=6){
                    Plan u=p;
                    do{
                        if(width(p,u)>k)continue;
                        int c=kendall(u,q),best=kendall(r,q);
                        assert(c>=best);
                        if(c==best)assert(equal(u.a+1,u.a+n+1,r.a+1));
                        ++nearest;
                    }while(next_permutation(u.a+1,u.a+n+1));
                }
            }
        }while(next_permutation(q.a+1,q.a+n+1));
        cout<<n<<" total permutations "<<perm<<" radial "<<bridges<<" nesting "<<strict<<" min-distance checks "<<nearest<<"\n";
    }
}
double tval(const Plan&a,int g){return a.g-Q-max(g,1)*(.000002*a.e+(a.c-Cbase)*invB);}
void brute(){
    mt19937 rng(847005);
    long long count=0,strictGain=0;
    for(int trial=0;trial<1200;trial++){
        n=2+rng()%8;init();Q=n*56789;
        Plan p,q,z;iota(p.a+1,p.a+n+1,1);shuffle(p.a+1,p.a+n+1,rng);q=p;shuffle(q.a+1,q.a+n+1,rng);
        for(int x=1;x<=n;x++){
            V[x].p=1+rng()%10000;V[x].o=rng()%50001;
            for(int y=1;y<=n;y++)E[x][y]={int(rng()%100001),int(rng()%1001)};
        }
        p.assess();q.assess();B=max(p.c,q.c);invB=1./B;
        auto path=radial(p,q);int k=path.size()-1;
        double expected=-1.e50,flat=-1.e50;
        for(auto&a:path)flat=max(flat,tval(a,p.g));
        Plan h;int required[N]={};
        // Enumerate compatible prefix masks independent of the transition generator.
        bool allowed[512]={};int masks[5]={};
        for(int t=0;t<=n;t++){
            for(int d=0;d<=k;d++){
                masks[d]|=t?1<<(path[d].a[t]-1):0;
                allowed[masks[d]]=true;
            }
        }
        auto search=[&](auto&&self,int pos,int mask)->void{
            if(pos>n){
                h.assess();expected=max(expected,tval(h,p.g));++count;return;
            }
            for(int j=1;j<=n;j++){
                int b=1<<(j-1);
                if(!(mask&b)&&allowed[mask|b]){h.a[pos]=j;self(self,pos+1,mask|b);}
            }
        };
        search(search,1,0);
        td.solve(p,q,z);
        assert(abs(tval(z,p.g)-expected)<1e-5&&abs(td.optimum-expected)<1e-5);
        strictGain+=expected>flat+1e-6;
    }
    cout<<"tiny routes "<<count<<" strict over constant k "<<strictGain<<"\n";
}
}
#ifndef C14_HEADER
int main(int argc,char**argv){C::proof(argc>1?atoi(argv[1]):8);C::brute();}
#endif
