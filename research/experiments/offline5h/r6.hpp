namespace Option {
int mode;
long long cnt,flipped;
inline void revise(Repair& r,double pct,int k,int remain){
    if(!mode||r.second< -1.e10||remain<4||(k>2&&mode!=2&&mode!=6))return;
    double w=0;
    if(mode==6)w=.5;
    else if(pct<.65&&mode!=5)w=mode==3?.15:.5;
    else if(pct>=.65&&(mode==4||mode==5))w=-.20;
    if(w==0)return;
    ++cnt;
    r.move.eval();r.backup.eval();
    double diff=r.backup.dx.g-r.move.dx.g-cur.g*(.000002*(r.backup.dx.e-r.move.dx.e)
                +invB*(r.backup.dc-r.move.dc));
    if(diff*w>r.highest-r.second){
        ++flipped;swap(r.highest,r.second);swap(r.move,r.backup);swap(r.next,r.alternate);
    }
}
}
