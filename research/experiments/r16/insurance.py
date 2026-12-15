"""Keep V114 when an initial legal schedule exists. Otherwise recover partial improvements and switch state space."""
from prepare import r,source
s=source(114).read_text(encoding='utf8')
ref=source('44.3').read_text(encoding='utf8')
fee=ref[ref.index('namespace Fee {'):ref.index('// 两个亲本共同的有向段')]
fee=fee.replace('namespace Fee','namespace Rescue').replace('rescueSlots(end);','Fee::slots(end);')
s=s.replace('#include <cstdio>', '#include <cstdio>\n#include <cstring>\n#include <cstdlib>')
x='if(!(j&7) && seconds()>=end)return;'
assert s.count(x)==1
s=s.replace(x,'if(!(j&7) && seconds()>=end)break; // 中断也要复算并保存当前最低费用。')
s=s.replace('/** 先确保费用可行',"""// 已有合法解不调用这一支。若槽位路径仍不足，转入允许整体携带后继的降费搜索。
"""+fee+'/** 先确保费用可行')
s=s.replace('if(record<0 && seconds()<end)solve(end,true);','''if(record<0 && seconds()<end)cheapSearch(end);
            if(record<0 && seconds()<end)solve(end,true);''')
file=r/'main/Insurance.cpp'
file.write_text(s,encoding='utf8',newline='\n')
assert len(file.read_bytes())<=60000
print(len(file.read_bytes()))

