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
