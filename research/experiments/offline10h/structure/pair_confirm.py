"""Fixed independent synthetic panel for first-pair decisions on V208."""
from trials import *
from pair_release import parent_release
from lookfast import integrate
from paid import report as compare

def sampling():
    out=[]
    (WORK/'inputs').mkdir(exist_ok=True)
    for j,q in enumerate(cases.DEV.split()):
        family,n=q.split(':')
        n=int(n)-(7+13*j%23)
        seed=876003401+7919*j
        c=f'structP31-{family}{n}'
        p=fn(c);w=Path(str(p)+'.witness')
        if not p.exists():
            bench.mkcase(family,n,seed,p)
            for a in [p,w]:a.write_bytes(a.read_bytes().replace(b'\r\n',b'\n'))
        z=bench.parse(p)
        test=bench.inspect(z,w.read_text())
        assert z.n==n and 0<z.B<=10**15 and len(z.edges)<=5000 and test['status']=='ok'
        out.append(dict(case=c,family=family,n=n,m=len(z.edges),seed=seed,budget=z.B,
                        source=sha(Path(bench.__file__)),numpy=np.__version__,input_sha=sha(p),witness=sha(w)))
    dst=HERE/'confirm-input.csv'
    if dst.exists():
        prior=readcsv(dst)
        assert len(prior)==len(out)
        for a,b in zip(prior,out):
            assert all(a[k]==str(v) for k,v in b.items() if k!='numpy')
    else:writecsv(dst,out)
    return out

def build():
    p=parent_release()
    s=integrate(p.full('V208').decode(),True)
    s=one(s,'namespace FirstPair {','namespace FirstPair {int mode;long long checked,changed,visited;')
    s=one(s,'if(x>=y)return false;','if(x>=y)return false;\n ++checked;')
    s=one(s,'if(!k&&FirstPair::win(r))','if(!k&&FirstPair::test(r))')
    s=one(s,'void chained(double end){',r'''namespace FirstPair {
bool test(Repair& r){
 if(!mode)return false;
 auto stamp=scanned;
 bool q=win(r);visited+=scanned-stamp;
 changed+=q;return q&&mode==1;
}
}
void chained(double end){''')
    s=one(s,'int main(){read();','int main(){scanf("%lf%llu%d",&LIMIT,&seed,&FirstPair::mode);read();')
    return one(s,'auto& res=feasible?best:cheap;',r'fprintf(stderr,"%.5f %lld %lld %lld %lld %lld %lld\n",cpu(),FirstPair::checked,FirstPair::changed,FirstPair::visited,chains,steps,scanned);auto& res=feasible?best:cheap;')

def statistics_panel():
    writecsv(HERE/'confirm-pay.csv',compare('confirm4',[(1,0),(1,2),(2,0)]))
    data=readcsv(HERE/'confirm4.csv')
    for mode in ['0','1','2']:
        rows=[q for q in data if q['mode']==mode]
        assert len(rows)==32
        valid=[q for q in rows if q['status']=='ok']
        z=np.array([list(map(float,r['err'].split())) for r in valid]).sum(0)
        print(mode,'ok',len(valid),'gates',z[1]/z[4],'flips',z[2]/z[4],'overhead',z[3]/z[6],'steps',z[5]/len(valid))
if __name__=='__main__':
    if len(sys.argv)>1 and sys.argv[1]=='inputs':
        print('inputs',len(sampling()))
    else:statistics_panel()
