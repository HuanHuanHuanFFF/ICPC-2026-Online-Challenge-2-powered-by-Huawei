namespace Gate2{
PairFees::Table table;
struct Bid{int x,y,v;double key;};
int mode,active,count,good,usable,clips,done;
double spent,mean;
vector<Bid> chosen;
void tick(double g){
    if(!mode||g<.24)return;
    int sign=0;
    if(!done){
        done=1;
        double start=cpu(),h=mode==2?0:mode==3?.09:mode==4?.55:.23;
        table.prepare(cur.a,h?price*invB/(edgeScale*h):0.);
        clips=table.clipped;
        for(int x=1;x<=n;x++){
            int end=min(mode==13?20:10,topK[x]);
            for(int t=0;t<end;t++){
                int y=nbr[x][t];bool same=ix[y]==ix[x]+1;
                if(same&&mode!=10&&mode!=15)continue;
                ++count;
                double s=Learn::prior[x][y]/edgeScale;
                double prob=1./n;
                if(mode!=7){
                    auto r=table.query(x,y,mode==5?1:mode==6?2:0);
                    good+=r.ways!=0;usable+=r.joined!=0;
                    if(r.all<=0.)continue;
                    prob=r.xy/r.all;
                }
                mean+=prob;
                double a=clamp(log(max(1.e-6,n*prob)),-3.,3.);
                double key=mode==8?a+.01*s:s+(mode==12?.22:.11)*a;
                if(mode==9||mode==10||mode==15){
                    double v=clamp(.086*a,-.18,.18);
                    chosen.push_back({x,y,int(lround(edgeScale*v)),key});
                }else chosen.push_back({x,y,int(lround((mode==11?-.23:.23)*edgeScale)),key});
            }
        }
        if(mode!=9&&mode!=10&&mode!=15&&chosen.size()>64){
            nth_element(chosen.begin(),chosen.begin()+64,chosen.end(),[](auto a,auto b){return a.key>b.key;});
            chosen.resize(64);
        }
        active=1;sign=1;spent=cpu()-start;
    }else if(active&&g>=(mode==15?.82:.52)){active=0;sign=-1;}
    if(sign&&mode!=14){
        for(auto a:chosen){
            W[a.x][a.y]+=a.v*sign;Learn::prior[a.x][a.y]+=a.v*sign;
        }
        for(int i=0;i<=n;i++)oldW[cur.a[i]]=W[cur.a[i]][cur.a[i+1]];
    }
}
}
