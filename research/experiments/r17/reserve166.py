"""Fuse the Q3 budget counterfactual with C04 while preserving its chosen neighborhood and history."""
from prepare import r,source,sha
x=source(166)
assert sha(x)=='67f00e6d6ee6199d9f356ae515461aa705847235c31e833a6dd7fc773341514d'
s=x.read_text(encoding='utf8')
assert s.count('if(close>answer.key) {')==2 and s.count('s.enumerate();')==2
s=s.replace('unsigned mask;','unsigned mask;\n\tbool feasibleOnly=false;',1)
s=s.replace('if(close>answer.key) {','if(close>answer.key && (!feasibleOnly || t.c+m.charge(t)<=B)) {')
s=s.replace('s.enumerate();','explore();')
i=s.index('if(hot || !active)explore();')
s=s[:i]+"""// 同一节点内，超预算收束可能覆盖已能刷新纪录的合法动作。
        // 保留原胜者供搜索继续，按相同邻域和噪声再选一次合法收束。
        auto explore=[&]() {
            auto beginNoise=indexNoise;
            s.enumerate();
            if(answer.key<=target || cur.c>B || u.t.c+answer.m.charge(u.t)<=B)return;
            Arc walk=answer;
            auto endNoise=indexNoise;
            indexNoise=beginNoise;
            answer.key=target;
            Search retry{u.t,u,u.t.pos[u.root]};
            retry.feasibleOnly=true;
            retry.enumerate();
            if(answer.key>target) {
                Route alt=u.t;
                answer.m.play(alt);
                keep(alt);
            }
            // 有收束时后续不读取 u.next；两次枚举的胜者节点均为 active。
            answer=walk;
            indexNoise=endNoise;
        };
        """+s[i:]
assert 'feasibleOnly=false' in s[s.index('struct Search'):s.index('inline float old(')]
f=r/'main/Reserve166.cpp'
f.write_text(s,encoding='utf8',newline='\n')
print(sha(f),len(f.read_bytes()))
