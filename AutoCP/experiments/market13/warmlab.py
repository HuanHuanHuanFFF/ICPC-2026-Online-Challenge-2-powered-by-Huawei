from make import *
from log import branch
def warm(t):
    t=patch(t, 'int blocker[N],ref;', 'int blocker[N],ref;\n'+file('warm.hpp'))
    t=patch(t,'    price();\n    int spread','    price();\n    priced=-1;\n    int spread')
    t=patch(t,'        if(abs(ref-cur.quality)>.009*max(1,cur.quality)) price();','''        if(waiverMode){
            if(t-priced>=.042||abs(ref-cur.quality)>.009*max(1,cur.quality)){
                price();waiver(t);
            }
        }else if(abs(ref-cur.quality)>.009*max(1,cur.quality))price();''')
    return t
def lab():
    t=warm(code())
    tail=file('fork.cpp')
    a=tail.index('    ifstream f(argv[1]);')
    z=tail.index('    double freedom=')
    tail=tail[:a]+'''    chainPath::solve(false,76,elapsed()+.5);
    chainPath::solve(true,76,elapsed()+.5);
    Route a=best;
'''+tail[z:]
    tail=tail.replace('defect::marketMode','twin::waiverMode')
    tail=patch(tail,'            defect::probe();','            abort();')
    tail=patch(tail,'''            if(broad||w)defect::campaign(t+period*.76,w);
            else defect::tide(t+period*.76,w);
            double mid=points();
            defect::surge(t+period,w);''','''            twin::run(t+period*.565);
            double mid=points();
            if(broad||w)defect::campaign(t+period*.92,w);
            else defect::tide(t+period*.92,w);
            defect::surge(t+period,w);''')
    gen('warm',t[:t.index('int main()')]+tail)
    build('warm')
    branch('warm_dev','warm','0',1.6,[0,1,2,3,4,5],cases[:10])
if __name__=='__main__':lab()
