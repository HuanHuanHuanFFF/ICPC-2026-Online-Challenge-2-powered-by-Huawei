"""Within each observed chain, preserve the acceptance cutoff, vary the feasible prefix."""
from trial import *
def adjusted(t):
    t=one(t,'void chained(double end){',r'''
namespace ExitPick {
int mode;
uint64_t state=4948593653;
ll opens,exits,switches;
double loss,steps;
uint32_t draw(){state^=state<<7;state^=state>>9;return uint32_t(state);}
struct List{
    Plan selected;
    double score=-1e100;
    int found=0,at=0;
    void visit(double val,double orig,int k){
        ++found;
        if(mode==2&&uint64_t(draw())*found>>32)return;
        if(mode==6&&at)return;
        if(mode==9&&val<=orig&&score>orig)return;
        selected=cur;score=val;at=k;
    }
    bool choose(int best,double kbest,double orig,double heat,double progress){
        if(!at)return false;
        ++opens;
        exits+=found>1;
        if(at==best||mode==10)return false;
        if(mode==3&&score<kbest-heat)return false;
        if(mode==4&&kbest>orig)return false;
        if(mode==5&&kbest<=orig)return false;
        if(mode==7&&(draw()&3))return false;
        if(mode==8&&progress>=.5)return false;
        ++switches;loss+=(kbest-score)/heat;steps+=at-best;
        return true;
    }
};
}
void chained(double end){ExitPick::state^=seed;''')
    t=one(t,'double orig=cur.value(),record=bestVal;','double orig=cur.value(),record=bestVal;double need=orig+T/price*logt[rng()&65535];ExitPick::List xp;')
    t=one(t,'Learn::sample(r.pivot,val);','Learn::sample(r.pivot,val);if(ExitPick::mode&&val>need)xp.visit(val,orig,k+1);')
    t=one(t,'if(changed&&kbest>orig+T/price*logt[rng()&65535]){cur=keep;',r'''if(changed&&kbest>need){
       if(xp.choose(changed,kbest,orig,T/price,progress))cur=xp.selected,changed=xp.at,kbest=xp.score;
       else cur=keep;''')
    return add_mode(t,'ExitPick',r'''fprintf(stderr,"Exits %lld %lld %lld %.5f %.5f\n",ExitPick::opens,ExitPick::exits,ExitPick::switches,ExitPick::loss,ExitPick::steps);''')
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--make',action='store_true');p.add_argument('--run',action='store_true')
    p.add_argument('--start',type=int,default=0);p.add_argument('--count',type=int,default=16)
    p.add_argument('--time',type=float,default=2.3);p.add_argument('--slots',type=int,default=2)
    p.add_argument('--label',default='r29');p.add_argument('--until')
    p.add_argument('--modes',default='0,1,2,3,4,5,6,7,8,9,10');p.add_argument('--indices',default='0,2')
    o=p.parse_args()
    if o.make:aliases('R29',adjusted(al()),range(11))
    if o.run:
        jobs=design(['R29_'+v for v in o.modes.split(',')],'dev',o.start,o.count,o.time,list(map(int,o.indices.split(','))))
        execute(o.label,jobs,o.slots,dt.datetime.fromisoformat(o.until).timestamp() if o.until else None,False)
    compare(o.label)
