        int mode=profile13;
        if(mode==4)mode=at==0?0:2;
        if(mode==5)mode=at<=1?0:3;
        if(mode==6)mode=(at>=3&&at%3!=0)?2:0;
        if(mode==7)mode=(!at||node.depth<=1)?2:0;
        if(mode==8)mode=at==0?0:1;
        if(mode==9)mode=at%4?3:0;
        if(style==1){
            int radius=extent<0?6:min(12,extent);
            neighbors(node.h,mode==1?6:mode==2?4:mode==3?3:radius,take);
            if(mode==1)fillPorts(node.h,take,4,6,7);
            else if(mode==2)fillPorts(node.h,take,2,4,4);
            else if(mode==3)fillPorts(node.h,take,1,2,4);
            else fillPorts(node.h,take,5,9,10);
        } else {
            int r=extent;
            if(!width){
                if(mode==1)r=r<0?max(r,-2):2*r/3;
                if(mode==2)r=r<0?-1:min(7,r/2);
                if(mode==3)r=4;
                if(mode==10)r=r<0?8:r;
                if(mode==11)r=r<0?r:5;
            }
            neighbors(node.h,r,take);
            if(width)others(node.h,extent,width,take);
        }
