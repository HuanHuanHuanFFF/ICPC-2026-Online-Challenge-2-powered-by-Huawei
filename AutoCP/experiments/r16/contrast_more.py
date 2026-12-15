from prepare import a,d
import sys,json,hashlib
p=d/'R16Ref2'
if len(list(p.glob('chains*.json')))!=154:raise RuntimeError('reference runs incomplete')
code=(a/'audit_reference.py').read_text(encoding='utf8')
code=code.replace("d/'R16Ref1'","d/'R16Ref2'").replace("a/'ref'","a/'ref2'").replace("('chains','wide','tight')","('chains1','chains143')")
exec(compile(code,'audit_reference.py','exec'),{})
code=(a/'contrasts.py').read_text(encoding='utf8')
code=code.replace("d/'R16Ref1/","d/'R16Ref2/").replace("a/'ref/","a/'ref2/").replace("['chains','wide','tight']","['chains1','chains143']")
exec(compile(code,'contrasts.py','exec'),{})

