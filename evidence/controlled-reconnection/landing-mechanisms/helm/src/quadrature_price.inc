
static int strongerLog=0,extraLogs=0;
bool logQuote(I deltaW,int ug,int deltaG){
 I a=ug,b=ug-deltaG,d=deltaG,price=I(500000)*B;
 bool plain=price*d>=deltaW*a;if(plain||!strongerLog)return plain;
 // For d>=0 midpoint of 1/x underestimates its integral; for negative d interval is reversed,
 // so subtract the trapezoidal upper bound. Positive Q totals => no denominator sign change.
 bool q=d>=0?2*price*d>=deltaW*(a+b):price*d*(a+b)>=2*deltaW*a*b;
 if(q)extraLogs++;return q;
}
