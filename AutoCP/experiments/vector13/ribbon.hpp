        int mode=profile13;
        if(style==1){
            int a=mode==0?(extent<0?6:min(12,extent)):mode==1?6:mode==2?4:mode==3?3:mode==4?4:mode==5?5:3;
            int d=mode==0?5:mode==1?4:mode==2?4:mode==3?4:mode==4?5:mode==5?3:mode==6?5:mode==7?4:mode==8?5:4;
            int w=mode==0?9:mode==1?6:mode==2?4:mode==3?2:mode==4?4:mode==5?5:mode==6?3:mode==7?7:mode==8?1:3;
            int q=mode==0?10:mode==1?7:mode==2?5:mode==3?7:mode==4?4:mode==5?6:mode==6?8:mode==7?3:mode==8?9:6;
            neighbors(node.h,a,take);
            fillPorts(node.h,take,d,w,q);
        }
        else {
            int r=extent;
            if(!width){
                if(mode==1&&r>0)r=5;
                if(mode==2&&r>0)r=7;
                if(mode==3&&r>0)r=3;
                if(mode==4&&r>0)r=at%4?4:r;
                if(mode==5&&r>0)r=at?6:r;
                if(mode==6&&r>0)r=at%3?4:r;
                if(mode==7&&r>0)r=at%4?2:r;
                if(mode==8&&r>0)r=(radius<15?4:r);
                if(mode==9&&r>0)r=(radius<15?3:7);
                if(mode==10&&r>0)r=at?2:r;
                if(mode==11&&r>0)r=at%3?3:8;
            }
            neighbors(node.h,r,take);
            if(width)others(node.h,extent,width,take);
        }
