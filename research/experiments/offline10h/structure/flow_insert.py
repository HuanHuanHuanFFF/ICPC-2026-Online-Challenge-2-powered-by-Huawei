"""Deploy the local edge-entropy optimizer into AL262's credit mechanism, with ablations."""
from trials import *
import entropic,edge_entropy
def flow_header():
    h=edge_entropy.header()
    h=one(h,'if(dual>bound+1e-7)abort();','if(dual>bound+1e-7)return false;')
    h=one(h,'m.prepare(.25,10,mode==7?0.:.44);','m.prepare(.25,9,.44);')
    h=one(h,'m.ready=m.fit();','m.ready=LocalFlow::fit();')
    h=one(h,'void adjust(int* a,int* b){',r'''inline int entry(int i,int j,int t){
  return (m.dyn[t][i]-m.initial[i]-offset[i])-(m.dyn[t+1][j]-m.initial[j]-offset[j]);
}
void adjust(int* a,int* b){''')
    return h
def build():
    s=parent()
    header=flow_header()
    s=entropic.attach(s,'')
    s=one(s,'struct Repair {',header+'\nstruct Repair {')
    s=one(s,'if(paid>=0)h-=Ledger::toll[paid]*edgeScale;if(active&&h>second-extra)h+=add(a,b,b,d,x,y,z);',
          r'''if(paid>=0)h-=Ledger::toll[paid]*edgeScale;
if(Bridge::mode==7&&Bridge::m.ready&&h>second-extra-.2*edgeScale){
 x+=Bridge::entry(p[a],p[b+1],a);y+=Bridge::entry(p[b],p[d+1],d);
 z+=Bridge::entry(p[d],p[a+1],a+d-b);
 int old=weak;weak=min(x,min(y,z));
 h+=beta*(clamp(old,-250000,0)-clamp(weak,-250000,0));
}
if(active&&h>second-extra)h+=add(a,b,b,d,x,y,z);''')
    s=one(s,'if(paid>=0)h-=Ledger::toll[paid]*edgeScale;if(active&&h>second-extra)h+=add(i-1,i,j-1,j,x,y,z,t);',
          r'''if(paid>=0)h-=Ledger::toll[paid]*edgeScale;
if(Bridge::mode==7&&Bridge::m.ready&&h>second-extra-.2*edgeScale){
 x+=Bridge::entry(p[i-1],p[j],i-1);y+=Bridge::entry(p[j],p[i+1],i);
 z+=Bridge::entry(p[j-1],p[i],j-1);t+=Bridge::entry(p[i],p[j+1],j);
 int old=weak;weak=min(min(x,y),min(z,t));
 h+=beta*(clamp(old,-250000,0)-clamp(weak,-250000,0));
}
if(active&&h>second-extra)h+=add(i-1,i,j-1,j,x,y,z,t);''')
    return s
