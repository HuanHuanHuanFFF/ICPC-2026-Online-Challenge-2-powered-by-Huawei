"""V214. Unconditional old-result fallback. No time changes to the parent search."""
from lab import *
from qview import parent
TAIL=r'''
void finish(){
    if(!feasible||best.g<=0||n<2)return;
    Plan p;
    for(int i=1;i<=n&&cpu()<LIMIT+.105;i++)for(int k=0;k<2;k++){
        bitset<N> t;
        if(!k){
            t.set(i);
            for(int x:V[i].pre)t.set(x);
            for(int x:V[i].suc)t.set(x);
        }else{
            t.set(best.a[i]);t.set(best.a[i%n+1]);
        }
        if(join(best,t,p)>.0001&&p.c<=B&&p.value()>bestVal+1.e-14)best=p,bestVal=p.value();
    }
}
'''
def full():
    h=(HERE/'absorb.hpp').read_text().split('\n',1)[1]
    h=h[:h.rindex('}')]+'\n'+TAIL+'\n}\n'
    s=one(parent(),'int main(){',h+'int main(){')
    return one(s,'Stitch::finish();auto& res','Stitch::finish();Absorb::finish();auto& res').encode()
if __name__=='__main__':
    from atlas import atlas
    from publish import size
    s=full();data=atlas(s,verbose=True,target=61000)
    print('V214',len(s),len(data),size(data),build.sha(data))
