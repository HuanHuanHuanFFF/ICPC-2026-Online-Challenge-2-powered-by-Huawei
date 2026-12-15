"""Compare two tail methods on exactly the same stored route."""
from pathlib import Path
import csv,sys
b=Path("build/cf2291/infeas13")
left,right,*tables=sys.argv[1:]
data={}
for table in tables:
    for row in csv.DictReader((b/(table+".csv")).open()):
        data.setdefault((row["file"],row["start"]),{})[row["method"]]=float(row["points"])
groups={}
for (file,_),row in data.items():
    if left not in row or right not in row:continue
    delta=row[left]-row[right]
    for g in ["all",file[:-2] if file.startswith("var") else file.split("-")[-1]]:
        groups.setdefault(g,[]).append(delta)
    if file.startswith("var"):groups.setdefault("adjacent" if int(file[-1])%2 else "isolated",[]).append(delta)
    print(f"{file:16s} {delta:+.6f}")
for k,d in groups.items():
    w=sum(x>1.e-7 for x in d);l=sum(x< -1.e-7 for x in d)
    print(f"{k}: {w}/{len(d)-w-l}/{l} {sum(d):+.6f}")
