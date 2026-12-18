#!/usr/bin/env python3
"""Source-size reduction that is checked against the complete compiler token stream."""
from pathlib import Path
import collections,functools,itertools,re,string,subprocess,sys,os

source=Path(sys.argv[1]); output=Path(sys.argv[2]);refold='--reflow' in sys.argv
text=source.read_text()
assert not re.search(r'__LINE__|__FILE__|\\\n|R"|/\*',text)
pat=re.compile(r'//[^\n]*|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|[A-Za-z_]\w*|(?:\d|\.\d)(?:[\w\']|\.(?!\.)|(?<=[eEpP])[+-])*|<=>|\.\.\.|<<=|>>=|->\*|->|::|\.\*|&&|\|\||\+\+|--|<<|>>|[+*/%&|^<>=!\-]=|##|\s+|.',re.S)
want=['double','int','namespace','inline','false','continue','const','while','void','break','constexpr','return',
      'bool','static','auto','unsigned','vector','edgeScale','pivot','cur','value','bestVal','Plan','Ledger',
      'end','wPeak','prefer','alt','before','false','int64_t','Ear','floor','__builtin_ctzll','reserve','size_t','seconds',
      'changed','successor','ranges','left','right','scanned','prepare','closest','count','counter']
all_tokens=pat.findall(text); seen=set(all_tokens)
short=[a for a in string.ascii_uppercase if a not in seen]
short.extend(d+a for d in 'qzj' for a in string.ascii_letters if d+a not in seen)
all_counts=collections.Counter(all_tokens)
want += [w for w,v in all_counts.items() if len(w)>=4 and v>=6 and w[0].islower() and re.fullmatch(r'[A-Za-z_]\w*',w)]
counts={w:all_counts[w] for w in set(want)}
want=sorted(counts,key=lambda x:(-(len(x)-2)*counts[x],x))
pairs={}
for w,alias in zip(want,short):
    if (len(w)-len(alias))*counts[w]>=40:pairs[w]=alias
@functools.cache
def join(a,b):
    return '' if a and pat.findall(a+b)==[a,b] and a+b!='..' else ' ' if a else ''
def render(ls):
    return ''.join(join(p,t)+t for p,t in itertools.pairwise(['']+list(ls)))
def ts(line):
    toks=pat.findall(line)
    assert ''.join(toks)==line
    return [pairs.get(x,x) for x in toks if not x.isspace() and not x.startswith('//')]
lexed={i:ts(line) for i,line in enumerate(text.splitlines(),1) if line and not line.lstrip().startswith('#') and not re.search(r'\bassert\b',line)}
if '--phrases' in sys.argv:
    # Official code has a hard source-size limit. Compress compiler tokens, not code strings.
    # Every phrase is an ordinary object-like macro invalidated around header includes.
    # Use C++ preprocessed stream equivalence as the correctness criterion, not text resemblance.
    taken=seen|set(pairs.values())
    aliases=iter(a+b for a in "zxqjwkQZ" for b in string.ascii_letters+string.digits if a+b not in taken)
    def balanced(seq):
        stack=[]
        for x in seq:
            if x in ('(', '[', '{'):stack.append(x)
            elif x in (')',']','}'):
                if not stack or stack.pop()!='([{'[')]}'.index(x)]:return False
        return not stack
    for _ in range(int(os.getenv("PACK_STEPS","1"))):
        count=collections.Counter()
        for a in lexed.values():
            for n in (2,3,4,5,6,8,10):
                count.update(tuple(a[i:i+n]) for i in range(len(a)-n+1))
        ranks=[]
        for toks,n in count.items():
            if n>=4 and balanced(toks) and not any(t in toks for t in ('assert','__LINE__','__FILE__')):
                cz=render(toks)
                gain=(len(cz)-2)*n-len(cz)-32
                if gain>=19:ranks.append((gain,toks,cz))
        ranks.sort(reverse=True)
        maybe=set()
        for _,toks,cz in ranks[:int(os.getenv("PACK_CANDIDATES","80"))]:
            if cz in pairs:continue
            if toks[0] in maybe and len(toks)>8:continue
            new={}
            qty=0
            for i,a in lexed.items():
                if toks[0] not in a:continue
                j=0;xs=[];n=len(toks)
                while j<len(a):
                    if a[j]==toks[0] and tuple(a[j:j+n])==toks:
                        xs.append(None);j+=n;qty+=1
                    else:xs.append(a[j]);j+=1
                if len(xs)!=len(a):new[i]=xs
            if (len(cz)-2)*qty-len(cz)-32<18:continue
            v=next(aliases)
            pairs[cz]=v;maybe.add(toks[0])
            for i,a in new.items():lexed[i]=[v if x is None else x for x in a]
on=''.join(f'#define {v} {k}\n' for k,v in pairs.items())
off=''.join(f'#undef {v}\n' for v in pairs.values())
a=[]
active=False
pending=''
def flush():
    global pending
    if pending:
        a.append(pending+'\n')
        pending=''
for i,line in enumerate(text.splitlines(),1):
    if line.lstrip().startswith('#include'):
        flush()
        if active:a.append(off);active=False
        a.append(line+'\n')
        continue
    if not line or line.startswith('#'):
        flush()
        a.append(line+'\n');continue
    if not active:
        a.extend((on,f'#line {i} "{source.name}"\n'));active=True
    if i not in lexed:
        flush()
        a.extend((f'#line {i} "{source.name}"\n',line+'\n'))
        continue
    code=render(lexed[i])
    if not refold:a.append(code+'\n')
    else:
        if len(pending)+len(code)>1480:flush()
        pending+=(' ' if pending else '')+code
flush()
data=''.join(a).encode()
output.write_bytes(data)

def pp(file):
    a=subprocess.run(['g++','-O2','-std=gnu++23','-E','-P',str(file)],check=True,capture_output=True).stdout.decode()
    a=a.replace('"'+str(source)+'"','"'+source.name+'"').replace('"'+str(output)+'"','"'+source.name+'"')
    return [x for x in pat.findall(a) if not x.isspace()]
raw,packed=pp(source),pp(output)
if raw!=packed:
    for i,(a,b) in enumerate(zip(raw,packed)):
        if a!=b:
            print('Token mismatch at',i,raw[max(0,i-7):i+7], packed[max(0,i-7):i+7]);break
    raise ValueError('Preprocessor tokens differ')
print(f'{len(raw)} GCC preprocessed tokens identical; LF bytes={len(data)}, CRLF bytes={len(data)+data.count(bytes([10]))}')
assert len(data)+data.count(bytes([10]))<=65535
