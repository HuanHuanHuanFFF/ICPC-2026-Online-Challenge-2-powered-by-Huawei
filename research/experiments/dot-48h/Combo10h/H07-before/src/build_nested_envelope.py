"""Use the exact affine three-track DP as oracle for nonlinear score bounds."""
from pathlib import Path
p=Path('src')
a=(p/'NestedIdeal-live.cpp').read_text()
x=a.index('bool solve(Plan&out,const Row* rows');y=a.index('bool decode(',x)
q=a[x:y].replace('bool solve(Plan&out,const Row* rows,const Plan&a,int kind,double end){',
                 'bool projection(Plan&out,const Row* rows,int K,int G0,double end){')
old=''' const double quality=max(1,a.g),risk=quality*.000002,fee=quality*invB*(kind==1?.65:2.8);
 auto key=[&](const Walk&x){return x.g-risk*x.r-fee*x.c;};'''
assert q.count(old)==1
q=q.replace(old,r''' using Int=__int128_t;
 const Int A=Int(::B)*500000,C=Int(K)*G0*500000,R=Int(::B)*G0;
 auto key=[&](const Walk& x){return x.g*A-x.r*R-x.c*C;};''')
old='||(kind==0?(z.c<b.c||(z.c==b.c&&z.g-risk*z.r>b.g-risk*b.r)):key(z)>key(b)+1.e-9)'
assert q.count(old)==1
q=q.replace(old,'||key(z)>key(b)')
k=q.index(' const Walk* ready=nullptr;');z=q.index(' if(!ready)return false;',k)
q=q[:k]+r'''
 const Walk* ready=nullptr;
 for(const auto& h:entry)if(!ready||key(h)>key(*ready))ready=&h;
'''+q[z:]
old='return out.c==ready->c&&out.g==ready->g&&out.e==ready->r&&shape(out);'
assert q.count(old)==1
q=q.replace(old,r'''if(out.c!=ready->c||out.g!=ready->g||out.e!=ready->r)return false;
 B visited;
 for(int i=1;i<=n;++i){
    const int x=out.a[i];if(x<1||x>n||visited[x]||V[x].l>i||V[x].r<i||(anc[x]&~visited).any())return false;visited.set(x);
 }
 return true;''')
q+=r'''
int boundCuts,certified,upperImproved,overProjection,aborted;
long double lastGap;
bool envelope(Plan&answer,const Row*rows,double end,bool original){
    Plan best=answer;bool hit=original;
    if(!hit){if(!solve(best,rows,answer,0,min(end,cpu()+.015)))return false;hit=true;answer=best;}
    long double upper=1.e90L;
    for(int k:{1,2,4,8}){
       int lo=1,hi=max(1,Q+(n-1)*100000),anchor=max(1,best.g);
       for(int i=0;i<6&&cpu()+.0012<end&&lo<=hi;++i){
          Plan q;const int G0=clamp(anchor,lo,hi);
          if(!projection(q,rows,k,G0,min(end,cpu()+.02))){++aborted;break;}
          ++boundCuts;
          const long double z=log(static_cast<long double>(G0))-1+static_cast<long double>(q.g)/G0-static_cast<long double>(k)*q.c/::B-.000002L*q.e+k-1;
          upper=min(upper,z+1.e-11L);
          if(q.c<=::B&&q.value()>best.value()+1.e-13){best=q;++upperImproved;}
          else if(q.c>::B)++overProjection;
          const long double score=best.g?log(static_cast<long double>(best.g))-static_cast<long double>(best.c)/::B-.000002L*best.e:-1.e60L;
          lastGap=upper-score;
          if(lastGap<=1.e-9L&&best.g){++certified;answer=best;return true;}
          if(q.g==G0)break;
          if(q.g>G0)lo=G0+1;else hi=G0-1;
          anchor=lo+(hi-lo)/2;
          if(!i&&best.g>=lo&&best.g<=hi)anchor=best.g;
       }
    }
    answer=best;return true;
}
'''
a=a[:y]+q+a[y:]
stat=r'''
fprintf(stderr,"NESTBOUND cuts %d certificates %d gains %d over %d stopped %d lastGap %.12Lf\n",
 NestedIdeal::boundCuts,NestedIdeal::certified,NestedIdeal::upperImproved,NestedIdeal::overProjection,NestedIdeal::aborted,NestedIdeal::lastGap);
'''
old=' total+=cpu()-start;return good;'
assert a.count(old)==1
a=a.replace(old,r'''
 if(good&&cpu()+.002<end)envelope(out,rows,end,true);
 total+=cpu()-start;return good;''')
a=a.replace('#ifdef TRACE_CWEIR','#ifdef TRACE_CWEIR'+stat)
(p/'NestedEnvelope-live.cpp').write_text(a)
r=a.split('int main(){',1)[0]+r'''
int main(){read();Plan a,b;for(int i=1;i<=n;++i)a.a[i]=Input::read();a.assess();int p=Input::read(),q=Input::read();
 NestedIdeal::B l,h;for(int i=0;i<p;++i)l.set(Input::read());for(int i=0;i<q;++i)h.set(Input::read());
 NestedIdeal::Row f[3];b=a;bool ok=NestedIdeal::frame(f,a,l,h,p,q)&&NestedIdeal::envelope(b,f,cpu()+.6,false);
 if(!ok)b=a;
'''+stat+r'''
 fprintf(stderr,"NESTSELECT %d %d %d\n",ok,p,q);
 for(int i=1;i<=n;++i)printf("%d%c",b.a[i]," \n"[i==n]);
}
'''
(p/'NestedEnvelope-replay.cpp').write_text(r)
