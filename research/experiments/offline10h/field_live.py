"""T76. Pay for a full one-shot directed bridge field on the V213 incumbent."""
from qview import parent,P
from bench10 import *
def integrate(s):
    p=(HERE/'prospects.hpp').read_text()
    chart=p[p.index('void chart(int kind){'):p.index('f.build();')]+'f.build();\n}\n'
    header=(HERE/'switch_field.hpp').read_text()+r'''
namespace FieldRun{
SwitchField::Field field;
int mode,ready,active,allowed[N][N],count,seen,viable;double c0,time0;
struct Pair {int x,y;double w;};
vector<Pair> keep;
'''+chart+r'''
void tick(double f){
    if(!mode||f<.23)return;
    int sign=0;
    if(!ready){
        double start=cpu();ready=1;c0=cur.g;
        for(int x=1;x<=n;x++){
            for(int k=0;k<topK[x];k++)allowed[x][nbr[x][k]]=1;
            if(V[x].l==1)allowed[0][x]=1;
            if(V[x].r==n)allowed[x][0]=1;
        }
        if(mode!=7)chart(mode<=6?(mode-1)%3:mode==14?2:0);
        for(int x=1;x<=n;x++)for(int p=0;p<min(20,topK[x]);p++){
            int y=nbr[x][p],i=ix[x],j=ix[y];
            if(j==i+1)continue;
            ++seen;double s=Learn::prior[x][y]/edgeScale;
            if(mode!=7){
                auto q=field.query(i,j);
                if(!(q.ratio>0))continue;
                ++viable;
                double c=(q.credit-field.base)/edgeScale;
                double b=(field.mean-q.bill)*c0*invB/edgeScale;
                double v=sqrt(q.variance)*c0*invB/edgeScale;
                if(mode>=4&&mode<=6)s=c+b;
                else if(mode==8)s+=.2*b;
                else if(mode==11)s+=.2*(c+b)-.2*v;
                else if(mode==12)s+=.2*c;
                else if(mode==13)s+=.09*log1p(q.ratio);
                else s+=.2*(c+b);
            }
            keep.push_back({x,y,s});
        }
        auto better=[](const Pair& a,const Pair& b){return a.w>b.w;};
        count=min(64,int(keep.size()));
        if(count<int(keep.size()))nth_element(keep.begin(),keep.begin()+count,keep.end(),better);
        keep.resize(count);time0=cpu()-start;active=1;sign=1;
    }else if(active&&f>=.59){active=0;sign=-1;}
    if(sign){
        int inc=sign*int(lround((mode==9?-.23:mode==10?0.:.23)*edgeScale));
        for(auto a:keep){
            W[a.x][a.y]+=inc;Learn::prior[a.x][a.y]+=inc;
        }
        for(int i=0;i<=n;i++)oldW[cur.a[i]]=W[cur.a[i]][cur.a[i+1]];
    }
}
}
'''
    s=one(s,'void chained(double end){',header+'\nvoid chained(double end){')
    return one(s,'Flux::capture(progress);','if(!(chains&15))FieldRun::tick(progress);Flux::capture(progress);')
def source():
    return harness(integrate(parent()),'FieldRun',stats=r'''fprintf(stderr,"Field %d %d %d %d %.7g\n",FieldRun::seen,FieldRun::viable,FieldRun::field.k,FieldRun::count,FieldRun::time0);''')
if __name__=='__main__':
    a=argparse.ArgumentParser()
    for k in ['make','run']:a.add_argument('--'+k,action='store_true')
    a.add_argument('--variants',default=','.join(map(str,range(15))));a.add_argument('--dev',default='0');a.add_argument('--slots',type=int,default=1)
    a.add_argument('--seconds',type=float,default=2.2);a.add_argument('--label',default='t76')
    p=a.parse_args()
    if p.make:modes('T76',source(),range(15),parent=('V213',P))
    if p.run:
        j=panel(['T76_'+k for k in p.variants.split(',')],dev(*map(int,p.dev.split(','))),p.seconds,[271412617,897531811] if p.label=='t76' else [13174489,103924693])
        execute(p.label,j,p.slots);report(p.label,'T76_0',True)
