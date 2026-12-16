from coupon import *
def integration():
    s=parent()
    pre='namespace Port{int mode;double spent;long long calls,generated,used,multi,accepted,records;}\n'
    s=one(s,'void chained(double end){',code()+'\n'+pre+'void chained(double end){')
    s=one(s,'pickedBackup=false;for(int k=0;k<depth;++k){','pickedBackup=false;\n'+(HERE/'integrate.inc').read_text()+'\nfor(int k=0;k<depth;++k){')
    s=one(s,'book.undo();if(Learn::count)','if(jumped&&bestVal>record)++Port::records;book.undo();if(Learn::count)')
    s=one(s,'cur=keep;if(kbest!=orig)','cur=keep;if(jumped)++Port::accepted;if(kbest!=orig)')
    s=one(s,'int main(){read();','int main(){scanf("%lf%llu%d",&LIMIT,&seed,&Port::mode);read();')
    s=one(s,'auto& res=feasible?best:cheap;',r'fprintf(stderr,"%.4f %.5f %lld %lld %lld %lld %lld %lld %lld %lld %lld\n",cpu(),Port::spent,Port::calls,Port::generated,Port::used,Port::multi,Port::accepted,Port::records,chains,steps,scanned);auto& res=feasible?best:cheap;')
    return '#define CALENDAR_ASSERT\n'+s
def summary(label):
    rows=readcsv(HERE/(label+'.csv'))
    for mode in sorted(set(int(r['mode']) for r in rows)):
        a=np.array([list(map(float,r['err'].split())) for r in rows if int(r['mode'])==mode])
        print(mode,'sum',np.round(a.sum(axis=0),4))
if __name__=='__main__':summary(sys.argv[1])
