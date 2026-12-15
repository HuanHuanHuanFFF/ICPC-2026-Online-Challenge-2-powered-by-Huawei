"""Use a temporary forced adjacency as a perturbation leading to a new basin. Diagnostic build tracks records."""
from prepare import r
from discord import build
def make():
    build()
    s=(r/'main/Discord.cpp').read_text(encoding='utf8')
    def replace(a,b):
        nonlocal s
        assert s.count(a)==1,a
        s=s.replace(a,b)
    replace('bool expired;',"""bool expired;
int must,nextTo;
bool accepted;""")
    replace('if(count+1==m) {','if(count+1==m) {\n            if(must && v.y==must) continue;')
    replace('int x=b[c.item].x;', """int x=b[c.item].x;
            // 只在这一趟要求新接缝出现。到达 x 后只允许接 y，且 x 不能收尾。
            if(must && v.y==must && x!=nextTo)continue;""")
    replace('if(!x)return false;\n    int l=min(best.pos','if(!x)return false;\n    must=x;nextTo=y;\n    int l=min(best.pos')
    replace('    Route other;','    must=0;accepted=false;\n    Route other;')
    replace('if(p==n && r.c<=B && r.value()>record && legal(r)) keep(r);',"""if(p==n && r.c<=B && legal(r)){
        if(synthetic && r.a[r.pos[must]+1]!=nextTo)return;
        if(synthetic && r.value()>=record*exp(-2.9/n)){
            cur=r;
            accepted=true;
        }
        if(r.value()>record)keep(r);
    }""")
    replace('        if((epoch&1) && f>.095 && record>0 && seconds()<end) Ideal::blend(end,true);','''#ifdef TRACE_PORTAL
        if(trial && Ideal::accepted)
            fprintf(stderr,"walk %.8f\\n",record-beforeWalk);
#endif''')
    replace('        if(seconds()-update>.16 && end-seconds()>.05) {',"""        // 直接合并时几乎只会选回原序。改作独立扰动入口，允许后续一轮自我修复。
        bool trial=burst && epoch%3==1;
        double beforeWalk=record;
        if(trial)Ideal::blend(end,true);
        if(seconds()-update>.16 && end-seconds()>.05) {""")
    replace('int root=pick(n+1),changed[N],nd=0;',"""int root=pick(n+1),changed[N],nd=0;
        if(trial && Ideal::accepted)root=cur.pos[Ideal::must];""")
    # Original blend may reset 'accepted' after the walk; capture its state before that point.
    replace('        if(!hot && f>.39 && cur.c<=B && legal(best) && legal(cur)) Ideal::blend(end);\n','')
    replace('record-beforeWalk);\n#endif','record-beforeWalk);\n#endif\n        if(!hot && f>.39 && cur.c<=B && legal(best) && legal(cur)) Ideal::blend(end);')
    (r/'main/Passage.cpp').write_text(s,encoding='utf8',newline='\n')
if __name__=='__main__':make()
