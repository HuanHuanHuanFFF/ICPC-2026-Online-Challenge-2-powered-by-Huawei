"""Build the V9 source with the candidate, and an otherwise identical prefix-only control."""
from pathlib import Path
from subprocess import run
import os
b=Path("build/cf2291/infeas13")
d=Path("research/experiments/infeas13")
base=Path("research/solvers/CF2291A-Relay-Search-Astra-V9.cpp").read_text(encoding="utf8")
kernel=(d/"infeas13.hpp").read_text(encoding="utf8")
assert base.count("    slot13::tail(timeLimit);")==1
assert base.count("void optimizeRoute() {")==1
def build(name,source):
    path=b/(name+".cpp")
    path.write_text(source,encoding="utf8")
    env={**os.environ,"TEMP":str(b.resolve()),"TMP":str(b.resolve())}
    run(["g++","-std=c++23","-O3","-DNDEBUG",str(path),"-o",str(b/(name+".exe"))],check=True,env=env)
build("integrated",base.replace("void optimizeRoute() {",kernel+"\nvoid optimizeRoute() {")
    .replace("    slot13::tail(timeLimit);","    infeas13::run(min(timeLimit,elapsed()+.075));\n    slot13::tail(timeLimit);"))
build("prefix",base.replace("    slot13::tail(timeLimit);","    // prefix-only checkpoint"))
