from trial import *
def composed(s):
    h=(HERE/'r19_rank.hpp').read_text()
    u=(HERE/'r19_fit.hpp').read_text()
    s=one(s,'int ix[N],po[N]','\n'+h+'\nint ix[N],po[N]')
    s=one(s,'ix[x]=i;po[i]=','ix[x]=i;Drift::H[i]=Drift::H[i-1]+Drift::guide[x];po[i]=')
    s=one(s,'int u=po[b],v=pp[b];','int u=po[b],v=pp[b],g0=Drift::H[b];')
    s=one(s,'po[k]+=u;pp[k]+=v;','po[k]+=u;pp[k]+=v;Drift::H[k]+=Drift::H[b]-g0;')
    for args in ['a,b,b,d','i-1,i,j-1,j']:
        x='if(active&&h>second-extra)h+=add('+args+','
        s=one(s,x,'if(Drift::c&&h>second-extra-Drift::cap)h+=Drift::change('+args+');'+x)
    s=one(s,'if(f.active&&z>f.highest-f.extra)z+=',r'''if(Drift::c&&z>f.highest-f.extra-Drift::cap)
      z+=D>0?Drift::change(a,b,c,d):Drift::change(n-d,n-c,n-b,n-a);
    if(f.active&&z>f.highest-f.extra)z+=''')
    s=one(s,'void chained(double end){','\n'+u+'\nvoid chained(double end){')
    s=one(s,'if(cpu()+1<end)Signal::calibrate();','if(cpu()+1<end){Signal::calibrate();Drift::fit();}')
    s=one(s,'Flux::capture(progress);','Drift::tick(progress);Flux::capture(progress);')
    return s
def build_paid():
    s=add_mode(composed(build.original('A299').read_text()),'Drift',r'''fprintf(stderr,"Paid %lld %.6f\n",Drift::edges,Drift::timecost);''')
    assert 'OFF_GUIDE' not in s and 'fopen(' not in s
    aliases('R19',s,range(9),'A299')
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--make',action='store_true');p.add_argument('--run',action='store_true')
    p.add_argument('--start',type=int,default=48);p.add_argument('--count',type=int,default=16)
    p.add_argument('--time',type=float,default=2.2);p.add_argument('--slots',type=int,default=3)
    p.add_argument('--label',default='r19');p.add_argument('--until')
    p.add_argument('--modes',default='0,1,2,3,4,5,6,7,8');p.add_argument('--indices',default='2,3')
    o=p.parse_args()
    if o.make:build_paid()
    if o.run:
        jobs=design(['R19_'+v for v in o.modes.split(',')],'dev',o.start,o.count,o.time,list(map(int,o.indices.split(','))))
        execute(o.label,jobs,o.slots,dt.datetime.fromisoformat(o.until).timestamp() if o.until else None,False)
    compare(o.label)
