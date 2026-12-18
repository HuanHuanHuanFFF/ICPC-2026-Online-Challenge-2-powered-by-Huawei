import zipfile,stat,sys,os,hashlib
from pathlib import Path,PurePosixPath
root=Path(__file__).resolve().parent.parent
src=root.parent/'library-read-b4i8jw5x/CF2291A-probes.zip'
assert hashlib.sha256(src.read_bytes()).hexdigest()=='7dd2ec4c835e5c070c5fb05f654ebcb18672a2f6509fdf2e5f5347698bd87f6b'
archive=zipfile.ZipFile(src); paths=set(); total=0
for i in archive.infolist():
 p=PurePosixPath(i.filename); mode=i.external_attr>>16; typ=stat.S_IFMT(mode)
 assert not p.is_absolute() and p.parts and all(x not in ('','..','.') and ':' not in x and '\\' not in x for x in p.parts),i.filename
 assert typ in (0,stat.S_IFREG,stat.S_IFDIR) and i.filename not in paths and not (i.flag_bits&1),i.filename
 assert i.file_size<=10*1024*1024 and i.compress_size>=0
 total+=i.file_size;paths.add(i.filename)
assert total<=32*1024*1024 and len(paths)<512 and archive.testzip() is None
out=root/'artifact';manifest=[]
for i in archive.infolist():
 dest=out.joinpath(*PurePosixPath(i.filename).parts);assert dest.resolve().is_relative_to(out.resolve())
 if i.is_dir():dest.mkdir(parents=True,exist_ok=True);continue
 dest.parent.mkdir(parents=True,exist_ok=True)
 d=archive.read(i);dest.write_bytes(d);manifest.append((i.filename,len(d),f'{i.CRC:08x}',hashlib.sha256(d).hexdigest()))
(root/'raw/archive_manifest.tsv').write_text('path\tbytes\tcrc32\tsha256\n'+''.join('\t'.join(map(str,row))+'\n' for row in manifest))
print('validated',len(paths),total,'files',len(manifest))
