"""Second stage: price each initial bid by its two endpoint transports and live DAG."""
from make import *
from log import branch

def priced(t):
    t=clear(t)
    t=patch(t,'    int nlook=18;','    int nlook=marketMode>=20?32:18;')
    t=patch(t,'        key-=.0024f*shift;',r'''        if(marketMode<10) key-=.0024f*shift;
        else {
            // The two thinnest possible third cuts each relocate exactly
            // one of the endpoints, to the other one's old slot.
            int h=rev?q:pivot,i=rev?pivot:q;
            int p=a[h],w=a[i+1];
            ll d=sumLen[i]-sumLen[h],e=sumPrice[i]-sumPrice[h];
            double du=unitCost*(d*price[p]-e*len[p]);
            double dv=unitCost*(len[w]*e-price[w]*d);
            // d,e include p and/or w depending on direction; self determinant vanishes.
            if(h<i){
                if(!h||hi[p]<i)du+=.8;
                else for(int v:succ[p])if(pos[v]<=i){du+=.8;break;}
                if(i>=n||lo[w]>h+1)dv+=.8;
                else for(int v:pred[w])if(pos[v]>h){dv+=.8;break;}
            } else {
                if(i+1==h)continue;
                if(lo[p]>i+1)du+=.8;
                else for(int v:pred[p])if(pos[v]>i){du+=.8;break;}
                if(hi[w]<h)dv+=.8;
                else for(int v:succ[w])if(pos[v]<=h){dv+=.8;break;}
            }
            key-=.0011f*shift+.40f*float(clamp(min(du,dv),-.7,1.8));
        }''')
    t=patch(t,'        if(!width&&marketMode&&reachPorts){','        if(!width&&marketMode%10&&reachPorts){')
    return t

if __name__=='__main__':
    dev('procure',priced(code()))
    branch('procure','procure','01',1.04,[0,3,10,13,23,24],cases[:2],rounds=3)
