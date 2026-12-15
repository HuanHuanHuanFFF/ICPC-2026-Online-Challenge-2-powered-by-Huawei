"""Q9's ordering witness on V131.2 for production, plus a direct threshold ablation."""
import re
from prepare import source,sha,r
out=r/'main'
seed=source('131.2')
assert sha(seed)=='1d129bfb0076f15608bb0d2afda9e390c6c3f797f797c22e6824c9f76844ef8b'
research=(out/'Q9Research.cpp').read_text(encoding='utf8')
fragment=research[research.index('#ifndef R16Q9_SEAM_HPP'):research.index('} // namespace SeamCircuit')+1]+'\n#endif\n'
fragment=fragment.replace('SEAM_MIN_LOG_GAIN 0.0','SEAM_MIN_LOG_GAIN (-.003)')
lines=seed.read_text(encoding='utf8').splitlines()
drop=set([1511,1592,1618,1620,1621])
for first,last in [(1525,1537),(1557,1562),(1580,1590),(1602,1607)]:drop.update(range(first,last+1))
lines[1524]='''        // 只指定两端的相对次序。后续沿用普通修复，允许两者不相邻。
        if(burst && (probe || pick(10)<7)) {
            price=mult*slope;
            SeamCircuit::jump(cur,false,end);
        }'''
drop.remove(1525)
raw='\n'.join(line for j,line in enumerate(lines,1) if j not in drop)
raw=raw.replace('int family=Crossing::family();','').replace('family==2 && f>.32','f>.32').replace('(!bond || z>=20) && ','')
assert 'bond' not in raw[raw.index('void solve(double end)'):]
assert raw.count('namespace Fee {')==1
for label in ('Joint','Witness'):
    piece=fragment
    if label=='Witness':
        # Use exactly the same size test and admit at most four witnesses per call.
        start=piece.index('    const unsigned full=',piece.index('++stats.dps;'))
        end=piece.index('// u is originally before v',start)
        piece=piece[:start]+'''    return candidate.c<=B && legal(candidate);
}
'''+piece[end:]
        piece=piece[:piece.index('struct Label {')]+piece[piece.index('inline double logGain'):]
        piece=piece[:piece.index('inline void relax')]+piece[piece.index('bool repair('):]
    result=raw.replace('namespace Fee {',piece+'\nnamespace Fee {')
    result=re.sub(r'^(?:    )+',lambda x:'\t'*(len(x[0])//4),result,flags=re.M)
    print(label,len(result.encode()))
    assert len(result.encode())<=65535 and 'R"' not in result
    (out/(label+'.cpp')).write_text(result,encoding='utf8',newline='\n')
