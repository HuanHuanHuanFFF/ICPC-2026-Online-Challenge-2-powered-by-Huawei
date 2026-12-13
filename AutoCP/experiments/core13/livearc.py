"""Give surviving paid seams a transient reopening cost, with both signs.
The new unpaid seam is always exempt. Parent branches do not share tags."""
from pathprobe import prefix
from assemble import replace,raw
from disorder import make as driver
import sys

def edit(s):
    s=replace(s,'struct Removed { Arc *edge; float credit; };',r'''
int env;
long long trials,states,land,depth,oldEdge,reopened,turns,awards,longer;
double duty;
struct Removed { Arc *edge; float credit; };''')
    s=replace(s,'    Pending live[4*maxNodes];',r'''    ++trials;
    Pending live[4*maxNodes];''')
    s=replace(s,'        const Node &node=tree[at];',r'''        const Node &node=tree[at];
        ++states;
        struct Keep{Arc *arc;float score;};
        Keep fresh[3*maxNodes];int tags=0;''')
    s=replace(s,'            if(e.gap) ban(e.q+e.gap);',r'''            if(e.gap) ban(e.q+e.gap);
            if(duty!=0.&&!e.gap&&(env!=9||p==at)){
                const auto &x=tree[p].s.a;
                for(int i:{e.p,e.p+e.r-e.q,e.r})if(i!=e.h){
                    int z=x[i],y=x[i+1];
                    if(cur.a[(z?pos[z]:0)+1]!=y)continue;
                    auto &a0=tab[z][y];
                    if(env==7&&a0.credit>.45f)continue;
                    if(env==8&&a0.credit<.35f)continue;
                    fresh[tags++]={&a0,a0.value};
                    a0.value+=duty;
                }
            }''')
    s=replace(s,'        while(size) {',r'''        while(tags){
            auto f=fresh[--tags];f.arc->value=f.score;
        }
        while(size) {''')
    s=replace(s,'            return tree[tail].depth+1;',r'''
            ++land;depth+=tree[tail].depth+1;
            for(int p=tail;p;p=tree[p].parent){
                auto &e=tree[p].edit;
                if(e.gap)continue;
                auto &x=tree[p].s.a;
                for(int j:{e.p,e.p+e.r-e.q,e.r})if(j!=e.h){
                    ++oldEdge;
                    int z=x[j];
                    reopened+=cur.a[(z?pos[z]:0)+1]!=x[j+1];
                }
            }
            return tree[tail].depth+1;''')
    s=replace(s,'        int target=36;',r'''        int target=36;
        ++turns;double entry=bestValue;''')
    s=replace(s,'            double zone=0.59;',r'''            double zone=0.59;
            duty=env==0?0.:env==1?.06:env==2?.21:env==3?.52:env==4?99.:env==5?-.06:env==6?-.18:
                 env==7?.20:env==8?.21:env==9?.25:env==10?(t<zone?-.05:.22):(t<zone?.35:0.);
            if(width)duty=0.;''')
    s=replace(s,'        slice::join(anchor,cur);',r'''        slice::join(anchor,cur);
        if(bestValue>entry+1.e-10){
            ++awards;int changes=0;
            for(int i=0;i<=n;++i)changes+=old[best.a[i]]!=best.a[i+1];
            longer+=changes>=10;
        }''')
    return s
def make():
    d=driver()
    extra=d[d.index('int main(int,char**argv)'):]
    extra=replace(extra,'loopsF=acquired=recordF=farF=treesF=changedField=0;spentF=0.;',
                  'trials=states=land=depth=oldEdge=reopened=turns=awards=longer=0;')
    extra=replace(extra,'loopsF<<" "<<treesF<<" "<<acquired<<" "<<recordF<<" "<<farF<<" "<<changedField<<" "<<spentF',
                  'trials<<" "<<states<<" "<<land<<" "<<depth<<" "<<oldEdge<<" "<<reopened<<" "<<turns<<" "<<awards<<" "<<longer')
    return edit(prefix('v17'))+'\n'+extra
if __name__=='__main__':
    with (raw/(sys.argv[1]+'.cpp')).open('x',encoding='utf8')as f:f.write(make())
