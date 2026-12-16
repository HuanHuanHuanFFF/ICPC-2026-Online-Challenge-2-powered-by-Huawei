"""Standalone (no hints) candidate trial of the priced assignment rescue."""
import ranktree
from release import *
from sweep import sweep_code
from cut_archive import rebuild
def optimized(z,cap='.32'):
    z=one(z,'if(!z&&!ok)RankCut::run(end,B);','if(!z&&!ok&&cpu()<end)RankCut::run(LIMIT*'+cap+',B);')
    z=one(z,'c+=z.U[i]+z.V0[i];','c+=a[z.col[i]][i];')
    z=one(z,'if(cpu()>=end||cheap.c==lower||cheap.c<=goal)return;',
          'if(updates>2048||cpu()>=end||cheap.c==lower||cheap.c<=goal)return;')
    z=one(z,'if(!z.advance(e.x)||!z.advance(e.y))abort();','if(!z.advance(e.x)||!z.advance(e.y)){timeout=true;return;}')
    z=one(z,'if(e.val==lambda)return;','if(timeout||e.val==lambda)return;')
    z=one(z,'if(updates>2048||cpu()>=end','if(timeout||updates>2048||cpu()>=end')
    z=z.replace('if(lb>=cheap.c)return;','if(lb>=cheap.c||lb>goal)return;')
    z=one(z,'lower=value(z);peak=max(peak,lower);','lower=value(z);')
    return z
def trim(data):
    return b'\n'.join(x.strip() for x in data.splitlines() if x.strip() and not x.strip().startswith(b'//'))+b'\n'
def lab_source(v,cap='.32',header=None):
    if header is None:header=ranktree.augment()
    src=one(production(v).decode(),sweep_code(),optimized(header,cap))
    assert 'OFF_' not in src and 'fopen(' not in src and 'getenv(' not in src
    return trim(src.encode())
def pack_lab(src,asm=False):
    packed=pack.shorten(src,limit=65100,compact=True,single=True)
    print('lab',len(src),'LF',len(packed),'CRLF',len(packed)+packed.count(b'\n'),build.sha(packed),flush=True)
    assert len(packed)+packed.count(b'\n')<=65535 and packed.isascii()
    assert expanded(packed)==expanded(src)
    if asm:assert pack.assembly(packed,'-O2')==pack.assembly(src,'-O2')
    return packed
def test_build(name,v='V202',cap='.32',header=None):
    src=lab_source(v,cap,header)
    packed=pack_lab(src)
    fn=build.SRC/(name+'-raw.cpp');fn.write_bytes(packed)
    build.compile_solver(name+'-raw',fn,build.PARENTS[RELEASES[v][0]])
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--make',action='store_true')
    p.add_argument('--name',default='R25');p.add_argument('--parent',default='V202')
    p.add_argument('--cap',default='.32');p.add_argument('--run');p.add_argument('--slots',type=int,default=2)
    p.add_argument('--until')
    o=p.parse_args()
    if o.make:test_build(o.name,o.parent,o.cap)
    if o.run:
        import tree_cases
        names=rebuild()
        if tree_cases.COLD.exists():names+=[x['case'] for x in tree_cases.remake()]
        execute(o.run,[(o.name+'-raw',f,4.52,0) for f in names],o.slots,
            dt.datetime.fromisoformat(o.until).timestamp() if o.until else None,False,timeout=5.)
        report(o.run)
