from live import *
import collections
def build():
    source=(here/'geodesic.hpp').read_text()+'\n'+(here/'alternative.hpp').read_text()
    s=first(raw(),'void chained(double end){',source+'\nvoid chained(double end){')
    s=first(s,'int main(){read();','int main(int argc,char**argv){Alter::open(argc,argv);read();')
    s=first(s,'auto& res=feasible?best:cheap;', 'Alter::close();auto& res=feasible?best:cheap;')
    s=first(s,'++rewound;reroute.reverse(book);','if(chains%Alter::period==0)Alter::tap=true,Alter::first=cur;++rewound;reroute.reverse(book);')
    s=first(s,'Learn::sample(r.pivot,val);','Learn::sample(r.pivot,val);if(Alter::tap)Alter::examine(origin,k,progress);')
    s=first(s,'book.undo();if(Learn::count)','book.undo();Alter::finish(kbest);if(Learn::count)')
    compiler(s,'alternative')
def collect(folder):
    loc=out/folder;loc.mkdir(exist_ok=True)
    for p in sorted((old/'cases').glob('dev0-*.in')):
        result=loc/(p.stem+'.csv')
        with p.open('rb') as f:assert not run([str(out/'alternative.exe'),'1.2','197509187','11',str(result)],10,f,result.with_suffix('.log'))
def summarize(folder):
    grouped=collections.defaultdict(collections.Counter)
    for p in sorted((out/folder).glob('dev*.csv')):
        with p.open() as f:
            for line in csv.DictReader(f):
                v={k:float(x) for k,x in line.items()}
                mode=int(v['kind'])
                left,right=v['first'],v['second'];a=[left,v['origin'],v['origin']][mode];b=[right,left,right][mode]
                refs=[max(a,b),max(left,right),max(v['origin'],left,right),v['before'],max(v['peak'],v['origin']),v['greatest']]
                row=grouped[p.stem,mode];row['n']+=1;row['width']+=v['width']
                for j,ref in enumerate(refs):
                    row['win'+str(j)]+=v['score']>ref+1.e-8;row['gain'+str(j)]+=max(0.,v['score']-ref)
    records=[]
    for (case,mode),data in grouped.items():records.append(dict(case=case,mode=mode,**data))
    with open(out/(folder+'-summary.csv'),'w',newline='') as f:
        w=csv.DictWriter(f,fieldnames=list(records[0]),lineterminator='\n');w.writeheader();w.writerows(records)
    for j in range(3):
        totals=collections.Counter()
        for (c,m),v in grouped.items():
            if m==j:totals.update(v)
        print(j,{k:round(v,6) for k,v in totals.items()})
if __name__=='__main__':
    if '--build' in sys.argv:build()
    if '--run' in sys.argv:collect('c31')
    summarize('c31')
