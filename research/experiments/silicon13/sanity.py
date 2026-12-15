"""Exercise the portable path forcibly, with delta and prefix verification on."""
from times import *
s=variant('perfcore')
s=s.replace('__builtin_cpu_supports("avx2")','false')
s=one(s,'        current=target;', '''        current=target;
        ll o=0,p=0;
        for(int i=1;i<=n;++i){
            int x=cur.a[i];o+=len[x];p+=price[x];
            if(pos[x]!=i||sumLen[i]!=o||sumPrice[i]!=p)abort();
        }''')
build(harness(s.replace('min(4.62, 1.80 + 0.038 * n)','min(4.20, 0.40 + 0.034 * n)')),'hportable','14',['-DTWIN_VERIFY','-DVERIFY_13','-D_GLIBCXX_ASSERTIONS','-fsanitize=undefined','-fsanitize-undefined-trap-on-error'])
timed('portable','screen',['portable'],0.65,[765433,12341],2)

