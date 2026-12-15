"""V125 score mechanism with post-failure-only V44.3 budget repair. Keep locked before holdout."""
from prepare import r,source
s=source(125).read_text(encoding='utf8')
# Remove optional disabled experiment; do not alter the compiled objective.
assert '#define EXACT_CUTS 0' in s
start=s.index('#ifndef EXACT_CUTS')
end=s.index('inline void updatePrice()',start)
assert s[start:end].count('namespace ExactCuts')>=1
s=s[:start]+s[end:]
s=s.replace('            if(record<0)ExactCuts::improve(min(end,seconds()+.10));\n','')
ref=source(122).read_text(encoding='utf8')
generals=ref[ref.index('// 已有合法解不调用这一支。'):ref.index('/** 先确保费用可行')]
assert 'void cheapSearch' in generals
s=s.replace('/** 先确保费用可行',generals+'/** 先确保费用可行')
s=s.replace('            if(record<0 && seconds()<end)solve(end,true);','''            if(record<0 && seconds()<end)cheapSearch(end);
            if(record<0 && seconds()<end)solve(end,true);''')
s=s.replace('// R16-Q5: locally audited experimental candidate. See README for evidence.', '// CF2291A · 五弧同树搜索。未找到预算内首解时额外尝试依赖闭包降费。')
assert 'cheapSearch(end);' in s
file=r/'main/FiveSafe.cpp'
file.write_text(s,encoding='utf8',newline='\n')
print(file,len(file.read_bytes()))
assert len(file.read_bytes())<60000
