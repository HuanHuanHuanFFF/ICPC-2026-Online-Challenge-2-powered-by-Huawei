namespace GaugeEnvelope {
int bounds,closed,changes,over,skipped,paidCuts;double paid;long double gap;
bool solve(Plan&out,const Plan&a,const Plan&b,double end,bool* certified=nullptr){
 const double start=cpu();
 if(certified)*certified=false;
 if(start+.004>=end||a.c>B||b.c>B)return false;
 CycleFrontier::Graph m{};if(!CycleFrontier::form(m,a,b,min(end-.001,start+.018)))return false;
 Plan best=a.value()>=b.value()?a:b;
 const double prior=best.value();
 long double UB=1.e90L;
 for(int price:{1,2,4,8}){
    int lo=1,hi=max(1,Q+(n-1)*100000);
    int anchor=max(1,best.g);
    for(int iter=0;iter<6&&cpu()+.0013<end&&lo<=hi;++iter){
       int G0=clamp(anchor,lo,hi);Plan p;
       const double probe=min(end,cpu()+.013);
       bool q=CycleMincut::one(p,a,b,m,price,1,G0,probe,false);
       if(!q)q=CycleMincut::decompose(p,a,b,m,price,1,G0,probe,false,2,false);
       if(!q){++skipped;break;}
       ++bounds;++paidCuts;
       const long double scoreP=static_cast<long double>(p.g)/G0-static_cast<long double>(price)*p.c/B-.000002L*p.e;
       const long double z=log(static_cast<long double>(G0))-1+scoreP+price-1;
       UB=min(UB,z+1.e-11L); // conservative allowance around floating-point rendering, no fast-math.
       if(p.c<=B&&p.value()>best.value()+1.e-13){best=p;++changes;}
       else if(p.c>B)++over;
       const long double value=best.g?log(static_cast<long double>(best.g))-static_cast<long double>(best.c)/B-.000002L*best.e:-1.e60L;
       if(UB<=value+1.e-9L&&best.g){++closed;gap=UB-value;if(certified)*certified=true;out=best;paid+=cpu()-start;return true;}
       if(p.g==G0)break;
       if(p.g>G0)lo=G0+1;else hi=G0-1;
       anchor=lo+(hi-lo)/2;
       // A feasible new incumbent's quality supplies a tangent closer to its true score.
       if(iter==0&&best.g>=lo&&best.g<=hi)anchor=best.g;
    }
 }
 const long double score=best.g?log(static_cast<long double>(best.g))-static_cast<long double>(best.c)/B-.000002L*best.e:-1.e60L;
 gap=UB-score;paid+=cpu()-start;out=best;
 return best.value()>prior+1.e-13;
}
}
