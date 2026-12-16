from glide import *
def makeb():
    s=add(al())
    s=one(s,'if(!res.size||res.value+(mode==5?.24*edgeScale:0.)+r.temp*jitter()<=r.highest)return false;',
          '''if(!res.size)return false;++changed0;
             double allowance=mode==2||mode==5?.65:mode==3?1.25:0.;
             if(mode!=4&&res.value+allowance*edgeScale+r.temp*jitter()<=r.highest)return false;''')
    s=one(s,'int len=mode==6?86:mode==3?64:28;','int len=mode==5?64:28;')
    s=one(s,'double beta=mode==1?0.:r.beta;','double beta=r.beta;')
    s=one(s,'if(mode==4){query<1>(r,len,res);query<-1>(r,len,res);}','if(false){}')
    s=add_mode(s,'Glide',r'''fprintf(stderr,"Glide %lld %lld %lld %lld %lld %lld %lld %lld\n",Glide::calls,Glide::changed0,Glide::installed,Glide::accepts,Glide::records,Glide::span,Glide::invalid,Glide::feebad);''')
    aliases('R14B',s,range(6))
if __name__=='__main__':
    makeb()
    jobs=design([f'R14B_{i}' for i in range(6)],'dev',16,16,2.,[2,3])
    execute('r14b',jobs,int(sys.argv[1]),dt.datetime.fromisoformat(sys.argv[2]).timestamp(),False)
    analyze('r14b')
