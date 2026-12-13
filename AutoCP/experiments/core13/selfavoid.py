"""Forbid only revisits to the same complete path within a burst.
Intermediate states are exempt, including ones expanding to new closures."""
from pathprobe import prefix
from assemble import replace,raw
from disorder import make as driver
import sys

def change(s):
    s=replace(s,'struct Selector {',r'''
int env,age,tenure;
uint64_t arcKey[N][N],active,nowHash;
struct Seen{uint64_t value;int stamp;};
Seen seen[32768];
long long revisits,histories,tried,rounds,steps,got,wins,big;
void initKeys(){
    uint64_t x=122525037123258437ULL;
    for(int i=0;i<=n;++i)for(int j=0;j<=n;++j){
        x^=x<<7;x^=x>>9;arcKey[i][j]=x;
    }
    fill_n(seen,32768,Seen{});age=100000;
}
uint64_t fingerprint(){
    uint64_t z=0;
    for(int i=0;i<=n;++i)z^=arcKey[cur.a[i]][cur.a[i+1]];
    return z;
}
uint64_t flip(int p,int q,int r){
    auto &a=cur.a;
    int x=a[p],y=a[q],z=a[r],i=a[p+1],j=a[q+1],k=a[r+1];
    return arcKey[x][j]^arcKey[x][i]^arcKey[y][k]^arcKey[y][j]^arcKey[z][i]^arcKey[z][k];
}
bool fresh(int p,int q,int r){
    if(!tenure)return true;
    ++tried;
    uint64_t x=active^flip(p,q,r);
    auto &a=seen[x&32767];
    if(a.value!=x||age-a.stamp>abs(tenure))return true;
    ++revisits;
    return tenure<0;
}
struct Selector {''')
    s=replace(s,'        if(gain>close.rank)close={gain,p,q,r,0};','        if(gain>close.rank&&fresh(p,q,r))close={gain,p,q,r,0};')
    s=replace(s,'    Pending live[4*maxNodes];','''    uint64_t lineage[maxNodes];lineage[0]=nowHash;
    ++steps;
    Pending live[4*maxNodes];''')
    s=replace(s,'        const Node &node=tree[at];','''        const Node &node=tree[at];
        active=lineage[at];''')
    s=replace(s,'        if(!m.apply()) break;','''        lineage[at+1]=lineage[from]^flip(m.p,m.q,m.r);
        if(!m.apply()) break;''')
    s=replace(s,'        if(finish.apply()) {','''        auto newHash=lineage[tail]^flip(finish.p,finish.q,finish.r);
        if(finish.apply()) {
            ++got;
            if(!width){
                auto &a=seen[newHash&32767];
                histories+=a.value==newHash&&age-a.stamp<=64;
                a={newHash,++age};nowHash=newHash;
#ifdef CHECK_HASH
                if(fingerprint()!=nowHash)abort();
#endif
            }''')
    s=replace(s,'        Route anchor=cur;\n        int target=36;',r'''        Route anchor=cur;
        ++rounds;
        double entry=bestValue;
        age+=1024;
        nowHash=fingerprint();
        seen[nowHash&32767]={nowHash,age};
        int target=36;''')
    s=replace(s,'            double zone=0.59;',r'''            double zone=0.59;
            tenure=env==1?-1023:env==2?1:env==3?4:env==4?16:env==5?1023:env==6||env==7?64:env==8?12:env==9?1023:env==10?64:env==11?3:0;
            if((env==6&&t<zone)||((env==7||env==8)&&t>zone)||width)tenure=0;''')
    s=replace(s,'            for(int j=0;j<6;++j){\n                int h=findRoot(t);',r'''            if(env==9)temp*=.78;
            if(env==10)temp*=.56;
            if(env==11)temp*=.8;
            for(int j=0;j<6;++j){
                int h=findRoot(t);''')
    s=replace(s,'        slice::join(anchor,cur);',r'''        slice::join(anchor,cur);
        if(bestValue>entry+1.e-11){
            ++wins;
            int delta=0;
            for(int i=0;i<=n;++i)delta+=old[best.a[i]]!=best.a[i+1];
            big+=delta>=10;
        }''')
    return s

def make():
    s=change(prefix('v16'))
    d=driver()
    extra=d[d.index('int main(int,char**argv)'):]
    extra=replace(extra,'loopsF=acquired=recordF=farF=treesF=changedField=0;spentF=0.;',
                  'initKeys();revisits=histories=tried=rounds=steps=got=wins=big=0;')
    extra=replace(extra,'loopsF<<" "<<treesF<<" "<<acquired<<" "<<recordF<<" "<<farF<<" "<<changedField<<" "<<spentF',
                  'rounds<<" "<<steps<<" "<<got<<" "<<histories<<" "<<tried<<" "<<revisits<<" "<<wins<<" "<<big')
    return s+'\n'+extra

if __name__=='__main__':
    with (raw/(sys.argv[1]+'.cpp')).open('x',encoding='utf8')as f:f.write(make())
