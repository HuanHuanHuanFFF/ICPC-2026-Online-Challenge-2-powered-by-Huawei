#define main C2testMain
#include "test.cpp"
#undef main
#include "market.hpp"
namespace C {
Market::Match market;
void market_one(const Record&old,const Record&next,const string&tag,int j,FILE*file){
    auto&p=old.p;auto&q=next.p;
    vector<int>cuts=hints(p,q);
    auto&z=market;
    auto init=Clock::now();
    z.init(p,cuts);
    auto geometry=us(init);
    int to[N]={},id[N]={},rank[N]={},k=z.k;
    for(int i=1;i<=k;i++)id[z.s[i].x]=i;
    int prev=0;
    for(int t=1;t<=n;){
        int i=id[q.a[t]];assert(i);rank[i]=t;to[prev]=i;
        for(int x=z.s[i].a;x<=z.s[i].b;x++)assert(p.a[x]==q.a[t++]);
        prev=i;
    }
    to[prev]=0;
    const double ps[]={0,0,.01,.05,.15,.05,.05,.15};
    const double tax[]={0,0,0,0,0,.20,.5,.50};
    for(int mode=0;mode<8;mode++){
        auto t=Clock::now();
        z.load(mode!=0,ps[mode],tax[mode]);
        bool ok=z.solve();
        auto ns=us(t);
        assert(ok);
        int match=0,allowed=0,top1=0,top3=0,top10=0,d3=0,d10=0;
        double loss=0.;
        for(int i=0;i<=k;i++){
            int j=to[i];assert(z.allow(i,j));
            int actual=!i?1:rank[i];assert(z.meet[i][j].l<=actual&&z.meet[i][j].r>=actual);
            if(z.next[i]==j)++match;
            int c=0,d=0;
            assert(abs(z.rc(i,z.next[i]))<1.e-5);
            for(int m=0;m<=k;m++)if(z.allow(i,m)){
                ++allowed;
                assert(z.rc(i,m)>-1.e-5);
                c+=z.w[i][m]<z.w[i][j]-1.e-5;
                d+=z.rc(i,m)<z.rc(i,j)-1.e-5;
            }
            top1+=c==0;top3+=c<3;top10+=c<10;d3+=d<3;d10+=d<10;
            loss+=z.rc(i,j);
        }
        Plan h;
        int at=0,idx=0;
        for(int b=z.next[0];b;b=z.next[b]){
            ++idx;assert(idx<=k);
            for(int x=z.s[b].a;x<=z.s[b].b;x++)h.a[++at]=p.a[x];
        }
        h.assess();
        bool valid=at==n&&h.valid();
        double gain=valid?max(0.,h.points()-p.points()):0.;
        fprintf(file,"%s,%d,%d,%d,%lld,%lld,%d,%d,%d,%d,%d,%d,%d,%d,%d,%.11f,%.8f\n",tag.c_str(),j,mode,k,geometry,ns,match,allowed,top1,top3,top10,d3,d10,at==n,int(valid),gain,loss);
    }
}
}
int main(int argc,char**argv){
    FILE*f=fopen(argv[1],"w");assert(f);
    fprintf(f,"case,j,mode,k,geom,ns,match,allowed,top1,top3,top10,d3,d10,path,valid,gain,loss\n");
    for(int i=2;i<argc;i++){
        string file=argv[i],tag=file.substr(file.find_last_of("/\\")+1);tag.resize(tag.size()-4);
        auto v=C::load(file);
        for(int j=1;j<(int)v.size();j++){
            int d=C::hints(v[j-1].p,v[j].p).size();
            if(d>=21)C::market_one(v[j-1],v[j],tag,j-1,f);
        }
    }
    fclose(f);
}
