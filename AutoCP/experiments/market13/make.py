from exp import *

def file(name):
    return (src/name).read_text(encoding='utf-8')

def field(t):
    t=patch(t,'int blocked[N], epoch;','int blocked[N], epoch;\n'+file('field.hpp'))
    t=patch(t,'    }\n}\n\n// 欠边是第一个','    }\n    if(marketMode)market::prices(best);\n}\n\n// 欠边是第一个')
    return t

def slot(t):
    t=patch(t,'int blocked[N], epoch;','int blocked[N], epoch;\n'+file('slotbid.hpp'))
    t=patch(t,'    }\n}\n\n// 欠边是第一个','    }\n    if(marketMode)market::prices(best);\n}\n\n// 欠边是第一个')
    t=patch(t,'        float credit=max({left.credit,mid.credit,right.credit});',r'''
        left.credit=market::credit(x,j,p,left.credit);
        mid.credit=market::credit(z,i,p+r-q,mid.credit);
        right.credit=market::credit(y,k,r,right.credit);
        float credit=max({left.credit,mid.credit,right.credit});''')
    return t

def clear(t):
    t=patch(t,'int blocked[N], epoch;','int blocked[N], epoch;\n'+file('clearing.hpp'))
    t=patch(t,'    unitCost=1.0/(budget*edgeScale);','    clearing::init();\n    unitCost=1.0/(budget*edgeScale);')
    t=patch(t,'    Move branch[4]{};', '    Move branch[4]{};\n    bool lazy=false;')
    t=patch(t,'            close={gain,p,q,r,0};',r'''        {
            if(lazy&&!clearing::legal(p,q,r))return;
            close={gain,p,q,r,0};
        }''')
    t=patch(t,'            int h=credit==left.credit?p:credit==mid.credit?p+r-q:r;',r'''            if(lazy&&!clearing::legal(p,q,r))return;
            int h=credit==left.credit?p:credit==mid.credit?p+r-q:r;''')
    t=patch(t,'bool reachPorts;',file('clearsearch.hpp')+'\nbool reachPorts;')
    t=patch(t,'''        if(!width && reachPorts){''','''        if(!width&&marketMode&&reachPorts){
            clearing::cross(node.h,extent,take);
        }else if(!width && reachPorts){''')
    return t

def harness(t,probe='probe.hpp'):
    t=patch(t,'} // namespace defect',file(probe)+'\n} // namespace defect')
    t=t[:t.index('int main()')]+file('fork.cpp')
    t=patch(t, '    for(int k=4;', '    vector<int> restoreA[N],restoreB[N];\n    for(int i=1;i<=n;++i)restoreA[i]=goodNext[i],restoreB[i]=goodPrev[i];\n    for(int k=4;')
    return patch(t,'        best=cur=a;', '        for(int i=1;i<=n;++i)goodNext[i]=restoreA[i],goodPrev[i]=restoreB[i];\n        best=cur=a;')

def dev(name,t,probe='probe.hpp'):
    gen(name,harness(t,probe))
    build(name)

if __name__=='__main__':
    from log import branch
    if sys.argv[1]=='field':
        dev('field',field(code()))
        branch('field_probe','field','01',-1,[0,1,2,3,4])
        branch('field_fork','field','01',.78,[0,1,2,3,4])
        branch('ports_fork','field','01',1.1,[0,3,13,15],cases[:2],rounds=2)
    if sys.argv[1]=='slot':
        dev('bid',slot(code()),'debtprobe.hpp')
        branch('bid_probe','bid','01',-1,[0,1,2,3,4,5])
        branch('bid_fork','bid','01',.68,[0,1,2,3,5])
    if sys.argv[1]=='clear':
        dev('clear',clear(code()))
        branch('clear_fork','clear','01',1.15,[0,1,2,3,4,5],cases[:2],rounds=3)
