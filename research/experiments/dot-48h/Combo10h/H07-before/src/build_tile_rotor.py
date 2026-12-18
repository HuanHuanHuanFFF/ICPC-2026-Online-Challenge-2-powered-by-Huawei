from pathlib import Path
p=Path('src');module=p.joinpath('tile_rotor.inc').read_text()
trace=r'''fprintf(stderr,"TROTOR runs %d tiles %d opts %d labels %d capped %d kept %d expired %d steps %d best %.8f paid %.8f\n",TileRotor::tries,TileRotor::tiles,TileRotor::alternatives,TileRotor::states,
TileRotor::capped,TileRotor::beats,TileRotor::aborted,TileRotor::ticks,TileRotor::peak,TileRotor::elapsed);'''
s=p.joinpath('AL262-Quay.reference.cpp').read_text().split('int main(){',1)[0]+module
p.joinpath('TileRotor-replay.cpp').write_text(s+r'''
int main(){read();Plan a;for(int i=1;i<=n;++i)a.a[i]=Input::read();a.assess();int f=Input::read(),ms=Input::read(),m=Input::read();Plan q;
 bool ok=false;if(!m)ok=TileRotor::run(q,a,f,cpu()+.001*ms);
 else{
  vector<TileRotor::Tile> t;
  for(int i=0;i<m;++i){int k=Input::read(),w=Input::read();TileRotor::Tile v;if(!TileRotor::at(v,a,k,w))return 2;t.push_back(v);}
  ok=TileRotor::optimize(q,a,t,0,cpu()+.001*ms);
 }
 if(!ok)q=a;'''+trace+r'''
 for(int i=1;i<=n;++i)printf("%d%c",q.a[i]," \n"[i==n]);}
''')
s=p.joinpath('Rotor-live.cpp').read_text();a=s.index('namespace Rotor {');b=s.index('void chained(double end){',a);s=s[:a]+module+s[b:]
s=s.replace('Rotor::run(p0,best,style,min(end-.13,st+.061))','TileRotor::run(p0,best,style?2:0,min(end-.13,st+.071))')
a=s.index('#ifdef TRACE_ROTOR');b=s.index('#endif',a);s=s[:a]+'#ifdef TRACE_TROTOR\n'+trace+'\n'+s[b:]
p.joinpath('TileRotor-live.cpp').write_text(s)
