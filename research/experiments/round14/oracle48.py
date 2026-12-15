"""Force the large-poset fallback even on small cases, compare against exhaustive orders."""
from pathlib import Path
import subprocess

here = Path(__file__).resolve().parent
work = here.parents[2]/'build/cf2291/r14'
code = (here.parents[1]/'solvers'/'CF2291A-Direct-Order-Codex-V48.cpp').read_text(encoding='utf8')
assert code.count('sparse=false;')==1
(work/'force48.cpp').write_text(code.replace('sparse=false;', 'sparse=true;'),encoding='utf8')
test = (here/'oracle44.cpp').read_text(encoding='utf8')
test = test.replace('../../CF2291A-Fusion-KDA-Codex-V44.cpp','force48.cpp').replace('++leaves;', '''
                // 各个块边界的已用集可写成双前缀的并或交。独立构造所有并和交。
                for(int stop=1;stop<n;stop++) {
                    int last=r.a[stop];
                    if(last<n && right.pos[last+1]==right.pos[last]+1)continue;
                    int marked=0,ff=0;
                    for(int j=1;j<=stop;j++)marked|=1<<r.a[j];
                    bool ok=false;
                    for(int a=0;a<=n && !ok;a++){
                        if(a)ff|=1<<left.a[a];
                        if(a && a<n && right.pos[a+1]==right.pos[a]+1)continue;
                        int gg=0;
                        for(int b=0;b<=n;b++) {
                            if(b)gg|=1<<right.a[b];
                            if(b && b<n && right.a[b+1]==right.a[b]+1)continue;
                            if((ff|gg)==marked || (ff&gg)==marked){ok=true;break;}
                        }
                    }
                    if(!ok)return;
                }
                ++leaves;''')
(work/'audit48.cpp').write_text(test,encoding='utf8')
subprocess.run(['g++','-O2','-std=gnu++23',work/'audit48.cpp','-o',work/'audit48.exe'],check=True)
subprocess.run([work/'audit48.exe'],check=True)
