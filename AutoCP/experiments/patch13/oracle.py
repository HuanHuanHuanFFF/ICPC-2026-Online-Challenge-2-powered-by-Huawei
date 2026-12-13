import sys,csv,subprocess as sp,math
from run import cases,compileit,score,root
def run(tag,count,k):
    folder=root/tag
    folder.mkdir()
    exe=compileit(folder,'oracle',True)
    sp.run([exe,'--hall'],check=True)
    with (folder/'results.csv').open('w',newline='') as f, (folder/'external.csv').open('w',newline='') as g:
        wr=csv.writer(f)
        wr.writerow('name i all lock true fixed proposed free arcs gift stable init term paid'.split())
        ext=csv.writer(g)
        ext.writerow('name base true fixed proposed free gift stable'.split())
        for name,inp,saved in cases('all'):
            with inp.open('rb') as fin:
                r=sp.run([exe,saved,str(count),str(k)],stdin=fin,capture_output=True,check=True,timeout=35)
            for line in r.stderr.decode().splitlines():
                wr.writerow([name,*line.split()])
            f.flush()
            out=[];cache={}
            for arm,line in zip('true fixed proposed free gift stable'.split(),r.stdout.splitlines(),strict=True):
                dest=folder/f'{name}.{arm}.out';dest.write_bytes(line+b'\n')
                if line not in cache:cache[line]=score(inp,dest)
                out.append(cache[line])
            base=score(inp,saved);ext.writerow([name,base,*out]);g.flush()
            print(name,*['%+.5f'%(v-base)for v in out],flush=True)
def report(tag):
    folder=root/tag
    data=list(csv.DictReader((folder/'results.csv').open()))
    for x in data:
        for key in x:
            if key!='name':x[key]=float(x[key])
    pos=lambda rows,key:[r for r in rows if r[key]>1.e-10]
    print('sets',len(data),'matched',sum(r['lock']>-1.e80 for r in data))
    print('upper+ true+ lock+ fixed+ proposed+ unforced+',
          *[len(pos(data,k))for k in 'all true lock fixed proposed free'.split()])
    possible=pos(data,'true')
    hints=pos(possible,'arcs')
    for label,rows in [('all',possible),('hints',hints),('many',[r for r in hints if r['arcs']>=3]),('hard',[r for r in hints if not r['init']])]:
        print(label,len(rows))
        for key in 'true fixed proposed free gift stable init term paid'.split():
            v=pos(rows,key)
            print(key,len(v),round(sum(r[key] for r in v),6))
    ext=list(csv.DictReader((folder/'external.csv').open()))
    for key in 'true fixed proposed free gift stable'.split():
        print('external best',key,round(sum(float(r[key])-float(r['base']) for r in ext),6))
        for r in ext:
            expected=max([0]+[x[key] for x in data if x['name']==r['name']])
            assert abs(expected-float(r[key])+float(r['base']))<1e-8
if __name__=='__main__':
    tag=sys.argv[1]
    if len(sys.argv)>2:run(tag,*map(int,sys.argv[2:]))
    report(tag)
