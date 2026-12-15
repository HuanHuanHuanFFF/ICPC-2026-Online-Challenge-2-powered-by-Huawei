"""Unchanged first rescue. For still-unsolved instances alternate a long
wide anneal and a short, colder polishing phase. No effect once feasible."""
from assemble import auto,raw,replace
import sys,subprocess as sp,csv

def make():
    s=(auto/'solvers'/'CF2291A-Relay-Search-Astra-V17.cpp').read_text(encoding='utf8')
    s=replace(s,'void anneal(Route s, double until, double heat, double penalty, bool costOnly) {',
              'int cold;\ndouble decay=3.7;\nvoid anneal(Route s, double until, double heat, double penalty, bool costOnly) {')
    s=replace(s,'        double temp = heat * exp(-3.7 * progress);','        double temp = heat * exp(-decay * progress);')
    s=replace(s,'''        anneal(cheapest, min(timeLimit, elapsed() + 0.20),
               costScale * (run % 2 ? 9 : 2), 0, true);''',r'''        double span=.20,heat=run%2?9:2;
        if(run&&cold){
            bool deep=run%2;
            if(cold==1)span=deep?.88:.16,heat=deep?3.5:.24,decay=deep?5.9:4.0;
            if(cold==2)span=1.64,heat=5.,decay=6.;
            if(cold==3)span=deep?.54:.17,heat=deep?1.:.1,decay=5.3;
            if(cold==4)span=.35,heat=run%3==0?2.:run%3==1?.45:.075,decay=3.3;
            if(cold==5)span=.63,heat=run%3==0?16.:run%3==1?5.:1.8,decay=4.7;
            if(cold==6)span=.11,heat=run%3==0?.35:run%3==1?1.2:.06,decay=4.;
        }
        anneal(cheapest,min(timeLimit,elapsed()+span),costScale*heat,0,true);''')
    s=replace(s,'int main() {\n    readInput();','int main(int,char**argv) {\n    cold=atoi(argv[1]);readInput();')
    s=replace(s,'    optimizeRoute();','    return;')
    s=replace(s,'    const auto &ans = best.cost <= budget ?',r'''    cerr<<elapsed()<<" "<<cheapest.cost<<" "<<budget<<"\n";
    const auto &ans = best.cost <= budget ?''')
    return s.replace('decay','coolingRate')

if __name__=='__main__':
    d=raw/sys.argv[1];d.mkdir()
    src=d/'test.cpp';exe=d/'test.exe';b=raw.parent
    src.write_text(make(),encoding='utf8')
    sp.run(['g++','-std=gnu++23','-O2',src,'-o',exe],check=True)
    inputs=sorted((b/'rescue13').glob('tight-*.in'))
    if len(sys.argv)>2:inputs=[x for x in inputs if x.stem.split('-')[-1]in sys.argv[2:]]
    with (d/'data.csv').open('w',newline='')as f:
        w=csv.writer(f);w.writerow(['case','mode','time','over'])
        for i,file in enumerate(inputs):
            for m in range(7)[::1 if i%2==0 else -1]:
                dest=d/f'{file.stem}.{m}.out'
                with file.open('rb')as inp,dest.open('wb')as out:
                    t,x,y=sp.run([exe,str(m)],stdin=inp,stdout=out,check=True,stderr=sp.PIPE,timeout=6).stderr.split()
                over=int(x)-int(y)
                r=sp.run([b/'score.exe',file,dest],capture_output=True,timeout=10)
                if over>0:assert r.returncode==1 and b'valid: no' in r.stdout
                else:assert not r.returncode and b'valid: yes' in r.stdout
                w.writerow([file.stem,m,float(t),over]);f.flush()
                print(file.stem,m,t.decode(),over,flush=True)
