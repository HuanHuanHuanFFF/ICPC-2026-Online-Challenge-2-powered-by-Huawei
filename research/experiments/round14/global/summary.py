import re,sys,pathlib
for tag in sys.argv[1:]:
    d=pathlib.Path(tag)
    def points(f):return float(re.search('points: (\\S+)',f.read_text())[1])
    vals=[(f.stem,points(f)-points(pathlib.Path('ref')/f.name)) for f in sorted(d.glob('*.score')) if (pathlib.Path('ref')/f.name).exists()]
    for subset in [vals[:12],vals[12:],vals]:
        if not subset:continue
        v=[x[1] for x in subset]
        print(tag,len(v),round(sum(v),7),sum(x>1e-8 for x in v),sum(abs(x)<=1e-8 for x in v),sum(x< -1e-8 for x in v),round(sum(v)-max(v),7),round(min(v),6),round(max(v),6))
    log=pathlib.Path(tag+'.log')
    if log.exists():
        txt=log.read_bytes()
        try:s=txt.decode('utf-16') if txt[:2]==b'\xff\xfe' else txt.decode()
        except:continue
        vals={}
        for k,v in re.findall(r'(\w+)=(\d+(?:\.\d+)?)',s):
            vals[k]=vals.get(k,0)+float(v)
        print(vals)
