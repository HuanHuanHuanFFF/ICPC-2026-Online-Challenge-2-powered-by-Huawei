#define C36_HEADER
#include "portfolio.cpp"
#include <set>
#include <bitset>
#include <cstring>
namespace C{
struct Entry{
    Plan v;
    double score;
    int gen,a,b,kind,index;
};
struct ByOrder{
    bool operator()(const Plan&a,const Plan&b)const{return lexicographical_compare(a.a+1,a.a+n+1,b.a+1,b.a+n+1);}
};
bool better(const Entry&a,const Entry&b){
    if(a.score!=b.score)return a.score>b.score;
    if(a.a!=b.a)return a.a<b.a;
    if(a.b!=b.b)return a.b<b.b;
    if(a.kind!=b.kind)return a.kind<b.kind;
    return ByOrder{}(a.v,b.v);
}
struct Archive{
    vector<Entry> pool,children;
    set<Plan,ByOrder> seen;
    bitset<N> support[N];
    long long calls=0,tries=0,positives=0;
    FILE*log,*trace,*solutions;
    int champion=0,limit,depth,mode;
    double baseline;
    string tag;
    void child(int i,int j,int arm,const Plan&z){
        ++calls;
        if(z.c>B)return;
        double sc=z.points();
        if(sc<=max(pool[i].score,pool[j].score)+1.e-9)return;
        ++positives;assert(z.valid());
        if(seen.find(z)!=seen.end())return;
        children.push_back({z,sc,max(pool[i].gen,pool[j].gen)+1,i,j,arm,-1});
    }
    void pair(int i,int j){
        const Plan&a=pool[i].v,&b=pool[j].v;
        Plan z;++tries;
        if(mode<=1){
            td.solve(a,b,z);child(i,j,0,z);
            td.solve(b,a,z);child(j,i,0,z);
            if(!mode)return;
        }
        if(mode==1||mode==2){panel.solve(a,b,z,15);child(i,j,1,z);}
    }
    void emit(const Entry&o){
        int extra=novel(pool[o.a].v,pool[o.b].v,o.v),foreign=0;
        for(int j=1;j<n;j++)foreign+=!support[o.v.a[j]][o.v.a[j+1]];
        fprintf(trace,"%s,%d,%d,%d,%d,%d,%.12f,%.12f,%.12f,%d,%d\n",
            tag.c_str(),o.index,o.gen,o.a,o.b,o.kind,o.score,o.score-max(pool[o.a].score,pool[o.b].score),o.score-baseline,extra,foreign);
    }
    void solve(const vector<Plan>&v){
        baseline=v[0].points();
        for(auto&b:support)b.reset();
        for(int i=0;i<(int)v.size();i++){
            const Plan&o=v[i];
            if(seen.insert(o).second)pool.push_back({o,o.points(),0,-1,-1,0,i});
            for(int j=1;j<n;j++)support[o.a[j]][o.a[j+1]]=true;
        }
        int roots=pool.size(),start=0;
        fprintf(solutions,"%s %d",tag.c_str(),roots);
        for(int j=0;j<roots;j++)fprintf(solutions," %d",pool[j].index);
        fprintf(solutions,"\n");
        for(int round=1;round<=depth;round++){
            calls=tries=positives=0;
            int m=pool.size();children.clear();
            auto st=Clock::now();
            for(int i=0;i<m;i++)for(int j=max(start,i+1);j<m;j++)pair(i,j);
            sort(children.begin(),children.end(),better);
            int count=0;
            for(auto&v:children){
                if(!seen.insert(v.v).second)continue;
                v.index=pool.size();pool.push_back(v);++count;
                emit(v);
                if(v.score>pool[champion].score)champion=v.index;
                if(count==limit)break;
            }
            auto ns=us(st);
            fprintf(log,"%s,%d,%d,%d,%d,%lld,%lld,%lld,%lld,%.12f,%.12f,%d\n",tag.c_str(),round,roots,m,count,tries,calls,positives,ns,baseline,pool[champion].score,champion);
            start=m;
            if(!count)break;
        }
        if(pool[champion].score>baseline+1.e-9){
            fprintf(solutions,"%s -1 %d",tag.c_str(),champion);
            for(int i=1;i<=n;i++)fprintf(solutions," %d",pool[champion].v.a[i]);
            fprintf(solutions,"\n");
        }
    }
};
void cross(int argc,char**argv){
    int mode=atoi(argv[1]),limit=atoi(argv[2]),depth=atoi(argv[3]);
    string root=argv[4],name=argv[5];
    FILE*log=fopen((name+".csv").c_str(),"w"),*calls=fopen((name+"-trace.csv").c_str(),"w"),*sol=fopen((name+".orders").c_str(),"w");
    assert(log&&calls&&sol);
    fprintf(log,"case,round,initial,pool,children,pairs,calls,positive,ns,original,score,champion\n");
    fprintf(calls,"case,id,gen,left,right,kind,score,local,delta,new_parent,new_bank\n");
    for(int j=6;j<argc;j++){
        string path=argv[j],tag=path.substr(path.find_last_of("/\\")+1);tag.resize(tag.size()-4);
        auto info=load(root+"/"+tag+".bin");auto v=readall(path);
        Archive a;a.tag=tag;a.log=log;a.trace=calls;a.solutions=sol;a.limit=limit;a.depth=depth;a.mode=mode;
        a.solve(v);
    }
    fclose(log);fclose(calls);fclose(sol);
}
}
int main(int argc,char**argv){C::cross(argc,argv);}
