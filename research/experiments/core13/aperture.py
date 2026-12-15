"""Cap transport by the number of reversed task pairs. A rotation by
lengths u,v reverses exactly u*v pairs. Compare with the rectangular cap."""
from assemble import replace,raw
from pathprobe import prefix
import sys

def build():
    s=prefix('v16')
    s=replace(s,'int hintOutside[2][N];','''int hintOutside[2][N],policy,area;
long long trials,expanded,landed,depth,foot;''')
    s=replace(s,'    int high=min(space-1,extent),room=extent,seen=1;',
                  '    int high=min({space-1,extent,area}),room=extent,seen=1;')
    s=replace(s,'int last=min(room,space-d);','int last=min({room,space-d,area/d});')
    s=replace(s,'        if(h-p>thin) end=min(end,h+thin);',
                '        if(h-p>thin) end=min(end,h+thin);\n        end=min(end,h+area/(h-p));')
    s=replace(s,'    Pending live[4*maxNodes];','    ++trials;\n    Pending live[4*maxNodes];')
    s=replace(s,'        if(style==1){',r'''        area=500000;
        ++expanded;
        if(policy&&!width&&(!style||policy>=8)){
            bool full=!(at%4);
            int cap=extent>0?(full?(extent>14?67:29):7):110;
            if(policy==1)cap=extent>0?cap:500000;
            if(policy==2)cap=extent<0?224:full?42:10;
            if(policy==3)cap=extent<0?70:full?23:6;
            if(policy==4)cap=extent<0?145:full?86:26;
            if(policy==5)cap=extent<0?(at?73:353):full?45:10;
            if(policy==6)cap=extent<0? (full?450:48) : full?80:12;
            if(policy==7)cap=at?12:extent>0?70:300;
            if(policy==8)cap=extent<0?215:full?80:10;
            if(policy==9)cap=extent<0?115:full?55:8;
            if(policy==10)cap=extent<0?53:full?27:6;
            area=cap;
            if(policy==1&&extent<0)neighbors(node.h,extent,take);
            else neighbors(node.h,min(n,cap),take);
            if(style&&(!at||policy==8))fillPorts(node.h,take,4,4,4);
        }else if(style==1){''')
    s=replace(s,'            return tree[tail].depth+1;',r'''
            ++landed;depth+=tree[tail].depth+1;
            foot+=(finish.q-finish.p)*(finish.r-finish.q);
            for(int p=tail;p;p=tree[p].parent){
                const auto &m=tree[p].edit;
                foot+=(m.q-m.p)*(m.r-m.q);
            }
            return tree[tail].depth+1;''')
    return s+r'''
int main(int,char**argv){
    readInput();prepare();Route start;
    ifstream f(argv[1]);for(int i=1;i<=n;++i)f>>start.a[i];
    if(!f)return 2;
    start.measure();record(start);softBudget=budget;
    globalSearch::priceArcs();chainPath::reverseOrder=true;chainPath::cover();
    using namespace defect;
    int width=schedule().bridgeWidth;
    lens::style=globalSearch::numArcs>.859*n*(n-1)&&chainPath::chains.size()>.55*n&&!width;
    double dur=atof(argv[2]);int mask=atoi(argv[3]);
    for(policy=0;policy<11;++policy)if(mask>>policy&1){
        cur=best=start;bestValue=start.value();seed=0xb5d3995b8d96d5efULL;
        trials=expanded=landed=depth=foot=0;
        orbit(elapsed()+dur,width);
        Route q=best;q.measure();
        if(!rescue13::valid(best)||q.cost>budget||q.cost!=best.cost||q.quality!=best.quality||q.risk!=best.risk)return 3;
        cerr<<policy<<" "<<trials<<" "<<expanded<<" "<<landed<<" "<<depth<<" "<<foot<<"\n";
        for(int i=1;i<=n;++i)cout<<best.a[i]<<(i==n?'\n':' ');
    }
}
'''
if __name__=='__main__':
    with (raw/(sys.argv[1]+'.cpp')).open('x',encoding='utf8') as f:f.write(build())
