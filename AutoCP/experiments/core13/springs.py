"""Add temporary positional forces, priced by exact translation per block."""
from assemble import replace,raw
from pathprobe import test,prefix,add_meter
import sys

def inject(s):
    s=replace(s,'int pos[N];','''int pos[N];
double impulse[N],field[N],gainForce;''')
    s=replace(s,'        sumPrice[i] = sumPrice[i - 1] + price[x];',
        '''        sumPrice[i] = sumPrice[i - 1] + price[x];
        field[i]=field[i-1]+impulse[x];''')
    s=replace(s,'              + (left.value-tab[x][i].value)','''              + gainForce*((field[q]-field[p])*(r-q)-(field[r]-field[q])*(q-p))
              + (left.value-tab[x][i].value)''')
    s=replace(s,'        double gain=prefix-dc*unitCost+(b.value-tab[x][i].value)',
         '''        double gain=prefix-dc*unitCost+
            gainForce*((field[q]-field[p])-(field[s]-field[r]))*(r-p)+(b.value-tab[x][i].value)''')
    s=replace(s,'        int period=2*n;','''        int period=2*n;
        int nsprings=0;
        int source[N],target[N];
        double mag[N];
        double strengthF=profile==1?.012:profile==2?.026:profile==3?.05:
            profile==4?.03:profile==5?.015:profile==6?.028:profile==7?.060:
            profile==8?.025:profile==9?.08:.04;
        if(profile){
            int active=profile==8?n/2:profile==9?n/20:n/7;
            for(int e=0;e<active;++e){
                int u=choose(1,n),x=cur.a[u],v=-1;double z=-1.e20;
                if(profile==4)v=1+rnd(n);
                else if(profile==5||profile==6||profile==7){
                    for(int it=0;it<10;++it){
                        int j=clamp(u+rnd(65)-32,1,n);
                        int y=cur.a[j];
                        double d=len[x]*price[y]-price[x]*len[y];
                        double f=u<j?d:-d;
                        if(f>0&&f>z)z=f,v=j;
                    }
                }else{
                    int count=0;
                    for(int y:goodNext[x]){
                        if(++count>30)break;
                        int p=pos[y];
                        if(p==u+1)continue;
                        double f=tab[cur.a[p-1]][y].credit-tab[x][y].credit
                            -.005*abs(p-u)+.12*globalSearch::gumbel[rnd(16384)];
                        if(f>z)z=f,v=p;
                    }
                }
                if(v<=0||v==u)continue;
                int y=cur.a[v];
                source[nsprings]=x;target[nsprings]=y;
                mag[nsprings++]=(profile>=5&&profile<=7&&u>v)?-strengthF:strengthF;
            }
        }''')
    s=replace(s,'            for(int j=0;j<=n;++j)old[j].set(strength);',
         '''            for(int j=0;j<=n;++j)old[j].set(strength);
            if(profile){
                fill_n(impulse,n+1,0.);
                for(int j=0;j<nsprings;++j){
                    int x=source[j],y=target[j];
                    int gap=pos[y]-pos[x]-1;
                    double q=mag[j];
                    if(profile<5||profile>7){
                        if(!gap)continue;
                        q=gap<0?-q:q;
                        q*=min(1.,22./abs(gap));
                    }
                    impulse[x]+=q;impulse[y]-=q;
                }
                gainForce=strength;
                refresh(1,n);
            }''')
    return s

if __name__=='__main__':
    s=test(inject(add_meter(prefix())))
    s=replace(s,'        if(w||broad)campaign(end,w);\n        else tide(end,w);','        tide(end,w);')
    with (raw/(sys.argv[1]+'.cpp')).open('x',encoding='utf8')as f:f.write(s)
