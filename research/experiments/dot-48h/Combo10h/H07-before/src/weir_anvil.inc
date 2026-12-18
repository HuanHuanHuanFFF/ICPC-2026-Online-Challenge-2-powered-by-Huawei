namespace WeirAnvil {
int wakes,prepared,seeds,lower,failed,queried,found,same;
double loss,improved,spent;
struct Seed{Plan a;double v;int gap;};
bool run(Plan&out,const Plan&a,double end,int phase){
 const double start=cpu();if(n<29||end-start<.028)return false;++wakes;
 auto pool=SpanWeir::choose(a,phase,min(end-.017,start+.051));prepared+=pool.size();
 vector<Seed> bank;Plan best=a;
 const double val=a.value();
 for(auto&b:pool){
   if(cpu()+.006>=end||bank.size()>=5)break;
   int m=b.at.size();if(m<3||m>13)continue;
   Plan z;
   // Novelty is a constraint, not a soft score bonus, so the root cannot dominate every alternate.
   if(!NovelIsland::run(z,a,b.at,b.wants,5,13,min(end-.006,cpu()+.024),m<6?3:5)){++failed;continue;}
   int diff=0;for(int j=1;j<=n;++j)diff+=a.a[j]!=z.a[j];
   if(diff<=0)continue;uint64_t tag=0;bool dup=false;
   for(const auto& k:bank)if(k.gap==diff&&equal(k.a.a+1,k.a.a+n+1,z.a+1)){dup=true;break;}
   if(dup){++same;continue;}
   const double score=z.value();bank.push_back({z,score,diff});++seeds;
   if(score<val){++lower;loss=max(loss,val-score);}
   if(score>best.value()+1.e-13)best=z;
 }
 int B0=min<int>(4,bank.size());
 for(int i=0;i<B0;++i)for(int j=i+1;j<B0;++j){
   if(cpu()+.006>=end)break;++queried;
   Plan z;
   if(CycleQuotient::run(z,bank[i].a,bank[j].a,min(end,cpu()+.020))&&z.value()>best.value()+1.e-13){best=z;++found;}
 }
 spent+=cpu()-start;
 if(best.value()<=val+1.e-13)return false;
 out=best;improved=max(improved,best.value()-val);return true;
}
}
