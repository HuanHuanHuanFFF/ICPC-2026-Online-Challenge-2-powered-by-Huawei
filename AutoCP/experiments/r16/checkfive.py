from prepare import a,r,d
import ctypes,csv,sys,subprocess as sp
p=r/'main'
assert ctypes.windll.kernel32.SetProcessAffinityMask(ctypes.c_void_p(-1),12)
s=(p/'Five.cpp').read_text(encoding='utf8')
k=s.index('/** 先确保费用可行')
s='#include <cassert>\n'+s[:k]+r'''
void test(){
    input();
    Route t{};
    for(int i=1;i<=n;++i)assert(scanf("%d",&t.a[i])==1);
}
void verify(const char* file){
    input();
    Route t{};
    FILE* f=fopen(file,"r");
    assert(f);
    for(int i=1;i<=n;++i)assert(fscanf(f,"%d",&t.a[i])==1);
    t.count();
    assert(legal(t));
    int legalCount=0,wins=0;
    for(int iter=0;iter<18000;iter++){
        int i=1+pick(n),j=1+pick(n),k=pick(n+1);
        if(abs(i-j)<2||k==i||k==j||k+1==i||k+1==j)continue;
        Move m{-i,j,k,0};
        Route b{};
        int len=0;
        for(int l=0;l<=n;l++){
            if(l!=i&&l!=j&&l)b.a[++len]=t.a[l];
            if(k==l)b.a[++len]=t.a[i],b.a[++len]=t.a[j];
        }
        assert(len==n);
        b.count();
        assert(b.c==t.c+m.charge(t));
        bool ok=legal(b);
        assert(ok==m.ok(t));
        if(!ok)continue;
        Route q=t;m.play(q);
        assert(q.c==b.c&&q.g==b.g&&q.e==b.e&&legal(q));
        ++legalCount;
        wins+=b.c<=B&&b.value()>t.value();
    }
    printf("%d,%d\n",legalCount,wins);
}
}
int main(int argc,char**argv){routing::verify(argv[1]);}
'''
test=p/'fivecheck.cpp'
test.write_text(s,encoding='utf8',newline='\n')
exe=p/'fivecheck.exe'
sp.run(['g++','-O2','-std=gnu++23','-DCHECK',test,'-o',exe],check=True,timeout=95)
root=d/'R16DuelPassage'
with (a/'five-check.csv').open('w',newline='') as out:
    print('case,draws,eligible,positive',file=out)
    for path in sorted((root/'inputs').glob('*.in')):
        ref=root/('CF2291A-EvoX-Relay55-Astra-V44.3-clock-'+path.stem+'.out')
        y=sp.run([exe,ref],input=path.read_bytes(),capture_output=True,timeout=15)
        assert not y.returncode,(path,y.stderr[:230])
        print(path.name,18000,y.stdout.decode().strip(),file=out,sep=',')
print('OK')

