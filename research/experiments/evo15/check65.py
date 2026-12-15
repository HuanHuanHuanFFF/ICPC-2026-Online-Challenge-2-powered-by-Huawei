"""Check the re-insertion DP with exhaustive small linearized objectives and legal routes."""
from pathlib import Path
import sys
from subprocess import run
source=Path(__file__).resolve().parents[2]/'solvers'/'CF2291A-Fusion-EvoX-Codex-V65.cpp'
out=Path(sys.argv[1])
out.mkdir()
s=source.read_text(encoding='utf8')
assert s.count('    trial.count();')==1
s=s.replace('namespace Reinsert {','namespace Reinsert {\nRoute witness;')
s=s.replace('    trial.count();','    trial.count(); witness=trial;')
s=s[:s.index('int main() {')]+r'''
int main() {
    mt19937 rng(413601);
    int valid=0, improved=0;
    for(n=2;n<=6;n++)for(int it=0;it<300;it++){
        c0=0;B=2000000; Q=30000*n;
        best={};
        for(int i=1;i<=n;i++){
            best.a[i]=i;
            L[i]=1+rng()%i;H[i]=i+rng()%(n+1-i);
            if(L[i]==H[i])L[i]=1,H[i]=n;
            O[i]=rng()%500;P[i]=1+rng()%200;
            in[i].clear();out[i].clear();
            for(int j=1;j<=n;j++)S[i][j]=rng()%100001,R[i][j]=rng()%1001;
        }
        for(int i=1;i<=n;i++)for(int j=i+1;j<=n;j++)if(rng()%6==0)
            out[i].push_back(j),in[j].push_back(i);
        for(int i=1;i<=n;i++)S[i][0]=R[i][0]=S[0][i]=R[0][i]=0;
        best.count();record=best.value();
        Route original=best,t=best;
        auto linear=[&](const Route &r){return r.g-original.g*(.000002*r.e+double(r.c)/B);};
        double maximum=-1e100;
        do {
            t.count();
            if(legal(t))maximum=max(maximum,linear(t));
        }while(next_permutation(t.a+1,t.a+n+1));
        Reinsert::optimize(1e8);
        assert(legal(Reinsert::witness));
        assert(fabs(linear(Reinsert::witness)-maximum)<1e-6);
        assert(legal(best) && best.value()>=original.value());
        ++valid;
        improved+=best.value()>original.value();
    }
    cout<<valid<<" optima checked, "<<improved<<" strict improvements\n";
}
'''
(out/'oracle.cpp').write_text(s,encoding='utf8')
run(['g++','-std=gnu++23','-O2',out/'oracle.cpp','-o',out/'oracle.exe'],check=True)
run([out/'oracle.exe'],check=True,timeout=12)
