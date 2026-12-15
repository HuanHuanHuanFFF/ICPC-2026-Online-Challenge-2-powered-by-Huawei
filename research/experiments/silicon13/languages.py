"""Portable integer seam benchmark. No solver output, no contest submission.
The score surrogate here is gain in thousandths minus 72*risk. Test
changes of three edges and exact budget deltas over two 500-job instances.
Every implementation must return both winner hashes, including V8 Number.
"""
from lab import *
import shutil
env=os.environ.copy()
env['PATH']=str(tool/'rust'/'bin')+os.pathsep+env['PATH']
def write(name,data):
    f=d/name;f.write_text(data,encoding='utf8')
    return f
# 500 nodes, 2 sentinel positions, dense 502x502 directed scores.
# In each of 4096 iterations, re-evaluate all admissible third cuts.
# Hash stays below 2^48. Max prefix cross product <= 1.25e14 < 2^53.
c=r'''
#include <stdio.h>
#include <stdlib.h>
typedef long long I;
static I o[502],p[502],w[252004];
int main(int argc,char** argv){
 int seed=atoi(argv[1]),n=atoi(argv[2]); I code=0,score=0;
 for(int j=1;j<=500;j++){o[j]=o[j-1]+(j*31493+seed)%50001;p[j]=p[j-1]+1+(j*1289+seed)%10000;}
 for(int j=0;j<252004;j++)w[j]=(I)(j*7199+seed)%100001-72*((j*4217+seed)%1001);
 for(int k=0;k<n;k++){
  int a=(k*5+seed)%99,b=100+(31*k+seed)%146,pick=0;
  I best=-1000000,lo=o[b]-o[a],pr=p[b]-p[a];
  I base=w[502*a+b+1]-w[502*a+a+1]-w[502*b+b+1];
  for(int t=b+1;t<=500;t++){
   I dc=(o[t]-o[b])*pr-(p[t]-p[b])*lo;
   I gain=base+w[502*b+t+1]+w[502*t+a+1]-w[502*t+t+1];
   if(dc<=2000000000 && gain>best){best=gain;pick=t;}
  }
  code+=(I)(k+1)*pick;score+=best;
 }
 printf("%lld %lld\n",code,score);
}
'''
java='''class Cut { public static void main(String[] args){
int seed=Integer.parseInt(args[0]),n=Integer.parseInt(args[1]);
long code=0,score=0;
long[] o=new long[502],p=new long[502],w=new long[252004];
'''+c[c.index(' for(int j'):c.index(' printf(')].replace('(I)','(long)').replace('I ','long ')+'''
System.out.println(code+" "+score);}}
'''
js='''let seed=Number(process.argv[2]),n=Number(process.argv[3]);
let code=0,score=0;
const o=new Float64Array(502),p=new Float64Array(502),w=new Float64Array(252004);
'''+c[c.index(' for(int j'):c.index(' printf(')].replace('(I)','').replace('I ','let ').replace('int ','let ')+'''
console.log(code,score);
'''
go=r'''package main
import ("fmt";"os";"strconv")
func main(){
 seed,_:=strconv.Atoi(os.Args[1]);n,_:=strconv.Atoi(os.Args[2])
 var o,p [502]int;var w [252004]int
 code,score:=0,0
 for j:=1;j<=500;j++ {o[j]=o[j-1]+(j*31493+seed)%50001;p[j]=p[j-1]+1+(j*1289+seed)%10000}
 for j:=0;j<252004;j++ {w[j]=(j*7199+seed)%100001-72*((j*4217+seed)%1001)}
 for k:=0;k<n;k++{
  a,b,pick:=(k*5+seed)%99,100+(31*k+seed)%146,0
  best,lo,pr:=-1000000,o[b]-o[a],p[b]-p[a]
  base:=w[502*a+b+1]-w[502*a+a+1]-w[502*b+b+1]
  for t:=b+1;t<=500;t++{
    dc:=(o[t]-o[b])*pr-(p[t]-p[b])*lo
    gain:=base+w[502*b+t+1]+w[502*t+a+1]-w[502*t+t+1]
    if dc<=2000000000 && gain>best {best=gain;pick=t}
  };code+=(k+1)*pick;score+=best
 };fmt.Println(code,score)
}'''
rs=r'''fn main(){
 let args=std::env::args().skip(1).map(|x|x.parse::<usize>().unwrap()).collect::<Vec<_>>();
 let (seed,n)=(args[0],args[1]);let mut o=[0i64;502];let mut p=o;let mut w=vec![0i64;252004];
 let (mut code,mut score)=(0,0);
 for j in 1..=500{o[j]=o[j-1]+((j*31493+seed)%50001) as i64;p[j]=p[j-1]+1+((j*1289+seed)%10000) as i64;}
 for j in 0..252004{w[j]=((j*7199+seed)%100001)as i64-72*((j*4217+seed)%1001) as i64;}
 for k in 0..n{
 let (a,b,mut pick)=((k*5+seed)%99,100+(31*k+seed)%146,0);
 let (mut best,lo,pr)=(-1000000,o[b]-o[a],p[b]-p[a]);
 let base=w[502*a+b+1]-w[502*a+a+1]-w[502*b+b+1];
 for t in b+1..=500{
 let dc=(o[t]-o[b])*pr-(p[t]-p[b])*lo;
 let gain=base+w[502*b+t+1]+w[502*t+a+1]-w[502*t+t+1];
 if dc<=2000000000 && gain>best{best=gain;pick=t;}
 }code+=(k+1)*pick;score+=best;
 }println!("{} {}",code,score)
}'''
py=r'''import sys
seed,n=map(int,sys.argv[1:])
def run(seed,n):
 o=[0]*502;p=o.copy();w=[0]*252004;code=score=0
 for j in range(1,501):
    o[j]=o[j-1]+(j*31493+seed)%50001;p[j]=p[j-1]+1+(j*1289+seed)%10000
 for j in range(252004):w[j]=(j*7199+seed)%100001-72*((j*4217+seed)%1001)
 for k in range(n):
    a,b,pick=(k*5+seed)%99,100+(31*k+seed)%146,0
    best,lo,pr=-1000000,o[b]-o[a],p[b]-p[a]
    base=w[502*a+b+1]-w[502*a+a+1]-w[502*b+b+1]
    for t in range(b+1,501):
        dc=(o[t]-o[b])*pr-(p[t]-p[b])*lo
        gain=base+w[502*b+t+1]+w[502*t+a+1]-w[502*t+t+1]
        if dc<=2000000000 and gain>best:best=gain;pick=t
    code+=(k+1)*pick;score+=best
 print(code,score)
run(seed,n)'''
def main():
    g14=tool/'mingw64'/'bin'
    jdk=Path(os.environ.get('PERF_JDK',Path(shutil.which('javac')).parents[1]))/'bin'
    def compile(args,folder=None):
        en=env.copy()
        if folder:en['PATH']=str(folder)+os.pathsep+en['PATH']
        sp.run(args,cwd=d,check=True,env=en)
    build(c,'cutpp')
    compile([g14/'gcc.exe','-std=c11','-O2','-static',write('cut.c',c),'-o','cutc.exe'],g14)
    compile([tool/'rust'/'bin'/'rustc.exe','-O','--edition=2024',write('cut.rs',rs),'-o','cutrs.exe'])
    compile(['go','build','-o','cutgo.exe',write('cut.go',go)])
    compile([jdk/'javac.exe',write('Cut.java',java)])
    cfg={'cpp':[d/'cutpp.exe'],'c':[d/'cutc.exe'],'rs':[d/'cutrs.exe'],'go':[d/'cutgo.exe'],
         'java':[jdk/'java.exe','-XX:+UseSerialGC','-XX:TieredStopAtLevel=1','-cp',d,'Cut'],
         'node':['node',write('cut.js',js)],'python':[sys.executable,write('cut.py',py)]}
    with (here/'language.csv').open('x',newline='') as f:
        w=csv.writer(f);w.writerow(['name','seed','rounds','wall_ms','code','score'])
        for seed in (199,5011,17933):
            for rounds in [4096,65536]:
                expected=None
                for name,args in cfg.items():
                    if name=='python' and rounds>4096:continue
                    t=time.perf_counter()
                    out=sp.check_output([*args,str(seed),str(rounds)],cwd=d,timeout=15).decode().strip()
                    ms=(time.perf_counter()-t)*1000
                    if expected is None:expected=out
                    assert expected==out,(name,seed,out,expected)
                    print(name,rounds,round(ms,2),flush=True)
                    w.writerow([name,seed,rounds,ms,*out.split()])
if __name__=='__main__':main()

