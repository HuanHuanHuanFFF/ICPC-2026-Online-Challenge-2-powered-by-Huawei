from assemble import raw,auto,replace,header
import sys

def chord(s,probability):
    s=replace(s,'constexpr int maxDepth=20;',header('core13/chords.hpp')+'\nconstexpr int maxDepth=20;')
    s=replace(s,'int h=credit==b.credit?p:credit==c.credit?q:credit==d.credit?r:s;',
                'int h=credit==b.credit?p:credit==c.credit?p+s-r:credit==d.credit?p+s-q:s;')
    return replace(s,'        if(width) bridges(h,radius,width,pick);',f'''        if(width) bridges(h,radius,width,pick);
        if(rnd(100)<{probability}) {{
            int reach=min(95,max(19,radius*2));
            if(rnd(2))chord<true>(h,reach,pick);
            else chord<false>(h,reach,pick);
        }}''')

if __name__=='__main__':
    data=(auto/'solvers'/'CF2291A-Relay-Search-Astra-V8.2.cpp').read_text(encoding='utf-8')
    with (raw/(sys.argv[1]+'.cpp')).open('x',encoding='utf-8') as f:
        f.write(chord(data,int(sys.argv[2])))
