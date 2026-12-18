from bench10 import *
import publish
P='79d9df1d43d0cb912e9098516ff6eb5e653f45b4e20e3dea1a8caf15bd0e689b'
def integrate(steady=False):
    assert sha(publish.file('V214'))==P
    h=(HERE/'sample.hpp').read_text()
    if steady:
        h=one(one(one(h,'kept,mode,live','kept,live'),'    if(!mode)return;\n',''),'(mode==2?0.:mode==3?-.34:.34)*','.34*')
    s=one(publish.full('V214').decode(),'void chained(double end){',h+'\nvoid chained(double end){')
    return one(s,'Flux::capture(progress);','if(!(chains&15))Sample::tick(progress);Flux::capture(progress);')
def source():
    return harness(integrate(),'Sample',stats=r'''fprintf(stderr,"Hist %d %d %d %.6f\n",Sample::kept,Sample::live,Sample::head,Sample::nextStart);''')
if __name__=='__main__':
    a=argparse.ArgumentParser();a.add_argument('--make',action='store_true');a.add_argument('--run',action='store_true')
    a.add_argument('--variants',default='0,1,2,3');a.add_argument('--dev',default='2');a.add_argument('--slots',type=int,default=1)
    a.add_argument('--seconds',type=float,default=4.52);a.add_argument('--label',default='t85')
    p=a.parse_args()
    if p.make:modes('T85',source(),range(4),parent=('V214',P))
    if p.run:
        j=panel(['T85_'+k for k in p.variants.split(',')],dev(*map(int,p.dev.split(','))),p.seconds,[819442811,543308189] if p.label=='t85' else [711223129,170354201])
        execute(p.label,j,p.slots);report(p.label,'T85_0',True)
