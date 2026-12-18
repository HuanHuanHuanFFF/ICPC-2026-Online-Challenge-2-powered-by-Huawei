namespace Port {
int mode,counts;
double delta,oldScale;
void overlay(){
 oldScale=edgeScale;
 if(mode==1){Degree::mode=1; Degree::overlay(); delta=Degree::delta; counts=Degree::counts;}
 if(mode==2){Layer::mode=1; Layer::overlay(); delta=Layer::delta; counts=Layer::counts;}
}
}
