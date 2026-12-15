"""Materialize the standalone candidate under the experiment's build directory."""
from pathlib import Path
here=Path(__file__).resolve().parent
base=here.parents[1]
out=base.parent/'build/cf2291/assemble13'
out.mkdir(exist_ok=True)
src=(base/'solvers'/'CF2291A-Direct-Budget-Astra-V7.cpp').read_text(encoding='utf-8-sig')
extra='\n'.join((here/h).read_text(encoding='utf-8').replace('#pragma once','') for h in ['coupled.hpp','tail.hpp'])
assert src.count('slot13::tail(timeLimit);')==2
src=src.replace('slot13::tail(timeLimit);','assemble13::finish(timeLimit,open);')
assert src.count('void optimizeRoute()')==1
src=src.replace('void optimizeRoute()',extra+'\nvoid optimizeRoute()')
src=src.replace('int main() {','''#ifdef ASSEMBLE_PAIRED
int main(int argc,char** argv) {
    if(argc<2)return 2;
    assemble13::twinPath=argv[1];
    if(argc>2)seed+=atoll(argv[2]);
#else
int main() {
#endif''')
(out/'candidate.cpp').write_text('// A13 candidate: multi-cycle reassembly after a V7 prefix.\n'+src,encoding='utf-8')
