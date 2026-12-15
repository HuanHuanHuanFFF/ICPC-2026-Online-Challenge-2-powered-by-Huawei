"""Build a paste-equivalent single-file V5; only write into build/cf2291/slot13."""
from trial import HERE, OUT, compile_cpp, run, writer, sys

src=(HERE.parent.parent / 'solvers'/"CF2291A-Legacy-Start-Unknown-V5.cpp").read_text(encoding="utf8")
module="\n".join((HERE/f).read_text(encoding="utf8").replace("#pragma once","")
                 for f in ("slot13.hpp","tail.hpp"))
hook="    relink::search(timeLimit);"
assert src.count(hook)==1 and src.count("void optimizeRoute() {")==1
src=src.replace(hook,"    slot13::tail(timeLimit);")
src=src.replace("void optimizeRoute() {",module+"\nvoid optimizeRoute() {")
dest=OUT/"CF2291A_v5_slot13.cpp"
dest.write_text(src,encoding="utf8")
compile_cpp(dest,"gated")
if "smoke" in sys.argv:
    w=writer("smoke")
    for f in [OUT/"trap.in",OUT.parent/"bench0-fixed.in"]:
        w.writerow(run("gated",f))
