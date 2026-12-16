namespace Query {
int mode=0,tests,won,rate=97,threshold;
bool asked;
long long swaps,seals;
inline int allowance(){
    if(mode==1||mode==3){
        if(tests>=128){rate=clamp(14+won*440/tests,16,97);tests>>=1;won>>=1;}
        return Ledger::now?rate:97;
    }
    return 97;
}
inline void note(bool yes){
    if(asked){tests++;won+=yes;swaps++;seals+=yes;}
}
inline int width(){
    if(mode!=2&&mode!=3&&mode!=5)return 36;
    if((steps&15)==0)return 36;
    return arcHistory>800?10:arcHistory>260?18:28;
}
inline bool screen(){
    return (mode==4||mode==5) && Ledger::now>0 && (steps&15);
}
}
