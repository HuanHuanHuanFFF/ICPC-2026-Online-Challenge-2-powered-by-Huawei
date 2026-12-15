from run import *
def integrate(name,header='ribbon.hpp',replacement='ribbon13::run(until(0.79 - open * .075));',patch=None,flags=()):
    code=Path('research/solvers/CF2291A-Direct-Budget-Astra-V7.cpp').read_text(encoding='utf8')
    kernel=(src/header).read_text(encoding='utf8')
    code=code.replace('void optimizeRoute() {',kernel+'\nvoid optimizeRoute() {')
    original='twin::run(until(0.79 - open * .075));'
    assert code.count(original)==1
    code=code.replace(original,replacement)
    if patch:
        code=patch(code)
    path=out/(name+'.cpp')
    path.write_text(code,encoding='utf8')
    build(name,path,flags)
if __name__=='__main__':
    name=sys.argv[1]
    integrate(name)
    run(name,name)
