from make import *
def test():
    t=(out/'lineprobe.cpp').read_text(encoding='utf-8')
    t=patch(t,'struct Offer {',file('linebound.hpp')+'\nstruct Offer {')
    t=patch(t,'        ++o.work;', '        bound::feed(active,p,q,r,dc*unitCost);\n        ++o.work;')
    t=patch(t,'    priceEdges(best.quality);','    priceEdges(best.quality);\n    bound::init();')
    t=patch(t,'        if(rev)spokes<true>', '        bound::begin(h,rev);\n        if(rev)spokes<true>')
    a=t.index('        double top=-1e20;',t.index('void probeAll()'))
    b0=t.index('int main(',a)
    t=t[:a]+'''        for(int i=0;i<offerCount;++i)if(offers[i].work)bound::finish(i,offers[i].beam);
    }
    bound::report();
}
}
'''+t[b0:]
    gen('bound',t);build('bound')
    sums=[0.]*10
    with (out/'bound.csv').open('w',newline='') as f:
        w=csv.writer(f)
        w.writerow('name stage lines bad strict error splitStrict splitError localStrict localError bothStrict bothError'.split())
        for inp in inputs('01',cases[:2]):
            for label,route in [('warm',out/(inp.stem+'.warm'))]+([('final',out/'full_field'/(inp.stem+'.0.v11.out'))] if inp.stem.startswith('bench0') else []):
                temp=out/'bound.result'
                run('bound',inp,temp,route)
                line=temp.read_text().split()
                w.writerow([inp.stem,label,*line])
                for i,x in enumerate(line):sums[i]+=float(x)
    print('Bound',*sums)
    print('Prune',[round(sums[h]/sums[1],5) for h in range(2,10,2)],'gap',[round(sums[h]/sums[0],5)for h in range(3,10,2)])
if __name__=='__main__':test()
