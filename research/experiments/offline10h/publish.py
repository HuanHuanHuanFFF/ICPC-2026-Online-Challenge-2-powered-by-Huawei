"""Versioned private solver generation. No submission. No replacing a frozen byte."""
from lab import *
import re,release,lattice_release,grid_release,argparse
SOL=ROOT/'research'/'solvers'
V206='1d51b54f4067052f32baebcbf13ddc1bf1ce739c0059b7adf67252b09dce077b'
HALL='3eecbaf05c2cf12368e306d0f96df9d93e82933de92e5c02ca4fe8af579966d7'
NAMES={'V207':'HallQuay','V208':'PortCurrent','V209':'PrefixCurrent','V210':'CalendarCurrent','V211':'FactorCurrent','V213':'RefitCurrent','V214':'LinkCurrent','V215':'LatchCurrent'}
def file(v):return SOL/f'CF2291A-Offline-{NAMES[v]}-Codex-{v}.cpp'
def parent():
    assert sha(release.filename('V206'))==V206
    assert build.sha(release.pack.shorten(lattice_release.data(),limit=65100,compact=True,single=True))==V206
    return lattice_release.raw().decode()
def hall(s):
    p=HERE/'structure'/'hall.hpp';assert sha(p)==HALL
    head=p.read_text().split('\n',1)[1]
    s=one(s,'void chained(double end){',head+'\nvoid chained(double end){')
    return one(s,'reset();initW();Learn::init();','reset();initW();fluxCredit();Learn::init();')
def full(v):
    if v=='V207':return hall(parent()).encode()
    if v=='V208':
        from throughput.narrow import integrate
        assert sha(file('V207'))=='7d0fdba3b2b8c421a5b996f6c190bc4cffda348fd18b6e0065d59786f681e719'
        return integrate(hall(parent())).encode()
    if v=='V209':
        from corridor.tail import integrate
        assert sha(file('V208'))=='646c12a9f2d234679edda457382c32cb820996274be2479d721e1545f1060487'
        assert sha(HERE/'corridor/tail.hpp')=='ea9c4b6a6e529438a5fc98ee4cd6491c9aa2d1826b3e69de53f08f4842ac96fd'
        return integrate(full('V208').decode()).encode()
    if v=='V210':
        import splice
        return splice.full()
    if v=='V211':
        import factored
        return factored.full(v)
    if v=='V213':
        import ship_refit
        return ship_refit.full()
    if v=='V214':
        import ship_link
        return ship_link.full()
    if v=='V215':
        import ship_latch
        return ship_latch.candidate('V214')
    raise ValueError(v)
# All dictionary entries are ordinary C++ identifier paths or balanced expressions.
COMMON=['Qh.a','[i]','[j]','[x]','[k]','[t]','[p[i]]','sizeof','constexpr','Qh.g','Qh.c','Qh.e','[i+1]','[t+1]','[x][y]','[n+1]','(G i=1;i<=n;','(G i=0;i<=n;','[i-1]']
LEX=re.compile(rb'''"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*'|(?:0[xX][0-9A-Fa-f]+(?:\.[0-9A-Fa-f]*)?(?:[pP][+-]?[0-9]+)?|(?:\d+(?:\.\d*)?|\.\d+)(?:[eE][+-]?\d+)?)[uUlLfF]*|[a-zA-Z_]\w*|>>=|<<=|->\*|\.\.\.|<=>|::|->|\+\+|--|>>|<<|>=|<=|==|!=|\|\||&&|[+*/%^|&-]=|\S''')
def hash_tokens(data):
    h=hashlib.sha256()
    for x in LEX.finditer(data):h.update(x[0]+b'\0')
    return h.hexdigest()
def size(x):return len(x)+x.count(b'\n')
def tighter(data,target=65270):
    if size(data)<=target:return data
    toks=set(LEX.findall(data))
    lines=data.splitlines()
    i=1+max(i for i,q in enumerate(lines) if q.startswith(b'#include'))
    original=lines[:i];body=lines[i:]
    names=iter(name for a in b'mqzpJKASQWvuyoe' for b in b'0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ' if (name:=bytes([a,b])) not in toks)
    # Collect long repeated phrases using only complete lexical tokens.
    for rnd in range(5):
        if size(b'\n'.join(original+body)+b'\n')<=target:break
        counts=collections.Counter()
        for line in body:
            if line.startswith(b'#'):continue
            tokens=list(LEX.finditer(line))
            for length in [2,3,4,5,6,8,10,13,16,20,25]:
                for j in range(len(tokens)+1-length):
                    p=line[tokens[j].start():tokens[j+length-1].end()]
                    if len(p)>6 and b'"' not in p and b"'" not in p and b'Ck' not in p:counts[p]+=1
        candidates=sorted([(c*(len(x)-4)-len(x)-14,x) for x,c in counts.items() if c>=4],reverse=True)
        start=size(b'\n'.join(original+body)+b'\n')
        used=0
        for gain,x in candidates:
            if gain<=4 or used>=54:break
            if start<=target:return b'\n'.join(original+body)+b'\n'
            if sum(l.count(x) for l in body if not l.startswith(b'#'))<4:continue
            # Match through complete token boundaries and protect the replacement by spaces.
            pairs=[]
            for j,l in enumerate(body):
                if l.startswith(b'#') or x not in l:continue
                starts=set();ends=set()
                for m in LEX.finditer(l):starts.add(m.start());ends.add(m.end())
                z=[];a=0
                while (b:=l.find(x,a))>=0:
                    if b in starts and b+len(x) in ends:z.append(b);a=b+len(x)
                    else:a=b+1
                if z:pairs.append((j,z))
            profit=sum(len(z) for _,z in pairs)*(len(x)-4)-len(x)-13
            if profit<4:continue
            name=next(names)
            original.append(b'#define '+name+b' '+x)
            for i,z in pairs:
                l=body[i]
                for a in reversed(z):l=l[:a]+b' '+name+b' '+l[a+len(x):]
                body[i]=l
            start-=profit;used+=1
        if not used:break
    return b'\n'.join(original+body)+b'\n'
def pack(raw):
    s=lattice_release.loops(grid_release.fold(raw))
    s=release.pack.shorten(s,limit=1,compact=True,single=True)
    return tighter(s)
def make(v,writefile,asm):
    raw=full(v)
    if v in ('V210','V211','V213','V214','V215'):
        from atlas import atlas
        st=atlas(raw)
    else:st=pack(raw)
    print(v,'raw',len(raw),'LF',len(st),'CRLF',size(st),'sha',build.sha(st),flush=True)
    assert size(st)<=65535 and st.isascii() and all(w not in st for w in [b'getenv(',b'fopen(',b'cuda',b'system('])
    a,b=(hash_tokens(release.expanded(t)) for t in [raw,st])
    if a!=b:raise ValueError(('token mismatch',a,b))
    print('tokens',a,flush=True)
    if asm:
        x,y=(release.pack.assembly(t,'-O2') for t in [raw,st])
        assert x==y
        print('asm',build.sha(x),flush=True)
    p=file(v)
    if p.exists():assert p.read_bytes()==st,'frozen'
    elif writefile:
        assert asm
        with p.open('xb') as f:f.write(st)
    if p.exists():
        if v=='V208':assert sha(p)=='646c12a9f2d234679edda457382c32cb820996274be2479d721e1545f1060487'
        previous={'V207':'V206','V208':'V207','V209':'V208','V210':'V209','V211':'V209','V213':'V211','V214':'V213','V215':'V214'}[v]
        compile_cpp(v+'-raw',p.read_bytes(),(previous,V206 if previous=='V206' else sha(file(previous))))
        print('exact',sha(p),flush=True)
if __name__=='__main__':
    a=argparse.ArgumentParser();a.add_argument('version');a.add_argument('--write',action='store_true');a.add_argument('--asm',action='store_true')
    o=a.parse_args();make(o.version,o.write,o.asm)
