#define C15_HEADER
#include "project.cpp"
namespace C{
struct Audit{
    int moved=0,kept=0,permanent=0,novel=0;
    int inversions=0,settled=0,stayed=0,early=0;
    long double firstArc=0,lastArc=0,firstPrice=0,lastPrice=0;
};
struct Rank{int a[N],s[N],p[N];};
void inspect(vector<Record>&r,FILE*f,const string&name){
    int m=r.size();if(m<=1)return;
    const auto&initial=r.front();const auto&final=r.back();
    int h0=initial.p.g,h1=final.p.g;
    long double gainUnit=h0==h1?1.L/h0:log1pl((h1-h0)/(long double)h0)/(h1-h0);
    long double ratio=log1pl((final.score-initial.score)/(long double)initial.score);
    long double scale=ratio?(final.score-initial.score)/ratio:initial.score;
    auto edge=[&](int x,int y){return scale*(gainUnit*E[x][y].g-.000002L*E[x][y].e);};
    vector<Rank> ranks(m);vector<Audit> row(m);
    for(int t=0;t<m;t++){
        auto&v=ranks[t];auto&p=r[t].p;
        for(int i=0;i<=n;i++){
            v.a[p.a[i]]=i;v.s[p.a[i]]=p.a[i+1];v.p[p.a[i+1]]=p.a[i];
        }
    }
    for(int x=0;x<=n;x++)for(int side=0;side<2;side++){
        auto next=[&](int t){return side?ranks[t].p[x]:ranks[t].s[x];};
        int begin=next(0),end=next(m-1);
        int first=-1,last=-1,prev=begin;
        for(int t=1;t<m;t++){
            int y=next(t);
            if(prev!=y){
                if(!side&&x&&y){
                    row[t].moved++;
                    if(y==end)row[t].kept++;
                }
                if(y==end){
                    if(first<0)first=t;
                    last=t;
                }
            }
            prev=y;
        }
        if(!side&&x&&end&&last>=0)row[last].permanent++;
        if(begin==end)continue;
        if(!side&&x&&end)row[first].novel++;
        long double value=.5L*(side?(edge(end,x)-edge(begin,x)):(edge(x,end)-edge(x,begin)));
        assert(first>0&&last>=first);
        row[first].firstArc+=value;row[last].lastArc+=value;
    }
    for(int i=1;i<=n;i++)for(int j=i+1;j<=n;j++){
        int x=initial.p.a[i],y=initial.p.a[j];
        bool prev=false,rev=ranks.back().a[x]>ranks.back().a[y];
        int first=-1,last=-1;
        for(int t=1;t<m;t++){
            bool v=ranks[t].a[x]>ranks[t].a[y];
            if(v!=prev){
                ++row[t].inversions;
                if(v==rev){
                    ++row[t].settled;
                    if(first<0)first=t;last=t;
                }
            }
            prev=v;
        }
        if(last>=0)++row[last].stayed;
        if(!rev)continue;
        ++row[first].early;
        assert(first>0&&last>=first);
        long double z=scale*(ll(V[x].o)*V[y].p-ll(V[y].o)*V[x].p)/B;
        row[first].firstPrice+=z;row[last].lastPrice+=z;
    }
    long double check1=0,check2=0;
    for(int t=1;t<m;t++){
        auto&u=row[t];check1+=u.firstArc+u.firstPrice;check2+=u.lastArc+u.lastPrice;
        fprintf(f,"%s,%d,%.12f,%d,%d,%d,%d,%d,%d,%d,%d,%.13f,%.13f,%.13f,%.13f\n",name.c_str(),t-1,r[t].score-r[t-1].score,
            u.moved,u.kept,u.permanent,u.novel,u.inversions,u.settled,u.stayed,u.early,
            double(u.firstArc),double(u.lastArc),double(u.firstPrice),double(u.lastPrice));
    }
    assert(abs(check1-final.score+initial.score)<1.e-8&&abs(check2-final.score+initial.score)<1.e-8);
}
}
int main(int argc,char**argv){
    FILE*f=fopen(argv[1],"w");assert(f);
    fprintf(f,"case,j,delta,arcs,kept,stable,first,inv,on,last,fresh,firstArc,lastArc,firstCost,lastCost\n");
    for(int i=2;i<argc;i++){
        string path=argv[i],name=path.substr(path.find_last_of("/\\")+1);name.resize(name.size()-4);
        auto seq=C::load(path);C::inspect(seq,f,name);
    }
    fclose(f);
}
