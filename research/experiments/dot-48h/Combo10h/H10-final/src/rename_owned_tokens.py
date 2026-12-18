#!/usr/bin/env python3
"""Only rename single-TU identifiers absent from all included compiler headers.
A bijective inverse must reconstruct the complete preprocessed token stream.
Not used to hide code; this preserves more independent mechanisms under source limit.
"""
from pathlib import Path
import collections,itertools,json,re,string,subprocess,sys
source=Path(sys.argv[1]);dest=Path(sys.argv[2]);txt=source.read_text()
token=re.compile(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|[A-Za-z_]\w*|(?:\d|\.\d)(?:[\w\']|\.(?!\.)|(?<=[eEpP])[+-])*|<=>|\.\.\.|<<=|>>=|->\*|->|::|\.\*|&&|\|\||\+\+|--|<<|>>|[+*/%&|^<>=!\-]=|##|\s+|.',re.S)
isword=lambda s:re.fullmatch(r'[a-zA-Z]\w*',s,re.ASCII) is not None
lines=txt.splitlines(keepends=True)
include='\n'.join(l for l in lines if re.match(r'\s*#\s*include\b',l))
def pre(stmt):
 p=subprocess.run(['g++','-O2','-std=gnu++23','-x','c++','-E','-P','-'],input=stmt,text=True,capture_output=True,check=True)
 return p.stdout
assert not any(x in txt for x in ('##','__LINE__','__FILE__','asm(','asm (')), 'manual review required'
hdr={t for t in token.findall(pre(include))if isword(t)}
macros=subprocess.run(['g++','-O2','-std=gnu++23','-x','c++','-E','-dM','-'],input=include,text=True,capture_output=True,check=True).stdout
hdr.update(t for t in token.findall(macros)if isword(t))
keywords=set('alignas alignof and and_eq asm auto bitand bitor bool break case catch char char8_t char16_t char32_t class compl concept const consteval constexpr constinit const_cast continue co_await co_return co_yield decltype default delete do double dynamic_cast else enum explicit export extern false final float for friend goto if import inline int long module mutable namespace new noexcept not not_eq nullptr operator or or_eq override private protected public register reinterpret_cast requires return short signed sizeof static static_assert static_cast struct switch template this thread_local throw true try typedef typeid typename union unsigned using virtual void volatile wchar_t while xor xor_eq main'.split())
keep=set('gnu vector_size target always_inline noinline aligned flatten optimize cold hot noreturn deprecated maybe_unused used unused packed weak pure const nonnull constructor destructor visibility section cleanup access alloc_size sanitize_address memcmp strcmp'.split())
for feature in re.findall(r'\[\[.*?\]\]|__attribute__\s*\(\(.*?\)\)',txt,flags=re.S):
   keep.update(t for t in token.findall(feature)if isword(t))
for l in lines:
 if re.match(r'\s*#',l) or re.search(r'\b(?:assert|static_assert)\s*\(',l):
    keep.update(t for t in token.findall(l)if isword(t))
original=token.findall(txt);assert ''.join(original)==txt
freq=collections.Counter(t for t in original if isword(t))
seen=set(freq)|hdr|keywords|keep
alpha=string.ascii_letters;alnum=alpha+string.digits
aliases=iter(a+b for a in alpha for b in alnum if a+b not in seen)
floor=3 if '--deep' in sys.argv else 10
old=sorted([w for w,n in freq.items()if (len(w)-2)*n>=floor and len(w)>2 and w not in hdr|keywords|keep],
           key=lambda x:(-(len(x)-2)*freq[x],x))
lookup=dict(zip(old,aliases));inv={v:k for k,v in lookup.items()}
short=''.join(lookup.get(t,t)for t in original)
oldp=[t for t in token.findall(pre(txt))if not t.isspace()]
newp=[inv.get(t,t)for t in token.findall(pre(short))if not t.isspace()]
if oldp!=newp:
 for i,(a,b) in enumerate(zip(oldp,newp)):
    if a!=b:raise ValueError(('inverse preprocessor token mismatch',i,oldp[max(0,i-5):i+6],newp[max(0,i-5):i+6]))
 raise ValueError('preprocessor stream length differs')
dest.write_text(short)
j={'source_bytes':len(txt.encode()),'shortened_bytes':len(short.encode()),'pp_tokens_inverse_equal':len(oldp),'identifier_count':len(lookup),'renames':lookup}
Path(str(dest)+'.renames.json').write_text(json.dumps(j,indent=2)+'\n')
print({k:v for k,v in j.items()if k!='renames'},flush=True)
