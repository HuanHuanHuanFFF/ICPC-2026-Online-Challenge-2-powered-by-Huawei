"""Inject a stop at the second DP poll. Independently check reachability and saved completions."""
from prepare import source,a,r
import csv,ctypes,subprocess as sp
p=r/'main'
orig=source('131.1').read_text(encoding='utf8')
q='''    for (int s=0; s<size; ++s) if (d[s]<=B) {
        if(!(s&4095) && seconds()>=deadline)return;'''
assert orig.count(q)==1
fixed=orig.replace(q,'''    for (int s=0; s<size; ++s) {
        // 未达到的状态也要按期计时。若完整解已经松弛成功，保留并回溯该解。
        if(!(s&4095) && seconds()>=deadline)break;
        if(d[s]>B)continue;''')
(p/'SafeDP.cpp').write_text(fixed,encoding='utf8',newline='\n')
assert ctypes.windll.kernel32.SetProcessAffinityMask(ctypes.c_void_p(-1),12)
with (a/'interrupt.csv').open('w',newline='') as out:
    wr=csv.writer(out,lineterminator='\n')
    wr.writerow(['mode','pinned','polls','saved','score'])
    for mode,prog in [('before',orig),('after',fixed)]:
        src=prog[:prog.index('\n// 把一条弧的机会成本')]
        src=src.replace('void minimumDP() {','int polls=0;\nvoid minimumDP() {')
        src=src.replace('!(s&4095) && seconds()>=deadline','!(s&4095) && ++polls>=2')
        src+='''\n}\nint main(){using namespace routing;input();minimumDP();
        printf("%d %d\\n",polls,int(record>=0));
        if(record>=0){
            assert(legal(best));
            for(int j=1;j<=n;++j)printf("%d%c",best.a[j],j==n?'\\n':' ');
        }
        }\n'''
        file=p/'minprobe.cpp'; exe=p/'minprobe.exe'
        file.write_text(src,encoding='utf8',newline='\n')
        sp.run(['g++','-O2','-std=gnu++23',file,'-o',exe],check=True,timeout=100)
        for pin in (0,1):
            n=13
            rows=[(n,1,1000)]+[(1,1,1,1)]*n+[[0]*n]*(2*n)+[(0,)]+[(2 if pin and i else 1,1 if pin and not i else n)for i in range(n)]
            file=p/f'interrupt{pin}.in'
            file.write_text('\n'.join(' '.join(map(str,line)) for line in rows)+'\n')
            result=sp.check_output([exe],input=file.read_bytes(),timeout=8).splitlines()
            polls,saved=map(int,result[0].split())
            expected=(2,1) if mode=='after' else ((1,1) if pin else (2,0))
            assert (polls,saved)==expected,(polls,saved,expected)
            score=''
            if saved:
                ans=p/'minprobe.out';ans.write_bytes(result[1]+b'\n')
                cert=sp.check_output([r.parent/'score.exe',file,ans],text=True)
                assert 'valid: yes' in cert
                score=float(cert.split()[-1])
            print(mode,pin,polls,saved,score,flush=True)
            wr.writerow([mode,pin,polls,saved,score])

