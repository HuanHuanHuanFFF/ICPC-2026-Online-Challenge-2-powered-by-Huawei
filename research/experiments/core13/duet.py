"""What if the two paid ports must both be excellent?
Perturb the queue only. Closure and ancestor gain use the real scores."""
from pathprobe import prefix
from assemble import replace,raw
from disorder import make as driver
import sys

def change(s):
    s=replace(s,'struct Selector {',r'''int env;
long long trials,states,land,depth,turns,awards,longer;
float factor,level;
struct Selector {''')
    s=replace(s,'''            double priority=gain+sel.discount*max(credit,max(b.credit,c.credit))
                            +sel.temperature*rolls[(sel.cursor++)&16383];''',
              r'''            float lo=min(credit,b.credit),hi=max(credit,b.credit);
            float peak=max(hi,c.credit);
            float mid=min(hi,max(lo,c.credit));
            float pay=env>=10?min(lo,c.credit):mid;
            double priority=gain+sel.discount*peak-factor*max(0.f,pay-level)
                            +sel.temperature*rolls[(sel.cursor++)&16383];''')
    s=replace(s,'    Pending live[4*maxNodes];',r'''    ++trials;
    Pending live[4*maxNodes];''')
    s=replace(s,'        const Node &node=tree[at];',r'''        ++states;
        const Node &node=tree[at];''')
    s=replace(s,'            return tree[tail].depth+1;',r'''            ++land;depth+=tree[tail].depth+1;
            return tree[tail].depth+1;''')
    s=replace(s,'        int target=36;',r'''        int target=36;
        double entry=bestValue;++turns;''')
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
                  '''trials=states=land=depth=turns=awards=longer=0;
        factor=env==0?0:env==1?.28f:env==2?.85f:env==3?2.f:env==4?.6f:env==5?.19f:
            env==6?-.20f:env==7?-.42f:env==8?-.64f:env==9?-.88f:env==10?-.55f:.65f;
        level=env==1||env==2||env==3?.48f:env==4?.24f:env==8||env==9?.56f:env<10?.0f:.17f;''')
    extra=replace(extra,'loopsF<<" "<<treesF<<" "<<acquired<<" "<<recordF<<" "<<farF<<" "<<changedField<<" "<<spentF',
                  'trials<<" "<<states<<" "<<land<<" "<<depth<<" "<<turns<<" "<<awards<<" "<<longer')
    return change(prefix('v17'))+'\n'+extra
if __name__=='__main__':
    with (raw/(sys.argv[1]+'.cpp')).open('x',encoding='utf8')as f:f.write(make())
