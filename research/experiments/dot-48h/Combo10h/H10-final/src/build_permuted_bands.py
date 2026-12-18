"""Construct a broader binary band than aligned moves: reversed or shifted actual pair geometry."""
from pathlib import Path
import re
p=Path('src')
def modify(a):
 def e(x,y):
    nonlocal a
    assert a.count(x)==1,x
    a=a.replace(x,y)
 e('struct Choice{int l=0,r=0,w=0,m=0;double key=-1e90;};',r'''struct Choice{
 int l=0,r=0,w=0,m=0;double key=-1e90;int warp=0;
 int partner(int i)const{return warp==1?m-1-i:warp==2?(i+2)%m:i;}
 int inverse(int i)const{return warp==1?m-1-i:warp==2?(i+m-2)%m:i;}
};''')
 e('       int l=x.l+u*k,r=x.r+u*k;','       int l=x.l+u*k,r=x.r+x.partner(u)*k;')
 e('       for(int j=0;j<u;++j)extra[j][u]=extra[u][j]=dO[j]*dP[u]-dO[u]*dP[j];',r'''       for(int j=0;j<u;++j){
          int m[2]={x.l+j*k,x.r+x.partner(j)*k},z[2]={l,r};
          ll v=0;
          for(int b=0;b<2;++b)for(int c=0;c<2;++c){
             int sign=b==c?1:-1;
             if(m[b]<z[c])v+=sign*dO[j]*dP[u];
             else v+=sign*dO[u]*dP[j];
          }
          extra[j][u]=extra[u][j]=v;
       }''')
 e('swap(q.a[x.l+j*x.w+u],q.a[x.r+j*x.w+u]);','swap(q.a[x.l+j*x.w+u],q.a[x.r+x.partner(j)*x.w+u]);')
 e('    Choice pick;','    Choice pick;')
 e('       for(int y=z+span;y+span-1<=n;y+=k){\n          unsigned use=0;',r'''       for(int y=z+span;y+span-1<=n;y+=k)for(int mode:{0,1,2}){
          const Choice f{z,y,k,m,0.,mode};
          unsigned use=0;''')
 e('for(int j=0;j<m;++j){int a=z+j*k,b=y+j*k;','for(int j=0;j<m;++j){int a=z+j*k,b=y+f.partner(j)*k;')
 e('''             if(z<=t&&t<z+span)return use>>((t-z)/k)&1?a.a[t+y-z]:a.a[t];
             if(y<=t&&t<y+span)return use>>((t-y)/k)&1?a.a[t+z-y]:a.a[t];''','''             if(z<=t&&t<z+span){int j=(t-z)/k;return use>>j&1?a.a[y+f.partner(j)*k+(t-z)%k]:a.a[t];}
             if(y<=t&&t<y+span){int j=f.inverse((t-y)/k);return use>>j&1?a.a[z+j*k+(t-y)%k]:a.a[t];}''')
 e('pick={z,y,k,m,score};','pick={z,y,k,m,score,mode};')
 if 'BandSwitch::Model S(a,{l,r,k,m,0.});' in a:
    e('BandSwitch::Model S(a,{l,r,k,m,0.});','int warp=Input::read();if(warp>2)return 2;BandSwitch::Model S(a,{l,r,k,m,0.,warp});')
 return a
for mode in ('live','replay'):
 a=modify((p/('BandSwitch-'+mode+'.cpp')).read_text())
 (p/('PermutedBands-'+mode+'.cpp')).write_text(a)
 if mode=='live':
    b,c=re.subn(r'^#ifdef TRACE_CWEIR\n.*?^#endif\n','',a,flags=re.M|re.S);assert c==1
    (p/'PermutedBands-clean.cpp').write_text(b)
