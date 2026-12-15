"""Only pre-feasibility, on the existing public development budgets mined
by rescue13. Cost-only twin rotations use the same legality and prefix data."""
from assemble import replace,auto,raw,header
import argparse,subprocess as sp,csv,time,os

def inject(s):
    s=replace(s,'    if(cur.cost+dc>budget)return;\n    int g=0,s=0;',
                 '    if(best.cost<=budget&&cur.cost+dc>budget)return;\n    int g=0,s=0;')
    s=replace(s,'void optimizeRoute() {',header('core13/smith.hpp')+r'''int money;
void seekBudget(int run,double until){
    using namespace twin;
    cur=cheapest;
    refresh(1,n);
    for(int i=0;i<32768;++i)jit[i]=float(-log(-log((i+.5)/32768.)));
    double now=elapsed(),begin=now;
    twin::beta=1.f/budget;
    double heat=run==1?1.5:run%3==0?.43:run%3==1?3.2:.16;
    if(money==3)heat*=.32;
    if(money==4)heat*=2.7;
    while(now<until){
        temperature=costScale*heat*exp(-4.6*(now-begin)/(until-begin));
        for(int i=0;i<128;++i){
            int v=rnd(15);
            int r=v==0?min(n,132):v<3?56:v<6?25:v<11?12:6;
            if(money==2)r=min(r,18);
            if(money==5&&v<5)r=n;
            if(money==6&&v<6)propose(temperature,0,true);
            else draw(1+rnd(n-1),r,r);
            if(best.cost<=budget)return;
        }
        now=elapsed();
    }
}

void optimizeRoute() {''')
    s=replace(s,'        anneal(cheapest, min(timeLimit, elapsed() + 0.20),',
              '''        if(money>=8){
            if(!run||money>=10)drop(min(timeLimit,elapsed()+.04));
            if(best.cost<=budget)break;
        }
        if(run>0&&money&&(money!=7||run%2)&&money!=8&&money!=10)seekBudget(run,min(timeLimit,elapsed()+.17));
        else anneal(cheapest, min(timeLimit, elapsed() + 0.20),''')
    s=replace(s,'        if (best.cost > budget) bandDP(cheapest, 6, true);',
              '''        if(money>=8&&best.cost>budget)drop(min(timeLimit,elapsed()+.04));
        if (best.cost > budget) bandDP(cheapest, 6, true);''')
    return s

def run():
    p=argparse.ArgumentParser()
    p.add_argument('tag')
    p.add_argument('--cases',nargs='+',default=['cluster','mix','sparse','fixed','chains'])
    p.add_argument('--modes',nargs='+',type=int,default=[0,1,2,3,4,5,6,7])
    p.add_argument('--cap',type=float,default=4.2)
    a=p.parse_args()
    d=raw/a.tag;d.mkdir()
    b=raw.parent
    s=inject((auto/'solvers'/'CF2291A-Relay-Search-Astra-V17.cpp').read_text(encoding='utf8'))
    s=replace(s,'int main() {\n    readInput();','int main(int,char**argv) {\n    money=atoi(argv[1]);readInput();')
    s=replace(s,'    optimizeRoute();','    return;')
    s=replace(s,'    const auto &ans = best.cost <= budget ?',r'''    cerr<<elapsed()<<" "<<cheapest.cost<<" "<<budget<<"\n";
    const auto &ans = best.cost <= budget ?''')
    s=replace(s,'timeLimit = min(4.20, 0.40 + 0.034 * n);',f'timeLimit = min({float(a.cap)}, 0.40 + 0.034 * n);')
    src=d/'test.cpp';exe=d/'test.exe'
    src.write_text(s,encoding='utf8')
    sp.run(['g++','-std=gnu++23','-O2',src,'-o',exe],check=True)
    with (d/'table.csv').open('w',newline='')as f:
        writer=csv.writer(f);writer.writerow('name mode ok time cheap budget over'.split())
        for idx,name in enumerate(a.cases):
            path=b/'rescue13'/('tight-bench0-'+name+'.in')
            if not path.is_file():path=b/'rescue13'/('tight-'+name+'.in')
            for mode in a.modes[::1 if idx%2==0 else -1]:
                ans=d/f'{name}.{mode}.out'
                with path.open('rb')as inp,ans.open('wb')as out:
                    r=sp.run([exe,str(mode)],stdin=inp,stdout=out,stderr=sp.PIPE,check=True,timeout=6)
                t,cost,limit=map(float,r.stderr.decode().split())
                check=sp.run([b/'score.exe',path,ans],capture_output=True,timeout=10)
                if cost<=limit:assert check.returncode==0 and b'valid: yes' in check.stdout
                else:assert check.returncode==1 and b'valid: no' in check.stdout
                writer.writerow([name,mode,int(cost<=limit),t,int(cost),int(limit),int(cost-limit)])
                f.flush()
                print(name,mode,t,int(cost-limit),flush=True)
if __name__=='__main__':run()
