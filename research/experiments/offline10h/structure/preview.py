from trials import *
def build():
    s=parent()
    s=one(s,'struct Repair {','namespace Second{bool active;}\nstruct Repair {')
    s=one(s,'const int* limit=spanCap[pick','const int* limit=Second::active?spanCap[5]:spanCap[pick')
    s=one(s,'if(pick(100)<swapprob){','if(Second::active||pick(100)<swapprob){')
    s=one(s,'if(arcMode==2||','if(!Second::active&&(arcMode==2||')
    s=one(s,'pick(100)>=arcExact)){filtered','pick(100)>=arcExact))){filtered')
    s=one(s,'void chained(double end){',(HERE/'preview.hpp').read_text()+'\nvoid chained(double end){')
    s=one(s,'pickedBackup=false;for','pickedBackup=false;Second::Quote pending{};for')
    s=one(s,'Ledger::now=k;r.prepare(wait,k+2<depth,k);r.scan();',r'''Ledger::now=k;r.prepare(wait,k+2<depth,k);
if(k==1&&pending.take){
 ++Second::keeps;
 r.move=pending.move;r.next=pending.next;r.highest=1.;r.second=-1.e100;
}else{r.scan();''')
    s=one(s,'++chordWins;if(k)Site::note','++chordWins;if(!k)Second::decide(r,pending,progress);}if(k)Site::note')
    s=one(s,'int main(){read();','int main(){scanf("%lf%llu%d",&LIMIT,&seed,&Second::mode);read();')
    return one(s,'auto& res=feasible?best:cheap;',r'fprintf(stderr,"%.5f %lld %lld %lld %lld %lld %lld %lld\n",cpu(),Second::probes,Second::changes,Second::keeps,Second::work,chains,steps,scanned);auto& res=feasible?best:cheap;')
if __name__=='__main__':
    for label in sys.argv[1:]:
        rows=readcsv(HERE/(label+'.csv'))
        for k in sorted(set(int(r['mode']) for r in rows)):
            x=np.array([list(map(float,r['err'].split())) for r in rows if int(r['mode'])==k])
            z=x.sum(0)
            print(k,z[1:],'change',z[2]/z[-3],'extra',z[4]/z[-1])
