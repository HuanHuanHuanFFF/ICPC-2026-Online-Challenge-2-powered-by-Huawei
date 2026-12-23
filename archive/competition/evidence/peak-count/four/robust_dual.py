"""Optional coefficient production for the seven bounded-ratio branches."""
from scale_dual import compact,Table
from pathlib import Path
import json,gzip

if __name__=="__main__":
    data={}
    for marks in ("+-00","+++0","++-0","++++","+++-","++--"):
        model=Table(marks)
        for anchor in ([0,1] if marks=="+++-" else [None]):
            name=marks if anchor is None else marks+str(anchor)
            data[name]=compact(model,None,marks,anchor)
            print(name,data[name][0]/100000)
    raw=(json.dumps(data,separators=(",",":"))+"\n").encode("ascii")
    Path(__file__).with_name("robust.json.gz").write_bytes(gzip.compress(raw,mtime=0))
