from latch import *
def check():
    src=(here/'checkopen.cpp').read_text()
    src=first(src,'#include "floating.hpp"',constrained().replace('namespace Tide{','namespace Lock{'))
    src=first(src,'FloatPath::Engine choice;','Lock::Engine choice;')
    src=first(src,'Plan w;double best=-1.e80;bool restricted=r%2;','Plan w;double best=-1.e80;int h=gen()%(n+1);int left=p.a[h],right=p.a[h+1];')
    start=src.index('                for(int j=1;j<n;j++){')
    stop=src.index('                return;',start)
    src=src[:start]+'''                for(int i=0;i<=n;i++)if(w.a[i]==left&&w.a[i+1]==right){
                    ++options;best=max(best,tval(w,p.g));
                }
'''+src[stop:]
    start=src.index('        auto root=choice.solve')
    stop=src.index('        ++wins;',start)
    src=src[:start]+'''        choice.solve(p,q,z,left,right);
        int j=0;while(j<=n&&z.a[j]!=left)++j;
        assert(j<=n&&z.a[j+1]==right&&structok(z));
        assert(abs(tval(z,p.g)-best)<1.e-5&&abs(choice.optimum-best)<1.e-5);
'''+src[stop:]
    target=out/'checklatch.cpp';target.write_text(src)
    assert not run(['g++','-std=gnu++23','-O3','-I.',str(target),'-o',str(out/'checklatch.exe')],50)
    assert not run([str(out/'checklatch.exe')],40)
if __name__=='__main__':check()
