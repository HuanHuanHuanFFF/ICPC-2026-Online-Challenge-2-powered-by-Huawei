#define C15_HEADER
#include "project.cpp"
namespace C{
void masked(FILE*f,string name,int j,const Plan&p,const Plan&q){
    int a[N],b[N],keys[N],top[N];
    for(int i=1;i<=n;i++){a[p.a[i]]=i;b[q.a[i]]=i;top[i]=p.a[i];}
    stable_sort(top+1,top+n+1,[&](int x,int y){return abs(a[x]-b[x])>abs(a[y]-b[y]);});
    ll o=0,w=0;
    for(int i=1;i<=n;i++){o+=V[i].o;w+=V[i].p;}
    mt19937 rnd(3047793+j);
    int random[N];copy_n(p.a+1,n,random+1);shuffle(random+1,random+n+1,rnd);
    for(int arm=0;arm<17;arm++){
        Plan donor=p,z;
        int known=0;
        if(!arm){donor=q;known=n;}
        if((arm>=1&&arm<=6)||arm==15){
            int k=arm==15?8:1<<(arm-1);
            int taken[N]={};
            fill_n(donor.a+1,n,0);
            for(int i=1;i<=min(k,n);i++){
                int x=(arm==15?random:top)[i];
                donor.a[b[x]]=x;taken[x]=1;
            }
            for(int i=1,h=1;i<=n;i++)if(!donor.a[i]){
                while(taken[p.a[h]])++h;
                donor.a[i]=p.a[h++];
            }
            known=min(k,n);
        }
        if((arm>=7&&arm<=14)||arm==16){
            for(int x=1;x<=n;x++){
                if(arm<=9){
                    int h=8<<(2*(arm-7));
                    keys[x]=(b[x]-1)/h;
                    known+=keys[x]!=(a[x]-1)/h;
                }else if(arm<=12){
                    int d=(b[x]>a[x])-(b[x]<a[x]);
                    keys[x]=a[x]+d*(4<<(2*(arm-10)));
                    known+=d!=0;
                }else if(arm<=14){
                    double price=double(V[x].o*w-V[x].p*o)/n/max(1.,double(o)*w/n/n);
                    keys[x]=a[x]+int(price*(arm==13?8:24));
                }else{
                    keys[x]=a[x]+int(rnd()%33)-16;
                }
            }
            stable_sort(donor.a+1,donor.a+n+1,[&](int x,int y){return keys[x]<keys[y];});
        }
        auto st=Clock::now();
        bool ok=original.solve(p,donor,3,z);
        auto ns=us(st);
        assert(ok&&structok(z));
        double d=z.valid()?max(0.,z.points()-p.points()):0.;
        fprintf(f,"%s,%d,%d,%d,%d,%lld,%d,%.12f,%.12f\n",name.c_str(),j,arm,known,original.activity,ns,int(z.valid()),q.points()-p.points(),d);
    }
}
}
int main(int argc,char**argv){
    FILE*f=fopen(argv[1],"w");assert(f);
    fprintf(f,"case,j,arm,pieces,active,ns,valid,target,gain\n");
    for(int i=2;i<argc;i++){
        string file=argv[i],name=file.substr(file.find_last_of("/\\")+1);name.resize(name.size()-4);
        auto v=C::load(file);
        for(int j=0;j+1<(int)v.size();j++)C::masked(f,name,j,v[j].p,v[j+1].p);
    }
    fclose(f);
}
