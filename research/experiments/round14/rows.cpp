// 独立按旋转后的位置公式检查每个切口，覆盖首尾哨兵和随机长依赖。
#define main contest_main
#include "../../solvers/CF2291A-KDA-FlameChase-AstraA1-V54.2.cpp"
#undef main
int main(){
    mt19937 gen(3381571);
    long long total=0,feasible=0;
    int roots=0;
    for(int z=0;z<300;z++){
        n=z%10==0?500:11+gen()%91;
        vector<int> a(n+1);iota(a.begin(),a.end(),0);
        shuffle(a.begin()+1,a.end(),gen);
        for(int i=1;i<=n;i++) {
            int x=a[i];cur.a[i]=x;cur.pos[x]=i;
            L[x]=z%3?1+gen()%i:1;
            H[x]=z%3?i+gen()%(n+1-i):n;
            in[x].clear();out[x].clear();
        }
        for(int i=1;i<n;i++)for(int j=i+1;j<=n;j++)if(gen()%100<unsigned(z%9)){
            out[a[i]].push_back(a[j]);in[a[j]].push_back(a[i]);
        }
        radius=z%2?20:1+gen()%20;
        for(int h=0;h<=n;h++){
            roots++;
            Search s(cur,node[0],h);s.low=s.high=h;
            s.windows<false>();s.windows<true>();
            int used=0;
            for(int d=0;d<3;d++){
                if(!d)s.plan<false,false>();
                if(d==1)s.plan<true,false>();
                if(d==2)s.plan<false,true>();
                assert(s.nr<=3*radius);
                for(int q=1;q<=radius;q++){
                    int fixed=d?h-q:h+q;
                    int got=used<s.nr && s.rows[used].fixed==fixed?s.rows[used++].size:0;
                    for(int r=1;r<=radius;r++){
                        int l=d==1?fixed-r:d==2?fixed:h;
                        int t=d==2?h:fixed;
                        int b=d==1?h:d==2?h+r:fixed+r;
                        if(l<0 || b>n){assert(r>got);continue;}
                        total++;
                        auto at=[&](int j){return j<=l||j>b?j:j<=t?j+b-t:j+l-t;};
                        bool ok=true;
                        for(int i=l+1;i<=b && ok;i++){
                            int x=a[i];
                            ok=L[x]<=at(i)&&at(i)<=H[x];
                            for(int y:out[x]) if(at(i)>=at(cur.pos[y])){ok=false;break;}
                        }
                        assert(ok==(r<=got));
                        feasible+=ok;
                    }
                }
                assert(used==s.nr);
            }
        }
    }
    cout<<"roots "<<roots<<" rotations "<<total<<" valid "<<feasible<<'\n';
}
