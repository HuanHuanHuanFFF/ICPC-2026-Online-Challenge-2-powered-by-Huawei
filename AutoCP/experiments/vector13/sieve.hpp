inline int section(int reach){
    if(reach<0)return -reach;
    int m=profile13;
    if(m==1)return 1;
    if(m==2)return 2;
    if(m==3)return 3;
    if(m==4)return 4;
    if(m==5)return 6;
    if(m==6)return 2;
    if(m==7)return 1;
    if(m>=10)return m-10;
    return reach;
}
