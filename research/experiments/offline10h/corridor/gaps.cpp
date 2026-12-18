#define C15_HEADER
#include "project.cpp"
#include "gaps.hpp"
namespace C{
Gap::Oracle sil;
void verify_gap(int count){
    mt19937 rnd(95303);
    ll total=0,valid=0,wins=0,feasible=0,exhausted=0;
    for(int epoch=0;epoch<count;epoch++){
        n=2+rnd()%9;init();Q=1+rnd()%100001;
        Plan p;iota(p.a+1,p.a+n+1,1);shuffle(p.a+1,p.a+n+1,rnd);
        for(int j=1;j<=n;j++){
            int x=p.a[j];
            V[x]={1,j+int(rnd()%(n+1-j)),int(rnd()%50001),1+int(rnd()%10000)};
            if(epoch%2)V[x].l=1+rnd()%j;else V[x].r=n;
            for(int y=1;y<=n;y++)E[x][y]={int(rnd()%100001),int(rnd()%1001)};
            for(int h=1;h<j;h++)if(rnd()%8==0)V[x].pre.push_back(p.a[h]);
        }
        p.assess();B=max(1LL,p.c);invB=1./B;
        int left[Gap::K],right[Gap::K],line[N],k=0,m=0;
        for(int x=1;x<=n;){
            if(k<6&&(!k||rnd()%3)){
                int s=x++;if(x<=n&&rnd()%4==0)x++;
                left[k]=s;right[k++]=x-1;
            }else line[m++]=p.a[x++];
        }
        for(int burst:{1,2}){
            double best=-1.e100;
            Plan a;
            auto dfs=[&](auto&&self,int at,int used,int mask,int run)->void{
                if(at>n){
                    ++total;if(!structok(a))return;
                    ++valid;a.assess();best=max(best,tval(a,p.g));return;
                }
                if(used<m){
                    a.a[at]=line[used];
                    self(self,at+1,used+1,mask,0);
                }
                if(run<burst)for(int j=0;j<k;j++)if(!(mask>>j&1)){
                    int b=at;for(int x=left[j];x<=right[j];x++)a.a[b++]=p.a[x];
                    self(self,b,used,mask|(1<<j),run+1);
                }
            };
            dfs(dfs,1,0,0,0);
            for(bool dense:{false,true}){
                Plan z;bool ok=sil.solve(p,k,left,right,burst,dense,z);
                if(ok!=(best>-1.e90)||ok&&(!structok(z)||abs(tval(z,p.g)-best)>1.e-5||abs(sil.opt-best)>1.e-5)){
                    cerr<<"bad "<<epoch<<" n "<<n<<" k "<<k<<" burst "<<burst<<" ideal "<<best<<" got "<<sil.opt<<" ok "<<ok<<'\n';abort();
                }
                if(ok){
                    ++feasible;wins+=z.valid()&&z.points()>p.points()+1.e-9;
                }else ++exhausted;
            }
        }
    }
    cout<<"enum "<<total<<" valid "<<valid<<" instances "<<count<<" checks feasible "<<feasible<<" empty "<<exhausted<<" gains "<<wins<<'\n';
}
struct Hint{int l,r;double score;};
void run_gap(FILE*f,string name,int j,const Plan&p,const Plan&q,const Plan&prior,int maximum,bool compare){
    int target[N],last[N];
    for(int i=1;i<=n;i++){target[q.a[i]]=i;last[prior.a[i]]=i;}
    for(int mode=0;mode<5;mode++){
        vector<Hint>v;
        for(int i=1;i<=n;){
            int u=i++,delta=target[p.a[u]]-u;
            if(mode==2)while(i<=n&&target[p.a[i]]-i==delta)++i;
            double sc=abs(delta)*sqrt(i-u);
            if(mode==3)sc=abs(last[p.a[u]]-u);
            if(mode==4){
                auto w=[&](int t){auto e=E[p.a[t]][p.a[t+1]];return e.g-.000002*p.g*e.e;};
                sc=-w(u-1)-w(u);
            }
            v.push_back({u,i-1,sc});
        }
        stable_sort(v.begin(),v.end(),[](auto a,auto b){return a.score>b.score;});
        for(int budget:{2,4,6,8,10}){
            if(budget>maximum)continue;
            int k=min(budget,int(v.size()));
            int a[Gap::K],b[Gap::K],len=0;
            for(int i=0;i<k;i++)a[i]=v[i].l,b[i]=v[i].r,len+=b[i]-a[i]+1;
            double truth=-1.e100;
            for(int dense=0;dense<=int(compare);dense++){
                Plan z;
                auto t0=Clock::now();bool ok=sil.solve(p,k,a,b,mode?2:1,dense,z);auto work=us(t0);
                bool valid=false;
                if(ok){
                    assert(structok(z)&&abs(tval(z,p.g)-sil.opt)<1.e-4);
                    valid=z.valid();
                }
                double value=ok?sil.opt:-1.e100;
                if(dense)assert(abs(truth-value)<1.e-5);
                else truth=value;
                double gain=valid?max(0.,z.points()-p.points()):0.;
                fprintf(f,"%s,%d,%d,%d,%d,%d,%d,%d,%d,%lld,%lld,%lld,%lld,%lld,%.12f,%.12f\n",
                    name.c_str(),j,mode,budget,dense,k,len,int(ok),int(valid),sil.record,sil.examined,sil.before,sil.combinations,work,q.points()-p.points(),gain);
            }
        }
    }
}
void all(int argc,char**argv){
    int maximum=atoi(argv[1]);bool compare=atoi(argv[2]);FILE*f=fopen(argv[3],"w");assert(f);
    fprintf(f,"case,j,mode,budget,dense,k,len,ok,valid,labels,trials,before,offers,ns,target,gain\n");
    for(int i=4;i<argc;i++){
        string file=argv[i],name=file.substr(file.find_last_of("/\\")+1);name.resize(name.size()-4);
        auto rows=load(file);
        for(int t=0;t+1<(int)rows.size();t++)
            run_gap(f,name,t,rows[t].p,rows[t+1].p,rows[max(0,t-1)].p,maximum,compare);
    }
    fclose(f);
}
}
int main(int argc,char**argv){if(argc==2)C::verify_gap(atoi(argv[1]));else C::all(argc,argv);}
