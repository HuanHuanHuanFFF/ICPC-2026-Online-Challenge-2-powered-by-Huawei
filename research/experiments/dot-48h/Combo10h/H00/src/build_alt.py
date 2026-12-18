#!/usr/bin/env python3
from pathlib import Path
import sys,re

folder=Path(__file__).resolve().parent
src=(folder/'AL262-Quay.reference.cpp').read_text()
mod=(folder/'alternating_splice.inc').read_text()
mode=sys.argv[1]
dst=Path(sys.argv[2]) if len(sys.argv)>2 else folder/(mode+'.cpp')
flags={
    'W3':{'ALT_LOOP3'},'REPLAY3':{'ALT_LOOP3'},'REPLAYPAIR3':{'ALT_LOOP3'},
    'W4':{'ALT_OVERS'},'W5':{'ALT_GUIDE'},'W6':{'ALT_GUIDE','ALT_NEAR'},
    'W7':{'ALT_GUIDE','ALT_OPEN'},'W7R':{'ALT_GUIDE','ALT_OPEN','ALT_SHUFFLE'},
    'REPLAYOPEN':{'ALT_GUIDE','ALT_OPEN'},'REPLAYOPENR':{'ALT_GUIDE','ALT_OPEN','ALT_SHUFFLE'},
    'REPLAYPAIR5':{'ALT_GUIDE'},'REPLAYGUIDE':{'ALT_GUIDE'}
}.get(mode,set())
stack=[];kept=[]
for line in mod.splitlines(keepends=True):
    if line.startswith('#ifdef ALT_'):stack.append(line.split()[1] in flags)
    elif line.startswith('#else'):stack[-1]=not stack[-1]
    elif line.startswith('#endif'):stack.pop()
    elif all(stack):kept.append(line)
assert not stack
mod=''.join(kept)
if mode in {'W5','W6','W7','W7R','REPLAYPAIR5','REPLAYGUIDE','REPLAYOPEN','REPLAYOPENR'}:
    src=src.replace('#include <memory>\n','',1)
    src=src.replace('#include <cassert>\n','#include <cassert>\n#include <memory>\n',1)
    src=src.replace('pick(span(','pick(::span(')

def at(s, a,b):
    assert s.count(a)==1,a
    return s.replace(a,b,1)

src=at(src,'void chained(double end){',mod+'\nvoid chained(double end){')
key='double progress=(now-start)/(end-start);Flux::capture(progress);'
capture='Alt::record(progress);'
ticks={
    'W1':'.62,.90, .033,.043',
    'W2':'.42,.73, .028,.050',
    'W3':'.62,.90, .033,.043',
    'W4':'.62,.90, .033,.043',
    'W5':'.60,.90, .050,.061',
    'W6':'.34,.66, .052,.070',
    'W7':'.34,.66, .052,.070',
    'W7R':'.34,.66, .052,.070',
    'W0':'.62,.90, .0,.0',
}
if not mode.startswith('REPLAY'):
    inst='''double ticks[]={TICKS};int stage=Alt::rounds;
if(stage<2&&progress>=ticks[stage]){
  bool won=Alt::run(min(end-.005,now+ticks[stage+2]));
  if(won){cur=best;reset();for(int i=0;i<=n;++i)oldW[cur.a[i]]=W[cur.a[i]][cur.a[i+1]];}
  now=cpu();if(now>=end)return;progress=(now-start)/(end-start);
}
'''.replace('TICKS',ticks[mode])
    src=at(src,key,key+capture+inst)
    if mode=='W6':
        src=at(src,'book.undo();if(Learn::count)','book.undo();if(changed&&(attempt&3)==0)Alt::Guide::kept(origin,keep,progress,changed);if(Learn::count)')
    src=at(src,'auto& res=feasible?best:cheap;', '''auto& res=feasible?best:cheap;
#ifdef TRACE_ALT
Alt::report();
#endif
''')
else:
    src=at(src,'int main(){','int original_main(){')
    src=at(src,'res.a[i]," \\n"[i==n]);}','res.a[i]," \\n"[i==n]);return 0;}')
    src+='\n'+(folder/('replay_pair.inc' if mode.startswith('REPLAYPAIR') else 'replay_guide.inc' if mode=='REPLAYGUIDE' else 'replay_open.inc' if mode.startswith('REPLAYOPEN') else 'replay_alt.inc')).read_text()
dst.write_text(src)
