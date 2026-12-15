"""Build a separate offline candidate from the audited V20.2 source (V20.3 logic)."""
from pathlib import Path
import sys
HERE=Path(__file__).resolve().parent
AUTO=HERE.parents[1]
BUILD=HERE.parents[2]/'build/cf2291/pro13apply'
def read(path):
    return path.read_text(encoding='utf-8')

def with_hall(src):
    point='inline void tail(double until) {'
    gate='    if(pins){\n        pinDP::retry(end);'
    assert src.count(point)==1 and src.count(gate)==1
    return src.replace(point,read(HERE/'hall.hpp')+'\n'+point).replace(gate,
        '    if(pins||internalHall()){\n        pinDP::retry(end);')

def make(restart=False):
    src=read(AUTO/'solvers'/'CF2291A-Fusion-Slots-Astra-V20.2.cpp')
    code=read(HERE/'front.hpp')
    dice=read(HERE/'dice.hpp').rstrip()+'\n'
    code+='\nnamespace front13 {\n'+dice+"""
void rescue(){
    static Dice generator;
    static int pass;
    double stop=min(timeLimit,elapsed()+0.085);
    while(best.cost>budget && elapsed()<stop){
        Route z=draw(cheapest,generator,++pass);
        if(z.cost<cheapest.cost)record(z);
    }
}
}
"""
    hook='        if (best.cost > budget) rescue13::run(run, timeLimit);'
    assert src.count(hook)==1 and src.count('void optimizeRoute() {')==1
    src=src.replace('void optimizeRoute() {',code+'\nvoid optimizeRoute() {')
    src=src.replace(hook,hook+'\n        if (best.cost > budget) front13::rescue();')
    if restart:
        loop="    for (int run = 0; best.cost > budget && elapsed() < timeLimit; ++run) {"
        assert src.count(loop)==1
        src=src.replace(loop, "    Route origin=cheapest;\n"+loop+"""
        Route saved=cheapest;
        if(run%3==2)cheapest=origin;""")
        src=src.replace("        if (best.cost > budget) front13::rescue();","""        if (best.cost > budget) front13::rescue();
        if(saved.cost<cheapest.cost)cheapest=saved;""")
    return src.replace('// CF2291A - V20_2 - sparse buffer across fixed positions','// CF2291A - offline: V20.2 plus sparse free-slot cost rescue')

if __name__=='__main__':
    BUILD.mkdir(parents=True,exist_ok=True)
    src=read(AUTO/'solvers'/'CF2291A-Fusion-Slots-Astra-V20.2.cpp') if '--hall-only' in sys.argv else make('--restart' in sys.argv)
    if '--hall-only' in sys.argv or '--hall' in sys.argv:src=with_hall(src)
    with (BUILD/sys.argv[1]).open('xb') as out:out.write(src.encode('utf-8'))
