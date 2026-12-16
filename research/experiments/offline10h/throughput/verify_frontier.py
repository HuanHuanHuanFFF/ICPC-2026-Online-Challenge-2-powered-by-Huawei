"""Build the P17 oracle only in the ignored lane directory."""
from labfast import *
import frontiers as fr
def hbound(seq,k):
    n=len(seq);keys=[x.bit_length()-1 for x in seq]
    slots=[0]*k;count=0
    for a in range(k):
        if a!=keys[0]:slots[a]=1<<count;count+=1
    x=0;seen=[0]*k
    for i in range(1,n):
        a,b=keys[i-1],keys[i]
        if a!=b:
            x^=slots[b];slots[a],slots[b]=slots[b],slots[a]
        for j in range(k-1):seen[j]+=(x>>j)&1
    return sum(v*(n-v) for v in seen)
def prepare():
    output=WORK/'fans.in'
    with output.open('w') as file:
        for f in sorted((OLD/'runs'/'ref').glob('dev0-*__AL262__5__7189214737.json')):
            j=json.loads(f.read_text());p=OLD/'cases'/(j['case']+'.in')
            assert sha(p)==j['input_sha']
            n,l,r,anc,desc=fr.instance(p)
            order=[x-1 for x in j['order']];k,color=fr.cover(order,l,r,desc)
            body=p.read_bytes().split()[3+4*n+2*n*n:]
            m=int(body[0]);chain=body[1:1+2*m];bounds=body[1+2*m:]
            print(j['case'],n,k,m,hbound(color,k),file=file)
            print(*j['order'],file=file);print(b' '.join(bounds).decode(),file=file)
            head=p.read_bytes().split(None,3+4*n)
            print(int(head[2])-j['cost'],file=file)
            so=sp=0
            for x in order:
                so+=int(head[3+4*x+1]);sp+=int(head[3+4*x+2])
                print(so,sp,file=file)
            print(b' '.join(chain).decode(),file=file)
    return output
def verify():
    inp=prepare()
    name=WORK/'fan.exe'
    run(['g++','-O3','-std=gnu++23',str(HERE/'frontier_check.cpp'),'-o',str(name)],subprocess.DEVNULL,{},'cc',15)
    with inp.open('rb') as f:st,out,err=run([str(name)],f,{},'p17',12)
    print(st,err.decode(),flush=True)
    assert len(out.splitlines())==17
    (HERE/'fans.csv').write_bytes(out.replace(b'\r\n',b'\n'))
    (HERE/'fan-test.txt').write_bytes(err.replace(b'\r\n',b'\n'))
    print('budget',cost())
if __name__=='__main__':
    begin=time.process_time();verify();print('controller cpu',time.process_time()-begin)
