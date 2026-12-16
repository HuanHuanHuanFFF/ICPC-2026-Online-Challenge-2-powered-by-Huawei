"""Read-only verification, optionally restore to a *new* directory. No code from archives is run.
Use the frozen copy, with the independently recorded SHA256SUMS digest as --expected.
"""
from pathlib import Path,PurePosixPath
from hashlib import sha256
import argparse,tarfile,re,os
BASE='H14-after'
BASE_SHA='7120f8a8b01da568844e6177b5f104e4dc811663dea1ee5a82ff52837bdb54b8'
LANES=('A-lead','A-blank','A-incumbent','A-revival')
DIGEST=re.compile(r'[0-9a-f]{64}')
STAGES=[f'H{v}-{t}' for v in (14,21,28,35,42,48) for t in ('before','after')][1:]
def require(ok,why):
    if not ok:raise ValueError(why)
def safe(name):
    p=PurePosixPath(name)
    require(p.parts and not p.is_absolute() and str(p)==name and '..' not in p.parts and
            not any(x.startswith('.') for x in p.parts) and '\\' not in name and
            not any(ord(c)<32 or ord(c)==127 for c in name),('unsafe path',name))
    return p
def hashfile(path):
    h=sha256()
    require(not path.is_symlink() and path.is_file(),('not a file',path))
    with path.open('rb') as src:
        while True:
            b=src.read(1024*1024)
            if not b:return h.hexdigest()
            h.update(b)
def index(path):
    require(not path.is_symlink() and path.is_file(),('missing',path))
    out={}
    with path.open(encoding='utf8') as src:
        for n,line in enumerate(src,1):
            h,sep,name=line.rstrip('\n').partition('  ')
            require(DIGEST.fullmatch(h) and sep and name not in out,('bad index',path,n))
            safe(name);out[name]=h
    require(out,('empty index',path))
    return out
def verify_root(root,want):
    require(root.name in STAGES and not root.is_symlink() and root.is_dir(),('bad stage',root))
    h=root/'SHA256SUMS'
    require(hashfile(h)==want,('stage digest mismatch',root))
    rows=index(h)
    # No path from a manifest may leave the snapshot via an intermediate symlink.
    for name,digest in rows.items():
        dest=root/name
        require(dest.resolve().is_relative_to(root.resolve()),('outside snapshot',name))
        require(hashfile(dest)==digest,('snapshot component mismatch',root,name))
    required={'ARCHIVES.sha256','ADDITIONS.tsv','REMOTE.tsv','SOURCES.tsv'}
    required|={lane+'/RESEARCH.sha256' for lane in LANES}
    if root.name==BASE:
        required|={lane+'/research.tar.gz' for lane in LANES}
        require(want==BASE_SHA,('wrong full anchor',want))
    else:
        required|={'PARENT.tsv','RESTORE-A.py'}
        required|={lane+'/'+name for lane in LANES for name in ('delta.tar.gz','MODES.tsv')}
    require(required.issubset(rows),('missing metadata',root,required-set(rows)))
    return rows
def chain(root,expected):
    out=[]
    while True:
        verify_root(root,expected);out.append(root)
        if root.name==BASE:break
        fields=(root/'PARENT.tsv').read_text(encoding='ascii').splitlines()
        require(len(fields)==2 and fields[0]=='parent\tsha256sums',('bad parent file',root))
        older,expected=fields[1].split('\t')
        require(DIGEST.fullmatch(expected) and older in STAGES and STAGES.index(older)<STAGES.index(root.name),
                ('invalid parent',root,older))
        root=root.parent/older
    return out[::-1]
def modes_for(folder,full):
    out={}
    with (folder/'MODES.tsv').open(encoding='utf8') as src:
        for raw in src:
            mode,name=raw.rstrip('\n').split('\t')
            require(mode in ('644','755') and name in full and name not in out,('invalid mode',folder,name))
            out[name]=int(mode,8)
    require(out.keys()==full.keys(),('missing mode',folder))
    return out
def lane_plan(roots,lane):
    plans=[];prev={};source={};modes=None
    for root in roots:
        folder=root/lane
        full=index(folder/'RESEARCH.sha256')
        diff={name:h for name,h in full.items() if prev.get(name)!=h}
        if root.name!=BASE:modes=modes_for(folder,full)
        source={name:root.name if name in diff else source[name] for name in full}
        plans.append((root,diff))
        prev=full
    return plans,prev,source,modes
def verify_lane(roots,lane,target=None):
    plans,latest,source,modes=lane_plan(roots,lane)
    out=None if target is None else target/lane
    if out is not None:out.mkdir(mode=0o700)
    seen=set()
    for root,remaining in plans:
        archive=root/lane/('research.tar.gz' if root.name==BASE else 'delta.tar.gz')
        count=len(remaining)
        with tarfile.open(archive,mode='r|gz') as tar:
            for item in tar:
                name=item.name;safe(name)
                require(item.isreg() and not item.issparse() and item.size<=32*1024**2 and item.size>=0 and
                        item.mode in (0o644,0o755) and name in remaining,('bad archive member',archive,name))
                h=remaining.pop(name)
                with tar.extractfile(item) as src: data=src.read()
                require(len(data)==item.size and sha256(data).hexdigest()==h,('member sha',archive,name))
                if source.get(name)!=root.name:continue
                require(name not in seen and h==latest[name],('unexpected origin',name))
                seen.add(name)
                if out is not None:
                    dst=out/name
                    dst.parent.mkdir(parents=True,exist_ok=True)
                    require(dst.parent.resolve().is_relative_to(out.resolve()),('path escape',dst))
                    with dst.open('xb') as f:f.write(data)
                    dst.chmod(item.mode if modes is None else modes[name])
        require(not remaining,('unread entries',archive,len(remaining)))
        print(root.name,lane,'archive member hashes checked:',count)
    require(seen==latest.keys(),('incomplete reconstruction',lane))
    if out is not None:
        for name,h in latest.items():
            f=out/name
            require(hashfile(f)==h,('restored sha',name))
            if modes is not None:require(f.stat().st_mode&0o777==modes[name],('restored mode',name))
    print(lane,'latest file hashes:',len(latest))
def process(root,expected,target=None):
    roots=chain(root,expected)
    if target is not None:
        target=Path(target)
        require(not target.exists() and not target.is_symlink(),('use a new directory',target))
        require(not target.resolve().is_relative_to(root.parent.resolve()),'restore outside frozen/')
        target.mkdir(mode=0o700)
        (target/'RESTORATION-INCOMPLETE.txt').write_text('Incomplete. Never use unless RESTORED.txt exists.\n')
    for lane in LANES:verify_lane(roots,lane,target)
    if target is not None:
        (target/'RESTORED.txt').write_text(f'{root.name}\nSHA256SUMS {expected}\n')
        (target/'RESTORATION-INCOMPLETE.txt').unlink()
    print('verified chain',','.join(z.name for z in roots),'tip',expected)
if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('stage',type=Path)
    parser.add_argument('--expected',required=True)
    parser.add_argument('--restore-new',type=Path,default=None)
    opts=parser.parse_args()
    process(opts.stage.absolute(),opts.expected,opts.restore_new)
