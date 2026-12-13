        int mode=profile13;
        if(mode>=10){mode-=10;if(!at)mode=0;}
        if(style==1){
            int w=mode==0?9:mode==1?5:mode==2?3:mode==3?4:2;
            neighbors(node.h,mode==0?(extent<0?6:min(12,extent)):w,take);
            int degree=mode==0?5:mode==1?4:mode==2?3:mode==3?5:2;
            int quota=mode==0?10:mode==1?6:mode==2?4:mode==3?8:6;
            fillPorts(node.h,take,degree,w,quota);
        }else if(!mode||width){
            neighbors(node.h,extent,take);
            if(width)others(node.h,extent,width,take);
        }else{
            int local=mode==1?5:mode==2?3:mode==3?4:mode==4?4:mode==5?3:3;
            int degree=mode==1?3:mode==2?2:mode==3?4:mode==4?2:mode==5?2:1;
            int w=mode==1?4:mode==2?2:mode==3?6:mode==4?4:mode==5?5:3;
            int reach=extent<0?32:min(31,extent+2);
            if(extent<0&&mode<=3){
                neighbors(node.h,-1,take);
                if(mode==3)portal(node.h,reach,degree,w,take);
            }else{
                neighbors(node.h,local,take);
                portal(node.h,reach,degree,w,take);
            }
        }
