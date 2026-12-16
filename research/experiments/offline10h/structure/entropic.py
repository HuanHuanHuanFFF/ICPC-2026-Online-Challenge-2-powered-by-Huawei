from trials import *
def attach(s,header):
    s=one(s,'namespace Learn',header+'\nnamespace Learn')
    s=one(s,'reset();initW();Learn::init();','reset();initW();Bridge::init();Learn::init();')
    s=one(s,'x[i]=int(out[i]),y[i]=int(in[i]);','x[i]=int(out[i]),y[i]=int(in[i]);Bridge::adjust(x,y);')
    s=one(s,'notes[count++]={x,y,prior[x][y],value};','notes[count++]={x,y,prior[x][y]+Bridge::offset[x]-Bridge::offset[y],value};')
    s=one(s,'int main(){read();','int main(){scanf("%lf%llu%d",&LIMIT,&seed,&Bridge::mode);read();')
    return one(s,'auto& res=feasible?best:cheap;',r'fprintf(stderr,"%.5f %.5f %d %d %d %.8f %.8f %.8f %lld %lld %lld\n",cpu(),Bridge::m.spent,Bridge::m.ready,Bridge::m.arcs,Bridge::m.updates,Bridge::m.first,Bridge::m.last,Bridge::m.worst,chains,steps,scanned);auto& res=feasible?best:cheap;')
def setup():
    h=(HERE/'bridge.hpp').read_text()
    h=one(h,'int mode;','int mode,offset[N];')
    h=one(h,'a[i]+=d;b[i]-=d;','offset[i]=-d;a[i]+=d;b[i]-=d;')
    return h
def build():
    h=one(setup(),'m.prepare(.25,10,','m.prepare(.25,20,')
    return attach(parent(),h)
def report(label):
    rows=readcsv(HERE/(label+'.csv'))
    for mode in sorted(set(int(r['mode']) for r in rows)):
        a=np.array([list(map(float,r['err'].split())) for r in rows if int(r['mode'])==mode])
        print(mode,'means',np.round(a.mean(axis=0),5))
if __name__=='__main__':report(sys.argv[1])
