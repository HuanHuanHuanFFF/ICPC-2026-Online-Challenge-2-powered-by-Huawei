from pathlib import Path
p=Path('src');v=p.joinpath('CycleWeirFlex-live.cpp').read_text()
lib=v[v.index('namespace DimerEngine {'):v.index('namespace CycleWeir {')]
lib=lib.replace('const vector<int>&places,int span){','const vector<int>&places,int span,int pin){')
lib=lib.replace('if(l<=t&&t<=r)d.allowed[k]|=1<<x;',
                'if(l<=t&&t<=r&&(!pin||((places[x]<pin)==(t<pin))))d.allowed[k]|=1<<x;')
lib=lib.replace('double end,int cap,int span=2){','double end,int cap,int span=2,int pin=0){').replace('shape(d,a,places,span)','shape(d,a,places,span,pin)')
s=p.joinpath('PinCorridor-live.cpp').read_text();i=s.index('namespace PinCorridor {')
s=s[:i]+lib+p.joinpath('pin_halo.inc').read_text()+s[i:]
a='''       cur=q;retain();
#endif
       const double v=bestVal;
       reset();anneal(z,w,false);'''
b=r'''       Plan initial=best;cur=q;retain();
#ifndef PIN_HALO_CONTROL
       Plan route;
       if(PinHalo::run(route,initial,q,PinCohort131::cut,min(w-.028,z+.054))){
          cur=route;retain();
       }
#endif
#endif
       const double v=bestVal;
       reset();anneal(cpu(),w,false);'''
assert s.count(a)==1;s=s.replace(a,b)
a='#ifdef TRACE_CORRIDOR'
s=s.replace(a,a+r'''
fprintf(stderr,"HALO calls %d scopes %d tried %d wins %d gain %.8f time %.8f\n",PinHalo::calls,PinHalo::windows,PinHalo::attempted,PinHalo::won,PinHalo::maxGain,PinHalo::spent);
''')
p.joinpath('PinHalo-live.cpp').write_text(s)
r=p.joinpath('AL262-Quay.reference.cpp').read_text();r=r.split('int main(){',1)[0]+lib+p.joinpath('pin_halo.inc').read_text()
p.joinpath('PinHalo-replay.cpp').write_text(r+r'''
int main(){read();Plan a,b;for(int i=1;i<=n;++i)a.a[i]=Input::read();a.assess();
 for(int i=1;i<=n;++i)b.a[i]=Input::read();b.assess();int pin=Input::read(),ms=Input::read(),m=Input::read();Plan q;
 bool ok=false;
 if(m){vector<int> p;for(int i=0;i<m;++i)p.push_back(Input::read());ok=PairIsland::solve(q,b,p,cpu()+.001*ms,0,1,pin);}
 else ok=PinHalo::run(q,a,b,pin,cpu()+.001*ms);
 if(!ok)q=b;
 fprintf(stderr,"HALO calls %d chain %d solve %d wins %d seq %d paid %.8f\n",PinHalo::calls,PinHalo::attempted,PairIsland::scopes,PinHalo::won,PairIsland::finished,PinHalo::spent);
 for(int i=1;i<=n;++i)printf("%d%c",q.a[i]," \n"[i==n]);}
''')
