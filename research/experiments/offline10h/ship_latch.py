"""T95 size-only probe until T92 comparisons pass. No remote actions."""
from lab import *
import publish
PRIOR={'V213':'951fc1aea9ad4b0d2e36b42437fbd3684032459875f4d32faa5b15d9aac0d548',
       'V214':'79d9df1d43d0cb912e9098516ff6eb5e653f45b4e20e3dea1a8caf15bd0e689b'}
def candidate(v):
    assert sha(publish.file(v))==PRIOR[v]
    h=(HERE/'cross_lock.hpp').read_text()
    s=one(publish.full(v).decode(),'int main(){',h+'\nint main(){')
    return one(s,'auto& res=feasible?best:cheap;','LockPair::finish();auto& res=feasible?best:cheap;').encode()
if __name__=='__main__':
    from atlas import atlas
    for v in ['V214','V213']:
        data=candidate(v);z=atlas(data,verbose=True,target=61000)
        print(v,len(data),len(z),publish.size(z),build.sha(z),flush=True)
        if publish.size(z)<=65535:break
