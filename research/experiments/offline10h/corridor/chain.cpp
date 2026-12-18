#define main C2testMain
#include "test.cpp"
#undef main
namespace C {
struct Context{
    int id,depth;
    Plan a;
    double progress,top,prior,temp,peak;
    vector<int> old[9];
    bool read(FILE*f){
        int N;read1(f,N);if(N<0)return false;assert(N==n);
        read1(f,id);read1(f,progress);read1(f,depth);read1(f,peak);
        read1(f,top);read1(f,prior);read1(f,temp);
        for(int j=1;j<=n;j++){uint16_t x;read1(f,x);a.a[j]=x;}
        a.assess();assert(a.valid()||a.c>B);
        for(auto&v:old){
            uint16_t m;read1(f,m);v.resize(m);int last=0;
            for(int&x:v){uint16_t t;read1(f,t);x=t;assert(last<x&&x<n);last=x;}
        }
        return true;
    }
};
string stem(string f){string x=f.substr(f.find_last_of("/\\")+1);x.resize(x.size()-4);return x;}
double points(double v){return 100.*exp(v)/(Q+100000.*(n-1));}
void probe(int argc,char**argv){
    int cap=atoi(argv[1]),limit=atoi(argv[2]);string folder=argv[3];FILE*log=fopen(argv[4],"w");assert(log);
    fprintf(log,"case,id,progress,depth,arm,valid,d,peak,versusPrior,versusTop,delta,over,global,clip,ns,tests\n");
    mt19937 rnd(627131);
    for(int i=5;i<argc;i++){
        string file=argv[i],tag=stem(file);
        auto rec=load(folder+"/"+tag+".bin");
        FILE*f=fopen(file.c_str(),"rb");assert(f);
        Context c;
        while(c.read(f)){
            double origin=c.a.points(),peak=points(c.peak)-origin,vt=points(c.top)-origin,vp=points(c.prior)-origin;
            for(int a=0;a<12;a++){
                Plan z;vector<int>cuts=c.old[min(a,8)];
                int h=cuts.size();
                bool valid=h>=2&&h<=limit;int clip=0;long long ns=0,tests=0;double dv=0;
                if(valid){
                    auto t0=Clock::now();
                    if(a>=9){
                        // Controls use the size of arm 8. 10/11 keep the same range and outer endpoints.
                        int l=a==9?1:cuts.front(),u=a==9?n-1:cuts.back();
                        vector<int>p(u-l+1);iota(p.begin(),p.end(),l);
                        if(a==11){
                            auto w=[&](int j){
                                Edge e=E[c.a.a[j]][c.a.a[j+1]];
                                return e.g-2.e-6*c.a.g*e.e;
                            };
                            stable_sort(p.begin()+1,p.end()-1,[&](int x,int y){return w(x)<w(y);});
                        }else shuffle(p.begin()+(a==10),p.end()-(a==10),rnd);
                        if(a!=9)swap(p[h-1],p.back());
                        p.resize(h);sort(p.begin(),p.end());cuts.swap(p);
                    }
                    bool b=r.solve(c.a,z,h,cuts.data(),cap);
                    ns=us(t0);clip=r.halt;tests=r.tests;
                    if(b)assert(z.valid()),dv=z.points()-origin;
                }
                double over=valid?max(0.,dv-max(0.,peak)):0;
                double global=valid&&dv>0?max(0.,dv-vt):0;
                fprintf(log,"%s,%d,%.5f,%d,%d,%d,%d,%.10f,%.10f,%.10f,%.10f,%.10f,%.10f,%d,%lld,%lld\n",
                    tag.c_str(),c.id,c.progress,c.depth,a,int(valid),h,peak,vp,vt,dv,over,global,clip,ns,tests);
            }
        }
        fclose(f);
    }
    fclose(log);
}
}
int main(int argc,char**argv){C::probe(argc,argv);}
