namespace Branch {
int mode;
ll changed=0,total=0;
double mass;
inline int at(const Move& m,int t){
    auto [a,b,c,d,dc,dx]=m;
    return cur.a[t<=a||t>d?t:t<=a+d-c?t+c-a:t<=a+d-b?t+b+c-a-d:t+b-d];
}
double quote(Move& m,int site,int prev,double progress){
    m.eval();
    int x=at(m,site),y=at(m,site+1);
    int w=W[x][y];if(w< -Ledger::S/2)w+=Ledger::S*Ledger::code(w);
    double h=(log1p(double(m.dx.g)/max(cur.g,1))-m.dc*invB-.000002*m.dx.e)*price;
    double credit=max(0,-w);
    double o=progress<.4?h:0.;
    if(mode==2)return (o+price*m.dc*invB-min(credit,1.5*edgeScale))*.1875;
    if(mode==3)return .125*h-(progress<.4?.25*credit:0.);
    if(mode==4)return .15625*h;
    if(mode==5)return .375*o;
    double v=.375*o-.25*(y==prev)*edgeScale-.5*clamp(-h,0.,.35*edgeScale);
    return mode==6?-v:v;
}
void select(Repair& r,int k,int depth,double progress){
    if(!mode||r.second< -1.e10||k+1>=depth||cur.g<=0)return;
    ++total;
    int y=cur.a[r.pivot+1];
    double d=quote(r.backup,r.alternate,y,progress)-quote(r.move,r.next,y,progress);
    if(mode==7){mass+=d;return;}
    if(d>r.highest-r.second){
        ++changed;
        swap(r.move,r.backup);swap(r.next,r.alternate);swap(r.highest,r.second);
    }
}
}
