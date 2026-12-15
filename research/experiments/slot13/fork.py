"""Same-state timed fork. Every arm gets the last MS of V5's time budget."""
from trial import HERE, OUT, sources, compile_cpp, sp, writer, sys
from measure import Instance
import random

BODY = """
    constexpr double ms=45.;
    relink::search(timeLimit-ms*.001);
    Route mid=best, cheap0=cheapest, current=cur;
    double baseV=bestValue;
    auto seed0=seed;
    auto dump=[] (string tag, const Route &r) {
        ofstream f(prefix+"."+tag+".out");
        for(int i=1;i<=n;++i) f<<r.a[i]<<' ';
    };
    dump("mid",mid);
    const char *arms[]={"v5","blind","structure","unit","live","full"};
    for(int r=0;r<6;++r) {
        best=mid; cheapest=cheap0; cur=current; bestValue=baseV; seed=seed0;
        string name=arms[(r+offset0)%6];
        slot13::Options opt;
        if(name=="blind") opt.pick=slot13::Blind;
        if(name=="live") opt.pick=slot13::Live;
        if(name=="unit") opt.blocks=false;
        if(name=="full") opt.subsets=false;
        double t=elapsed(), stop=t+ms*.001;
        slot13::Stats h;
        if(name=="v5") relink::search(stop);
        else h=slot13::run(stop,opt);
        double used=elapsed()-t;
        cerr<<name<<" t="<<round(used*1e6)/1000<<" wins="<<h.wins<<" live="<<h.live
            <<" active="<<h.active<<" moves="<<h.moves<<" far="<<h.far
            <<" over="<<h.wholeOver<<" subset="<<h.subset<<" err2="<<h.maxError2
            <<" maxCross="<<h.maxCross<<" arcs="<<h.arcs<<'\\n';
        dump(name,best);
    }
"""


def make():
    cpp = (HERE.parent.parent / 'solvers'/"CF2291A-Legacy-Start-Unknown-V5.cpp").read_text(encoding="utf8")
    header=(HERE / "slot13.hpp").read_text(encoding="utf8").replace("#pragma once","")
    cpp=cpp.replace("void optimizeRoute() {",header+"\nstring prefix; int offset0;\nvoid optimizeRoute() {")
    cpp=cpp.replace("    relink::search(timeLimit);",BODY)
    cpp=cpp.replace("int main() {","int main(int argc, char** argv) {\n    prefix=argv[1]; offset0=atoi(argv[2]);")
    src=OUT / "fork.cpp"
    src.write_text(cpp,encoding="utf8")
    compile_cpp(src,"fork")


if __name__=="__main__":
    make()
    label=sys.argv[1] if len(sys.argv)>1 else "fork"
    w=writer(label)
    inputs=list(sources())
    random.Random(1313).shuffle(inputs)
    for i,src in enumerate(inputs):
        pref=OUT / (src.stem+"."+label)
        with src.open("rb") as f:
            p=sp.run([OUT / "fork.exe", pref, str(i%6)], stdin=f, stdout=sp.DEVNULL,
                     stderr=sp.PIPE, text=True, check=True, timeout=10)
        diag=dict(row.split(" ",1) for row in p.stderr.strip().splitlines())
        inp=Instance(src)
        for arm in ("v5","mid","blind","structure","unit","live","full"):
            a=inp.score(OUT / (pref.name+"."+arm+".out"))
            assert a["valid"]=="yes", (src,arm,a)
            w.writerow([src.stem,arm,0,a["valid"],a["points"],a["cost"],a["gain"],a["risk"],
                        diag.get(arm,"")])
            print(src.stem,arm,a["points"],diag.get(arm,""),flush=True)
