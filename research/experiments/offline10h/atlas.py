"""Token dictionary for producing a single C++ source. Use only after full preprocessor and assembly checks."""
from publish import LEX,size,hash_tokens,lattice_release,grid_release,release
import collections,re
from functools import lru_cache
@lru_cache(maxsize=220000)
def need(a,b):
    if not a or not b:return False
    if a.endswith(b'/') and b[:1] in [b'/',b'*']:return True
    if a==b'.' and b==b'.':return True
    if a[:1] in b'0123456789.' and b[:1] in b'._0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ':return True
    if a[-1:] in [b"'",b'"'] and b[:1].isalpha():return True
    return LEX.findall(a+b)!=[a,b]
def flat(t):
    out=[];old=b''
    for v in t:
        if need(old,v):out.append(b' ')
        out.append(v);old=v
    return b''.join(out)
def bits(t):
    return len(flat(t))
def read(data):
    a=lattice_release.loops(grid_release.fold(data))
    lines=release.pack.shorten(a,limit=1,compact=True,single=True).splitlines()
    heads=[];prose=[];macros={}
    for line in lines:
        if not line.startswith(b'#'):
            prose.append(LEX.findall(line))
        elif line.startswith(b'#define ') and b'(' not in line.split()[1]:
            m=line.split(maxsplit=2)
            macros[m[1]]=LEX.findall(m[2])
        else:heads.append(line)
    return heads,macros,prose
def render(heads,macros,prose):
    parts=heads+[b'#define '+k+b' '+flat(v) for k,v in macros.items()]
    parts.extend(flat(t) for t in prose)
    return b'\n'.join(parts)+b'\n'
def obj(name,t):
    return len(name)+len(flat(t))+11
def reduce_macros(macros,prose):
    # Drop aliases whose last few surviving uses no longer pay for their directive.
    while True:
        hist=collections.Counter(x for a in list(macros.values())+prose for x in a)
        bad=next((k for k,t in macros.items() if (bits(t)-len(k))*hist[k]<=obj(k,t)),None)
        if bad is None:return
        t=macros.pop(bad)
        for row in list(macros.values())+prose:
            if bad not in row:continue
            row[:]=[z for x in row for z in (t if x==bad else [x])]
def atlas(data,target=65280,verbose=False):
    heads,macros,prose=read(data)
    names=set(LEX.findall(data))|set(macros)
    pool=iter(bytes((i,j)) for i in b'mqzpJTASQWvuyoeartBGHCKMZxk' for j in b'0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ' if bytes((i,j)) not in names)
    incoming=render(heads,macros,prose)
    if verbose:print('starting',size(incoming),len(macros),flush=True)
    for round0 in range(17):
        if size(incoming)<=target:return incoming
        occ={}
        for k,row in enumerate(prose):
            for width in (2,3,4,5,6,7,8,9,10,12,14,16,20,24,32):
                last=-1
                for j,w in enumerate(row):
                    if w==b'Ck' or w[:1] in [b'"',b"'"]:last=j
                    if j-last<width:continue
                    p=tuple(row[j+1-width:j+1]);q=occ.get(p)
                    if q is None:occ[p]=(k,j+1-width)
                    elif isinstance(q,list):q.append((k,j+1-width))
                    else:occ[p]=[q,(k,j+1-width)]
        candidates=[]
        for p,hits in occ.items():
            if not isinstance(hits,list):continue
            w=len(p);b=bits(p);price=b+13
            if len(hits)*(b-2)<=price:continue
            z=[];a=c=-1;s=-price
            for k,j in hits:
                if a==k and j<c:continue
                row=prose[k];l=row[j-1] if j else b'';r=row[j+w] if j+w<len(row) else b''
                gain=b-2+need(l,p[0])+need(p[-1],r)-need(l,b'm0')-need(b'm0',r)
                if gain>0:s+=gain;z.append((k,j));a=k;c=j+w
            if s>0:candidates.append((s,p,z,price))
        del occ
        candidates.sort(reverse=True)
        mask=[bytearray(len(t)) for t in prose]
        repl=collections.defaultdict(list);count=0
        for gain,p,hits,cost in candidates:
            if count>=120:break
            w=len(p)
            left=[(k,j) for k,j in hits if not any(mask[k][j:j+w])]
            if (gain+cost)*len(left)<=cost*len(hits):continue
            name=next(pool);macros[name]=list(p);count+=1
            for k,j in left:
                repl[k].append((j,w,name))
                mask[k][j:j+w]=b'\x01'*w
        for k,changes in repl.items():
            for j,w,name in sorted(changes,reverse=True):prose[k][j:j+w]=[name]
        reduce_macros(macros,prose)
        data0=render(heads,macros,prose)
        if verbose:print(round0,size(data0),len(macros),count,flush=True)
        if size(data0)>=size(incoming):break
        incoming=data0
    return incoming
if __name__=='__main__':
    from lab import SRC,build
    import splice
    raw=splice.full();data=atlas(raw,verbose=True,target=61000)
    print('LF',len(data),'CRLF',size(data),'sha',build.sha(data))
    (SRC/'atlas.cpp').write_bytes(data)
    print('expanded',hash_tokens(release.expanded(raw))==hash_tokens(release.expanded(data)))
