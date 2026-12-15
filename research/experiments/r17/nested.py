"""Independent test of Q6 on actual V166 endpoints, including the original cut policies."""
from pathlib import Path
import json,subprocess as sp,sys,shutil,ctypes,hashlib
if 'child' in sys.argv:
    assert ctypes.windll.kernel32.SetProcessAffinityMask(ctypes.c_void_p(-1),0xc000)
    sp.run(['g++','-O3','-std=gnu++23','-Wl,--stack,33554432','nested.cpp','-o','nested.exe'],check=True)
    for x in sorted(Path('.').glob('*.in')):
        z=sp.run(['./nested.exe'],input=x.read_bytes()+b'\n'+x.with_suffix('.out').read_bytes(),stdout=sp.PIPE,timeout=45,check=True)
        for s in z.stdout.splitlines():print(x.name,s.decode(),flush=True)
    sys.exit()
from prepare import a,r,d,sha,source
sys.path.insert(0,str(r.parent/'r15'))
from box import launch,wait
def prep(w):
    pilot=(r/'main/q6/pilot.cpp').read_text(encoding='utf8')
    raw=pilot[:pilot.index('int main(')]+'''
int main(){
 init();
 int l0;cin>>n>>l0>>B;
 for(int i=0;i<n;i++){double q;int v;cin>>q>>O[i]>>P[i]>>v;Q+=q;C0+=P[i]*l0+O[i]*v;}
 for(int i=0;i<n;i++)for(int j=0;j<n;j++)cin>>S[i][j];
 for(int i=0;i<n;i++)for(int j=0;j<n;j++)cin>>R[i][j];
 int m;cin>>m;while(m--){int x,y;cin>>x>>y;arc(x-1,y-1);}
 for(int i=0;i<n;i++){cin>>L[i]>>H[i];--L[i];--H[i];}
 V v(n);for(auto&x:v){cin>>x;--x;}
 auto z=eval(v);assert(z.c<=B);double beta=Q+z.g;
 m=min(48,n/3);int dd=4;
 for(int style=0;style<2;style++){
 rng.seed(27131+style);
 for(int rep=0;rep<10;rep++){
 auto t=TM::now();
 V cuts=style?focusCuts(v,m,style):makeCuts(v,m,rep%2==0);
 double cutms=ms(t);
 for(int mode=0;mode<4;mode++){
   auto st=TM::now();
   auto solve=make_unique<Solver>(v,cuts,dd,beta,1.,false,mode);
   auto res=solve->run();double dt=ms(st)+cutms;
   auto emit=[&](const V&ans,int k,double lin){
    auto y=eval(ans);
    ll far,near;int rev=taskrev(v,ans,far,near);assert(far+near==z.c-y.c);
    double gain=100*(exp(y.f())-exp(z.f()))/(Q+100*(n-1));
    cout<<setprecision(12)<<style<<" "<<rep<<" "<<k<<" "<<dt<<" "<<gain<<" "<<(y.c<=B)<<" "<<lin<<" "<<rev<<" "<<res.depth<<endl;
   };
   emit(res.sol,mode,res.gain);if(mode==0)emit(res.one,4,res.oneGain);
 }
 }
 }
}
'''
    (w/'nested.cpp').write_text(raw,encoding='utf8')
    shutil.copyfile(__file__,w/'nested.py')
    parent=d/'R17E2/run/eval0002'
    report=json.loads((parent/'report.json').read_bytes())
    assert report['sha256']==sha(source(166))==sha(parent/'candidate.cpp')
    for j,t in enumerate(report['runs']):
        assert t['status']=='valid'
        f=r.parent/t['case'];assert sha(f)==sha(d/'runtime/build/cf2291'/f.name)
        shutil.copyfile(f,w/f.name)
        shutil.copyfile(parent/f'full-{j}-0.out',w/f.with_suffix('.out').name)
i,o,p=launch(sys.argv[1],['nested.py','child'],prep)
with (a/(sys.argv[1]+'.csv')).open('x') as f:
    print('case,style,rep,mode,ms,delta,legal,linear,far,depth',file=f)
    for line in o:print(','.join(line.decode().split()),file=f,flush=True)
ret=wait(p);assert ret==0,hex(ret)
