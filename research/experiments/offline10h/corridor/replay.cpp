#define C15_HEADER
#include "project.cpp"
#undef C15_HEADER
namespace C {
struct Moment{
    Plan p[4];
    int id,depth,accepted;
    double progress;
};
vector<Moment> readmoments(string file){
    FILE*f=fopen(file.c_str(),"rb");assert(f);
    vector<Moment> samples;
    while(true){
        int id;read1(f,id);if(id<0)break;
        Moment a;a.id=id;
        int have;double temp,edge;
        read1(f,a.depth);read1(f,a.accepted);read1(f,have);
        read1(f,a.progress);read1(f,temp);read1(f,edge);
        for(int j=0;j<4+have;j++){
            Plan q;double v;read1(f,v);
            for(int k=1;k<=n;k++){uint16_t x;read1(f,x);q.a[k]=x;}
            q.assess();assert(q.valid()&&abs(v-q.value())<1.e-10);
            if(j<4)a.p[j]=q;
        }
        samples.push_back(a);
    }
    fclose(f);return samples;
}
struct Replay{
    int calls=0,wins=0,repeats=0;
    long long time=0;
    double earned=0.,second=0.;
    bool mix(Plan&root,const Plan&donor,bool repeat=false){
        if(equal(root.a+1,root.a+n+1,donor.a+1))return false;
        Plan a,b;
        auto tick=Clock::now();
        td.solve(root,donor,a);td.solve(donor,root,b);
        double first=root.value();auto better=[&](const Plan&q){
            if(q.c<=B&&q.value()>root.value()+1.e-14)root=q;
        };
        better(donor);better(a);better(b);
        time+=us(tick);++calls;
        assert(root.valid());
        if(root.value()>first+1.e-14){
            double add=100.*(exp(root.value())-exp(first))/(Q+100000.*(n-1));
            if(repeat)++repeats,second+=add;else ++wins,earned+=add;
            return true;
        }
        return false;
    }
};
void sim(const string&file,const string&folder,FILE*f){
    string tag=file.substr(file.find_last_of("/\\")+1);tag.resize(tag.size()-4);
    auto v=load(folder+"/"+tag+".bin");
    auto tape=readmoments(file);
    ifstream ends(file.substr(0,file.size()-4)+".log");Plan terminal;
    for(int i=1;i<=n;i++)ends>>terminal.a[i];terminal.assess();assert(terminal.valid());
    for(int mode=0;mode<12;mode++){
        bool back=mode>=8;
        Replay ops;
        Plan best=back?terminal:tape[0].p[3];
        double highest=best.value();
        for(int j=0;j<(int)tape.size();j++){
            auto&s=tape[back?tape.size()-1-j:j];
            auto&p=s.p;
            if(p[3].value()>best.value())best=p[3];
            if((mode==7||mode==11)&&j%4)continue;
            int variant=back?mode-8:mode;
            Plan base=(mode==0?p[3]:mode==8?terminal:best);
            Plan previous=base;
            bool win=ops.mix(base,p[0]);
            if(variant==2||variant==4){
                if(win){
                    ops.mix(base,p[0],true);
                    ops.mix(base,previous,true);
                }
            }
            if(variant==3||variant==4||variant==5){
                if(!s.accepted||variant!=5){ops.mix(base,p[1]);ops.mix(base,p[2]);}
            }
            if(variant==6){
                ops.mix(base,p[3]);ops.mix(base,p[1]);ops.mix(base,p[2]);ops.mix(base,p[0]);
            }
            if(base.value()>best.value())best=base;
        }
        double paid=best.points(),base=terminal.points();
        int nominal=ops.calls;
        long long ns=ops.time;
        if(!back){
            Plan x=best;
            ops.mix(best,terminal,true);
            ops.mix(best,x,true);
        }
        fprintf(f,"%s,%d,%d,%d,%d,%d,%lld,%.11f,%.11f,%.11f,%.11f,%.11f\n",
            tag.c_str(),mode,int(tape.size()),nominal,ops.wins,ops.repeats,ns,ops.earned,ops.second,base,max(0.,paid-base),max(0.,best.points()-base));
    }
}
}
int main(int argc,char**argv){
    FILE*f=fopen(argv[2],"w");assert(f);
    fprintf(f,"case,arm,samples,calls,wins,repeats,ns,earned,second,base,pre,after\n");
    for(int i=3;i<argc;i++)C::sim(argv[i],argv[1],f);
    fclose(f);
}
