#define main routeMain
#include "../../solvers/CF2291A-Pro-Prefix-Codex-V78.cpp"
#undef main
#include <cassert>
#include <random>
#include <iostream>

int main(){
    mt19937 mt(207803);
    int tested=0,joined=0;
    for(n=3;n<=12;n++) for(int it=0;it<10;it++) {
        Route s{};
        for(int i=1;i<=n;i++)s.a[i]=i;
        shuffle(s.a+1,s.a+n+1,mt);
        for(int i=0;i<=n;i++){
            oldPos[s.a[i]]=i;
            previous[s.a[i]]=s.a[i+1];
        }
        shuffle(s.a+1,s.a+n+1,mt);
        for(int k=1;k<n;k++){
            Prefix::cut=k;Prefix::tax=.2f;Prefix::weight=1.5f;
            s.count();
            auto phi=[&](const Route& t){
                double edges=0,chg=0;
                for(int i=0;i<=n;i++)edges+=previous[t.a[i]]!=t.a[i+1];
                for(int i=1;i<=k;i++)chg+=oldPos[t.a[i]]>k;
                return .2*(1.5*chg-edges);
            };
            for(int a=0;a<n;a++)for(int b=a+1;b<n;b++)
              for(int c=b;c<n;c++)for(int d=c+1;d<=n;d++){
                if(b!=c && b-a!=d-c)continue;
                Move m{a,b,c,d};Route t=s;m.play(t);
                assert(abs(Prefix::adjust(s,m)-(phi(t)-phi(s)))<1e-5);
                assert(abs(Prefix::value(t)-phi(t))<1e-5);
                ++tested;
            }
            for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)if(abs(i-j)>=2)
              for(int h=0;h<=n;h++){
                if(h==i || h==j || h+1==i || h+1==j)continue;
                Route t{};int z=0;
                for(int l=0;l<=n;l++){
                    if(l && l!=i && l!=j)t.a[++z]=s.a[l];
                    if(l==h)t.a[++z]=s.a[i],t.a[++z]=s.a[j];
                }
                t.count();
                assert(z==n);
                assert(abs(Prefix::join(s,i,j,h)-(phi(t)-phi(s)))<1e-5);
                ++joined;
            }
        }
    }
    cout<<tested<<" rotations and swaps, "<<joined<<" joins\n";
}

