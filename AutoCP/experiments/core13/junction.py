"""Check the composition of the stream and sparse-prefix policies on the
same route. Add a small proportion of pins using the generator's witness."""
from probe import root
import forest,sys,json

def main():
    label,seed=sys.argv[1:]
    dest=root/label
    dest.mkdir()
    log=[]
    for i,key in enumerate(['oak','spruce','maple','birch']):
        v=list(forest.styles[key]);assert v[4]==0.
        v[4]=.018
        forest.styles[key]=tuple(v)
        e=forest.gen(dest,key,int(seed)+i)
        e['pin_probability']=v[4]
        log.append(e)
    (dest/'bank.json').write_text(json.dumps(log,indent=2))
    print(label,len(log))
if __name__=='__main__':main()
