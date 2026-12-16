"""C58. Spend a fixed number of proposals per input, regardless of its size."""
from unseen import *
def build_short():
    s=(out/'scales.cpp').read_text()
    a=s.index('        for(int model=')
    b=s.index('        fflush(out);',a)
    s=s[:a]+r'''        watch=Clock::now();
        z.load(0,.05,.2);
        struct Pair{
            double low=1.e100,alt=1.e100;
            void add(double x){if(x<low)alt=low,low=x;else alt=min(alt,x);}
            double other(double x)const{return x==low?alt:low;}
        }row[N],col[N],unrow[N],uncol[N];
        vector<int> eligible;
        for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)if(z.allow(i,j)){
            double d=z.w[i][j];row[i].add(d);col[j].add(d);
            if(!taken[i][j])unrow[i].add(d),uncol[j].add(d),eligible.push_back(i*N+j);
        }
        ll compute=us(watch);
        for(int model=0;model<5;model++){
            watch=Clock::now();if(model==4)assert(z.solve());
            vector<pair<double,int>> queue;queue.reserve(eligible.size());
            for(int code:eligible){
                int i=code/N,j=code%N;
                double d=z.w[i][j],base=0.;
                if(model==1)base=.5*(z.w[i][i==n?0:i+1]+z.w[j-1][j]);
                if(model==2)base=.5*(row[i].low+col[j].low);
                if(model==3)base=.5*(min(z.inf,unrow[i].other(d))+min(z.inf,uncol[j].other(d)));
                if(model==4)base=z.u[i]+z.v[j];
                queue.emplace_back(d-base,code);
            }
            assert(queue.size()>=128);
            partial_sort(queue.begin(),queue.begin()+128,queue.end());
            ll elapsed=us(watch);
            for(int k:{8,32,128}){
                int found=0;
                for(int z=0;z<k;z++){
                    int y=queue[z].second;
                    found+=goal[y/N][y%N];
                }
                fprintf(out,"%s,%d,%d,%d,%d,%d,%d,%lld,%lld,%lld\n",tag.c_str(),model,k,int(queue.size()),missing,k,found,setup,compute,elapsed);
            }
        }
'''+s[b:]
    src=out/'shortlist.cpp';src.write_text(s)
    exe=out/'shortlist.exe'
    assert not run(['g++','-std=gnu++23','-O3','-I.',str(src),'-o',str(exe)],22)
    assert not run([str(exe),str(out/'AL262-roots'),str(out/'unseen.txt'),str(out/'shortlist.csv')],20)
def show():
    r=read(out/'shortlist.csv')
    for model in range(5):
        for k in [8,32,128]:
            block=[x for x in r if int(x['model'])==model and int(x['k'])==k]
            assert len(block)==64
            f=[int(x['found']) for x in block]
            print(model,k,sum(f),sum(v>0 for v in f),round(sum(f)/(64*k),5),round(sum(float(x[v]) for x in block for v in ['geometry','compute','rank'])/64.e6,4))
if __name__=='__main__':
    if '--build' in sys.argv:build_short()
    show()
