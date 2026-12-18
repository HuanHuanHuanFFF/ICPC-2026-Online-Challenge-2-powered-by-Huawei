        // T105: removing an alternative value is safe only when its entire
        // relaxed max bound is nonpositive or no cycle choice exists.
        bool changed=false;
        if(S0.nodes<12||(S0.nodes&31)==0){
            Domain tmp;
            for(int i=0;i<k;i++)if(q.r[i]>q.l[i]){
                if(q.x[i]>q.l[i]){
                    tmp=q;tmp.r[i]=q.x[i]-1;
                    if(!closed(tmp)||tmp.v<=0)q.l[i]=q.x[i],changed=true;
                }
                if(q.x[i]<q.r[i]){
                    tmp=q;tmp.l[i]=q.x[i]+1;
                    if(!closed(tmp)||tmp.v<=0)q.r[i]=q.x[i],changed=true;
                }
            }
        }
        if(changed){stack.push_back(q);continue;}
