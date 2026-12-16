from bench10 import *
def integrate(s):
    s=one(s,'void chained(double end){',(HERE/'seam_swap.hpp').read_text()+'\nvoid chained(double end){')
    return one(s,'if(Recourse::mode&&reroute.count<','if(Patch::mode&&Patch::offer(q,keep,kbest,lo,hi,val,progress))changed=k+1;\nif(Recourse::mode&&reroute.count<')
def kernel():
    return harness(integrate(al()),'Patch',stats=r'''fprintf(stderr,"Patch %lld %lld %lld %lld %lld %lld %lld %lld %lld %lld %.9f %.9f %.9f\n",Patch::visits,Patch::ran,Patch::exam,Patch::positive,Patch::opportunity,Patch::combined,Patch::raised,Patch::saved,Patch::checked,Patch::interacted,Patch::recorded,Patch::peak,Patch::empty);''')
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--make',action='store_true');p.add_argument('--run',action='store_true');p.add_argument('--audit',action='store_true')
    p.add_argument('--variants',default='0,1,2,3,4,5,6,7');p.add_argument('--dev',default='1');p.add_argument('--slots',type=int,default=2)
    p.add_argument('--seconds',type=float,default=2.2);p.add_argument('--label',default='t37')
    z=p.parse_args();tag='T37V' if z.audit else 'T37'
    if z.make:modes(tag,kernel(),range(8),flags=['-O2','-std=gnu++23']+(['-DAUDIT_PATCH'] if z.audit else []))
    if z.run:
        group=dev(*map(int,z.dev.split(',')))
        j=panel([tag+'_'+k for k in z.variants.split(',')],group,z.seconds,[451754299,4386751297] if z.label=='t37' else [601314571] if z.audit else [253780021,819253111])
        execute(z.label,j,z.slots);report(z.label,tag+'_0',True)
