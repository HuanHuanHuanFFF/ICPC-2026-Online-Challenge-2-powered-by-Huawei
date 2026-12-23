"""Bijectively shorten project-private names only in an already packed translation unit.
Member methods chosen here are owned by this scheduling solver, not C++ library interfaces.
String literals, preprocessor syntax and standard header names never change."""
from pathlib import Path
import itertools,re,sys,json
from collections import Counter
H=Path(__file__).resolve().parent;sys.path.insert(0,str(H.parents[4]/'solvers/search-dynamics/protected-continuation'));import pack
def compact(source):
    keywords='calMode calL calH calAdj ncal ccf priRank floorC clockmake clocks degs done nout nin row col seen newrow vote old fresh shift delta random best where constant capacity apply sign Bits node freq current other sample jitter code link index construct'.split()
    original=pack.pp(source);alltokens=set(original)|set(pack.lex(source));it=iter(a+b for a in 'rstyuvwfkmnjbcdep' for b in '0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz'if a+b not in alltokens)
    table={w:next(it)for w in keywords if w in set(original)}
    # Replacing lexer tokens rather than plain text prevents editing debug strings or comment content.
    repl=lambda m:table.get(m[0],m[0]);out=''.join(line if line.startswith(('#include','#pragma'))else pack.LEX.sub(repl,line)for line in source.splitlines(keepends=True))
    inv={v:k for k,v in table.items()};assert [inv.get(t,t)for t in pack.pp(out)]==original
    return out,table
if __name__=='__main__':
    p,q=map(Path,sys.argv[1:3]);s,m=compact(p.read_text());q.write_text(s);print('LF',len(s.encode()),'worst CRLF',len(s.encode())+s.count('\n'),m)
