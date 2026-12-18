from pathlib import Path
p=Path('../Basin7/Twin/BasinTwin.cpp').read_text().replace('int main(){read();',Path('exchange.inc').read_text()+'\nint main(){read();')
p=p.replace('    double t=cpu(),mid=t+(end-t)/2.;', '''#ifndef WITHOUT_EXCHANGE
    double lim=min(cpu()+.083,end-.18);
    if(cpu()+.008<lim){
      Plan challenger;
      for(int r=0;r<2&&cpu()+.005<lim;++r){
        int i=r?second:first;double part=r?lim:cpu()+(lim-cpu())*.48;
        if(FarAntichain::search(q[i],challenger,part,r)){
#ifndef SHADOW_EXCHANGE
          q[i]=challenger;
#endif
        }
      }
    }
#endif
    double t=cpu(),mid=t+(end-t)/2.;''')
Path('Antichain.cpp').write_text(p)
