from stream import *
def confirmed():
    s=source()
    s=one(s,'mode==7&&p<.52','p<.52')
    s=one(s,'if(mode==3)return;','if(mode==1)return;')
    s=one(s,'mode==1||mode==4||mode==5||mode==7&&up','mode==3&&up')
    return s
if __name__=='__main__':
    modes('T31B',confirmed(),range(4))
    jobs=panel(['T31B_'+str(k) for k in range(4)],dev(1,2,3),4.52,[83515751791,416197117])
    execute('t31b',jobs,3);report('t31b','T31B_0',True)
