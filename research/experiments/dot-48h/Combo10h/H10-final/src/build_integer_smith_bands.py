"""Fixed membership bands with actual fee layers and an integer exact tangent certificate."""
from pathlib import Path
import re
p=Path('src');a=(p/'UnifiedSmithBands-live.cpp').read_text()
i=a.index('namespace BudgetSmith {');j=a.index('int main(){',i)
x=a[i:j]
def swap(q,r):
    global x
    assert x.count(q)==1,q
    x=x.replace(q,r)
swap('double w,double until,double& bound','int w,double until,__int128& bound')
swap(' const int H=S.H;const double risk=.000002*w;',''' const int H=S.H;
 constexpr ll absent=LLONG_MIN/4;
 auto gain=[&](Edge a)->ll{return 500000LL*a.g-ll(w)*a.e;};''')
swap('vector<double> old(N*H,-1e90),next(N*H,-1e90);old[0]=0.;','vector<ll> old(N*H,absent),next(N*H,absent);old[0]=0;')
swap('vector<double> value(ll(L)*k*H,-1e90);','vector<ll> value(ll(L)*k*H,absent);')
swap('Edge a=E[p][x];const double d=a.g-risk*a.e;','const ll d=gain(E[p][x]);')
swap('double z=old[p*H+r]+d;if(z>value[dest+r]+1.e-9){','if(old[p*H+r]==absent)continue;\n             ll z=old[p*H+r]+d;if(z>value[dest+r]){')
swap('double shift=a.g-risk*a.e;','ll shift=gain(a);')
swap('if(value[z0+r]>-1.e80){','if(value[z0+r]!=absent){')
swap('double b=value[z0+r]+shift;++transition;','ll b=value[z0+r]+shift;++transition;')
swap('if(b>value[z+r+d]+1.e-9){','if(b>value[z+r+d]){')
swap('fill(next.begin(),next.end(),-1e90)','fill(next.begin(),next.end(),absent)')
swap('double v=value[key(L-1,x)+q];next[A[x]*H+q]=v;active|=v>-1.e80;','ll v=value[key(L-1,x)+q];next[A[x]*H+q]=v;active|=v!=absent;')
swap('int chosen=0,fee=0;bound=-1e90;','int chosen=0,fee=0;bound=0;')
swap('''    double z=old[x*H+r]-w*invB*(S.floor+S.unit*r);
    if(z>bound+1.e-9){bound=z;chosen=x;fee=r;}''','''    ll v=old[x*H+r];if(v==absent)continue;
    __int128 z=__int128(B)*v-__int128(500000LL)*w*(S.floor+S.unit*r);
    if(!chosen||z>bound){bound=z;chosen=x;fee=r;}''')
i0=x.index(' for(double f:{1.,.89,1.11,1.}){');j0=x.index(' if(!result)return false;',i0)
x=x[:i0]+''' int tried[5]={},seenW=0;
 for(int k=0;k<5;++k){
    if(cpu()+.0016>=stop)break;
    int w=max(1,seed||result?top.g:Q+n*85000);
    if(find(tried,tried+seenW,w)!=tried+seenW){
       int candidate=max(1,int(ll(w)*(k%2?100-5*k:100+5*k)/100));
       if(find(tried,tried+seenW,candidate)!=tried+seenW)continue;
       w=candidate;
    }
    tried[seenW++]=w;
    __int128 bound;Plan q;
    if(!affine(q,*S,law,w,stop,bound))break;
    ++rounds;
    if((!result&&!seed)||q.value()>top.value())top=q;
    result=true;
    if(top.g>0){
       const __int128 val=__int128(B)*(500000LL*(top.g-Q)-ll(w)*top.e)-__int128(500000LL)*w*top.c;
       if(top.g==w&&bound==val){++certs;break;}
       if(q.g==w){
          // q is a global optimum in this exact scope by concavity of log
          // at its own G, independent of the double comparisons above.
          top=q;++certs;break;
       }
       const long double loss=logl(w)+(Q-w)/(long double)w+((long double)bound/(500000.L*B*w))
                                -logl(top.g)+(long double)top.c/B+.000002L*top.e;
       if(loss>=0)upperGap=max(upperGap,(double)loss);
    }
 }
'''+x[j0:]
a=a[:i]+x+a[j:]
(p/'IntegerSmithBands-live.cpp').write_text(a)
b,c=re.subn(r'^#ifdef TRACE_CWEIR\n.*?^#endif\n','',a,flags=re.M|re.S);assert c==1
(p/'IntegerSmithBands-clean.cpp').write_text(b)
u=(p/'UnifiedSmithBands-replay.cpp').read_text()
r=a.split('int main(){',1)[0]+'int main(){'+u.split('int main(){',1)[1]
(p/'IntegerSmithBands-replay.cpp').write_text(r)
