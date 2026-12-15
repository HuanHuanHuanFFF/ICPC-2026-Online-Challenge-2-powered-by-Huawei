"""Fuse V111 with V131.2 by borrowing order constraints only. Never install the donor."""
from prepare import r,source,sha
import re
out=r/'main'
s=source('131.2').read_text(encoding='utf8')
t=source(133).read_text(encoding='utf8')
prefix=t[t.index('namespace Prefix {'):t.index('/** 先确保费用可行')]
start=prefix.index('    Route t{};',prefix.index('void run(double end)'))
prefix=prefix[:start]+'''    for(int k=0;k<2;k++){
        Route t{};
        for(int i=1;i<=n;i++)t.a[i]=(k?cheapest:best).a[i];
        if(t.a[n]==0) continue;
        t.count();
        if(legal(t)) Boundary::store(t);
    }
}
}
'''
prefix=prefix.replace('seconds()+.32','seconds()+.14')
prefix=prefix.replace('让原接缝搜索只需在这一费用起点上继续改善。','仅借用前缀集合的归属，不改变原始排列。')
bridge=r'''
namespace Boundary {
int ranks[2][N],cnt;
void store(const Route& t) {copy(t.pos,t.pos+n+1,ranks[cnt++]);}
// 前缀是向下闭集。用另一个拓扑序的两个截面，把当前解稳定分到三段。
// 段内沿用当前次序，只跨段改变先后。只在窗口、预算和依赖完整复核后安装。
bool advance(double end) {
    Route z{},top{};
    double high=-1;
    for(int trial=0;trial<16;trial++){
        if(!(trial&3) && seconds()>=end)break;
        int *p=ranks[pick(cnt)];
        int a=1+pick(n-1),b=trial&1?n:1+pick(n-1);
        if(a>b)swap(a,b);
        int u=0,v=a,w=b;
        for(int i=1;i<=n;i++){
            int x=best.a[i];
            int j=p[x]<=a?++u:p[x]<=b?++v:++w;
            z.a[j]=x;
        }
        int cuts=0;
        for(int i=0;i<=n;i++)cuts+=best.a[best.pos[z.a[i]]+1]!=z.a[i+1];
        if(cuts<4)continue;
        z.count();
        if(z.c>B || z.value()<=high || !legal(z))continue;
        high=z.value();top=z;
    }
    if(high<0)return false;
    cur=top;keep(cur);
    return true;
}
}
'''
def sub(old,new):
    global s
    assert s.count(old)==1,old
    s=s.replace(old,new)
sub('void solve(double end) {',bridge+'\nvoid solve(double end) {')
sub('int run() {',prefix+'\nint run() {')
go='if(record>=0 && seconds()+.03<end) solve(end);'
sub(go,'Prefix::run(end);\n            '+go)
sub('if(family && burst && (probe || pick(10)<(family==2?7:3))) {','''bool guided=Boundary::cnt && burst && epoch%4==1 && Boundary::advance(end);
        if(!guided && family && burst && (probe || pick(10)<(family==2?7:3))) {''')
sub('if(bond && z<32 && nd) {','''if(guided && z<40 && nd) h=cur.pos[changed[pick(nd)]];
            if(bond && z<32 && nd) {''')
def save(name,raw):
    src=re.sub(r'^(?:    )+',lambda x:'\t'*(len(x[0])//4),raw,flags=re.M)
    f=out/(name+'.cpp')
    f.write_text(src,encoding='utf8',newline='\n')
    print(name,len(src.encode()),sha(f))
    assert len(src.encode())<=65535
save('Boundary',s)
# The workload control pays donor generation and projection, restores the root and runs ordinary repair.
save('Blind',s.replace('cur=top;keep(cur);','volatile int charge=top.g; (void)charge;'))
