"""P19. Include previously audited parser, allow structurally legal over-budget optima."""
from whole import prepare
from labfast import *
def main():
    p,_=prepare()
    pre=(HERE/'whole.cpp').read_text().split('int main(){')[0]
    pre=one(pre,'assert(obj.c<=B&&obj.g>0);','assert(obj.c>0&&obj.g>0);')
    source=WORK/'mosaic.cpp';source.write_text(pre+(HERE/'mosaic.cpp').read_text())
    exe=WORK/'mosaic.exe'
    run(['g++','-O3','-std=gnu++23','-I',str(HERE),str(source),'-o',str(exe)],subprocess.DEVNULL,{},'cc',9)
    with p.open('rb') as f:st,out,err=run([str(exe)],f,{},'p19',9)
    assert len(out.splitlines())==193
    (HERE/'mosaic.csv').write_bytes(out.replace(b'\r\n',b'\n'))
    (HERE/'mosaic-orders.txt').write_bytes(err.replace(b'\r\n',b'\n'))
    print(st,err.splitlines()[0],cost())
    for stage in ['warm','short','long']:
        r=[x for x in read(HERE/'mosaic.csv') if x['stage']==stage]
        print(stage,len(r),sum(float(x['tangent'])==0 for x in r),sum(int(x['contacts'])>0 for x in r),sum(int(x['legal']) for x in r),sum(int(x['legal'])*max(0,float(x['delta'])) for x in r),statistics.median(float(x['whole_us']) for x in r))
if __name__=='__main__':main()
