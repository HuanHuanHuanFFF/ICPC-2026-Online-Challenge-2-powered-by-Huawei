"""Track local records across adjacent parts of a trajectory."""
from assemble import replace,header,raw
from pathprobe import prefix,test,add_meter
import sys

def inject(s):
    s=replace(s,'struct Lease {',header('core13/harvest.hpp')+'\nstruct Lease {')
    s=replace(s,'    Lease old[N];\n    while(elapsed()<until){\n        for(int j=0;',
              '''    Lease old[N];
    Route archive=cur;
    while(elapsed()<until){
        Route window=cur;
        for(int j=0;''')
    s=replace(s,'                descend<true>(h,int(5+15*t),radius,discount,.55*jitter,temp,width);',
              '''                bool ok=descend<true>(h,int(5+15*t),radius,discount,.55*jitter,temp,width);
                if(profile&&ok){
                    if(profile==1||profile==4||profile==7){
                        Route v=best;splice(v,cur);
                    }
                    if(profile==2||profile>=4)splice(window,cur);
                    if(profile==3)splice(archive,cur);
                }''')
    s=replace(s,'        for(int j=0;j<=n;++j)old[j].set(0);','''        for(int j=0;j<=n;++j)old[j].set(0);
        if(profile==4||profile==5||profile==7){
            splice(archive,window);
            Route v=best;splice(v,archive);
        }
        if(profile==5||profile==6||profile==7||profile==8){
            cur=profile==5?archive:profile==6?window:profile==7?best:cur;
            if(profile==8)splice(cur,window);
            refresh(1,n);
        }''')
    # Same measurements are also possible on the open-instance campaign.
    p=s.index('// 最近几轮仍在使用的接边临时收租')
    q=s.index('struct Lease {',p)
    text=s[p:q]
    s=s[:p]+s[q:]
    s=replace(s,'void campaign(double until,int width) {', text+'''void campaign(double until,int width) {
    Route archive=best;
    int index=0;
    Route window=best;''')
    s=replace(s,'            descend(h,12,radius,discount,.55*jitter,temp,width);',
              '''            bool ok=descend(h,12,radius,discount,.55*jitter,temp,width);
            if(profile&&ok){
                if(profile==1||profile==4||profile==7){
                    Route v=best;splice(v,cur);
                }
                if(profile==2||profile>=4)splice(window,cur);
                if(profile==3)splice(archive,cur);
            }
            if(++index==2*n){
                index=0;
                if(profile==4||profile==5||profile==7){
                    splice(archive,window);Route v=best;splice(v,archive);
                }
                if(profile>=5){
                    cur=profile==5?archive:profile==6?window:profile==7?best:cur;
                    if(profile==8)splice(cur,window);
                    refresh(1,n);
                }
                window=cur;
            }''')
    return s

if __name__=='__main__':
    s=test(inject(add_meter(prefix())))
    s=replace(s,'        profile=m;meter={};','''        profile=m;meter={};
        joins=released=saved=harvested=0;yield=0;''')
    s=replace(s,'<<meter.regain<<','<<meter.regain<<" "<<joins<<" "<<released<<" "<<saved<<" "<<harvested<<" "<<yield<<')
    # Source generated after the declaration of rescue13::valid for diagnostics.
    s=replace(s,'namespace defect {','namespace rescue13{bool valid(const Route&);}\nnamespace defect {')
    with (raw/(sys.argv[1]+'.cpp')).open('x',encoding='utf8')as f:f.write(s)
