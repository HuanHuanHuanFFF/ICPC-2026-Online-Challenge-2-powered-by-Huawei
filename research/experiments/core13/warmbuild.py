"""Carry a weak boundary from one warm update to the next. No input labels."""
from assemble import auto,raw,replace
from pack import packed
import sys

def lift(s,rate=48):
    s=replace(s,'namespace twin {','namespace twin {\nint carry=-1;')
    s=replace(s,'    ++hits;\n#ifdef TWIN_VERIFY','''    ++hits;
    // The exposed cuts differ on the two sides of the old pivot t.
    // Use a noisy residual tournament. Zero and n cannot be pivots.
    int port[5]={l,l+t-b,c+h-t,h,t};
    float topLoss=-1.e10f;
    for(int j=0;j<5;++j){
        if((j<2&&!ai)||(j>=2&&j<4&&!bi))continue;
        int p=port[j];
        if(p<1||p>=n)continue;
        float k=float(globalSearch::loss[a[p]][a[p+1]]/edgeScale);
        float score=k+.22f*jit[rnd(32768)];
        if(score>topLoss)carry=p,topLoss=score;
    }
#ifdef TWIN_VERIFY''')
    s=replace(s,'            draw(j,r,v>=16 && rnd(2)?5:r);',f'''            if(carry>0&&rnd(100)<{rate})j=carry;
            carry=-1;
            draw(j,r,v>=16 && rnd(2)?5:r);''')
    return s

if __name__=='__main__':
    s=(auto/'solvers'/'CF2291A-Relay-Search-Astra-V12.2.cpp').read_text(encoding='utf8')
    text=lift(s,int(sys.argv[2]))
    with (raw/(sys.argv[1]+'.cpp')).open('x',encoding='utf8')as f:f.write(text)
    print(len(packed(text,sys.argv[1])))
