"""Retain RLAR notebooks and selected verification tables. Raw traces remain under build/cf2291/r16/work."""
import re,hashlib
from archive import write
from prepare import r,a,sha
records=[]
for lane in 'AD':
    root=r/'work'/lane
    out=a/('RLAR-'+lane)
    out.mkdir(exist_ok=True)
    for f in sorted(root.iterdir()):
        if f.is_symlink() or not f.is_file():continue
        if f.stem in ('TASK','INBOX','jump_summary','distance_summary') or f.stem.startswith('candidate'):continue
        if not re.fullmatch(r'[A-Za-z0-9._-]+',f.name):continue
        suffix=f.suffix
        use=suffix=='.md' or (suffix in ('.csv','.tsv') and f.stat().st_size<=120000)
        if suffix=='.log' and re.fullmatch(r'(summary|complete|audit|finalaudit|report|verify|check|results|displacement|validation|orderstats|wallstats)\d\d\.log',f.name) and f.stat().st_size<=40000:
            use=True
        if not use:continue
        text=f.read_text(encoding='utf-8-sig',errors='replace')
        if '\x00' in text:continue
        text=re.sub(r'(?i)(?:\b[A-Z]:[\\/]|/mnt/[a-z]/|/home/)[^\s\]\x60"<>]+','[local]',text)
        text=re.sub(r'(?i)[0-9a-f]{8}-(?:[0-9a-f]{4}-){3}[0-9a-f]{12}','[session]',text)
        path=out/(f.name+'.txt' if suffix=='.log' else f.name)
        path.write_text(text,encoding='utf8',newline='\n')
        records.append(dict(lane=lane,original=f.name,file=path.relative_to(a).as_posix(),raw_sha=sha(f),archived_sha=sha(path)))
write('rlar_evidence.csv',records)
print(len(records),'review records')
