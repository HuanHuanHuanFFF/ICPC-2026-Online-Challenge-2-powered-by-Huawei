"""Combine dynamic port selection with deferred window checks on third cuts."""
from spare import mix
from assemble import raw,replace
from pack import packed
import sys

def series(mode):
    s=mix()
    # Match V11: the radius 51 bucket is already reassigned to the long
    # thin proposal when width == 0. Retain the original h selection.
    s=replace(s,'int dispatch;',f'constexpr int dispatch={mode};')
    return s

if __name__=='__main__':
    a=series(int(sys.argv[2]))
    with (raw/(sys.argv[1]+'.cpp')).open('x',encoding='utf8') as f:f.write(a)
    print(len(packed(a,sys.argv[1])))
