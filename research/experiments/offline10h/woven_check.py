"""Independent coefficient check, does not compute star matrices."""
from lab import *
def stats():
    body=(HERE/'woven_check.cpp').read_text()
    exe=compile_cpp('woven_check',body,('T47b',build.sha(body.encode())),['-O3','-std=gnu++23'])
    t,s,e=invoke([exe],HERE/'woven_check.cpp',timeout=120)
    assert t['exit']==0,(t,e)
    f=HERE/'evidence/woven-check.csv';f.write_bytes(s.replace(b'\r\n',b'\n'))
    d=read(f);assert len(d)==10
    # formal series U = 1 + t U / (1 - t^2 U^2) on cut counts
    poly=[1]
    for j in range(11):
        # rearrange U=1+t U+t^2 U^2(U-1)
        poly.append(poly[-1]+sum(poly[k]*poly[l]*poly[j-1-k-l] for k in range(j) for l in range(j-1-k)))
    assert [int(x['linear']) for x in d]==poly[2:]
    print(sum(int(x['orders']) for x in d),poly,flush=True)
    write(HERE/'evidence/woven-time.csv',[dict(sha=sha(f),**t)])
if __name__=='__main__':stats()
