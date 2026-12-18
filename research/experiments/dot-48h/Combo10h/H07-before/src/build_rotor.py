from pathlib import Path
p=Path('src');core=p.joinpath('rotor_band.inc').read_text()
s=p.joinpath('AL262-Quay.reference.cpp').read_text().split('int main(){',1)[0]+core
report=r'''fprintf(stderr,"ROTOR scopes %d words %d edges %d dom %d cap %d loops %d records %d gain %.8f cpu %.8f\n",
 Rotor::domains,Rotor::patterns,Rotor::arcs,Rotor::dom,Rotor::caps,Rotor::loops,Rotor::wins,Rotor::gain,Rotor::spent);'''
p.joinpath('Rotor-replay.cpp').write_text(s+r'''
int main(){read();Plan a;for(int i=1;i<=n;++i)a.a[i]=Input::read();a.assess();int m=Input::read();vector<int> p;
 for(int k=0;k<m;++k)p.push_back(Input::read());int flavor=Input::read(),ms=Input::read();
 Plan b;bool ok=m?Rotor::polish(b,a,p,0,cpu()+.001*ms):Rotor::run(b,a,flavor,cpu()+.001*ms);
 if(!ok)b=a;'''+report+r'''
 for(int i=1;i<=n;++i)printf("%d%c",b.a[i]," \n"[i==n]);}
''')
for name,base in [('Rotor','GalleryQuay-SP-control'),('DimerRotor','Dimer-live')]:
 s=p.joinpath(base+'.cpp').read_text();i=s.index('void chained(double end){');s=s[:i]+core+s[i:]
 a='Flux::capture(progress);';assert s.count(a)==1
 s=s.replace(a,r'''static int rotorPhase=0;
 if((rotorPhase==0?progress>.20:rotorPhase==1&&progress>.66)&&n>=27&&end-now>.29){
    Plan p0;double st=cpu();const int style=rotorPhase?1:0;++rotorPhase;
    if(Rotor::run(p0,best,style,min(end-.13,st+.061))&&p0.value()>bestVal+1.e-13){
      cur=p0;retain();reset();for(int i=0;i<=n;++i)oldW[cur.a[i]]=W[cur.a[i]][cur.a[i+1]];
    }
    now=cpu();if(now>=end)return;progress=(now-start)/(end-start);
 }
 Flux::capture(progress);''')
 a='auto& res=feasible?best:cheap;';s=s.replace(a,a+'\n#ifdef TRACE_ROTOR\n'+report+'\n#endif\n')
 p.joinpath(name+'-live.cpp').write_text(s)
