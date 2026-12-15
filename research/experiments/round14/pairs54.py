"""Check the local swap filter and noise draw order of V54.3 on feasible permutations."""
from pathlib import Path
import subprocess
src = Path(__file__).resolve().parents[2]
p = src.parent/'build/cf2291/r14'
s = (src/'solvers'/'CF2291A-KDA-FlameChase-AstraA1-V54.3.cpp').read_text(encoding='utf8')
anchor='if(bits) pairCuts(i,bits,z,start);'
assert s.count(anchor)==1
s=s.replace('struct Search {','vector<pair<int,int>> got;\nstruct Search {')
s=s.replace(anchor,'''for(int r=0;r<6;r++) if(bits>>r&1){
    got.emplace_back(i*10+r, int(start+z.rank[r]*(1+hot))&65535);
}''')
s=s.replace('int main() {','int unusedMain() {')
s+=r'''
int main(){
    mt19937 rand0(786132);
    long long checks=0,valid=0;
    for(int z=0;z<350;z++){
        n=z%10==0?500:11+rand0()%85;
        pinned=z%4>0;
        memset(plan,0,sizeof plan);
        memset(early,0,sizeof early);
        memset(late,0,sizeof late);
        preparePairs();
        iota(cur.a+1,cur.a+n+1,1);
        shuffle(cur.a+1,cur.a+n+1,rand0);
        for(int j=1;j<=n;j++){
            int x=cur.a[j];
            L[x]=1+rand0()%j;H[x]=j+rand0()%(n+1-j);
            if(pinned && rand0()%4==0)L[x]=H[x]=j;
            if(z%7==0)L[x]=1,H[x]=n;
        }
        for(int h=0;h<=n;h++)for(active=0;active<=1;active++){
            hot=rand0()%2;
            indexNoise=65535-(rand0()%350);
            int start=indexNoise,range=pinned?13:14;
            vector<pair<int,int>> ref;
            for(int i=max(0,h-range);i<=min(n,h+range);i++){
                for(int len=1;len<=2+(pinned&&!active);len++) for(int r=0;r<2;r++){
                    int a=min(i,h)-r*len,b=max(i,h)-r*len;
                    if(a<0 || b+len>n || a+len>=b)continue;
                    ++checks;
                    bool ok=true;
                    for(int t=1;t<=len;t++){
                        int x=cur.a[a+t],y=cur.a[b+t];
                        ok&=L[x]<=b+t && H[x]>=b+t && L[y]<=a+t && H[y]>=a+t;
                    }
                    if(ok)ref.emplace_back(i*10+2*(len-1)+r,start&65535),++valid;
                    start+=1+hot;
                }
            }
            got.clear();
            Search search(cur,node[0],h);
            search.bridges();
            assert(indexNoise==(start&65535) && ref==got);
        }
    }
    cout<<checks<<" proposals, "<<valid<<" window passes, exact order and noise positions\n";
}'''
(p/'pairs54.cpp').write_text(s,encoding='utf8')
subprocess.run(['g++','-O2','-std=gnu++23',p/'pairs54.cpp','-o',p/'pairs54.exe'],check=True)
subprocess.run([p/'pairs54.exe'],check=True)
