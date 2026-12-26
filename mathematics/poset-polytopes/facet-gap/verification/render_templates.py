#!/usr/bin/env python3
"""Render a scalable atlas: Python standard library + Graphviz dot on PATH.
Usage: python3 render_templates.py > eight-point-atlas.svg
All mathematical input comes from the independently checked template list.
"""
from html import escape
from subprocess import run
from shlex import split
from check_templates import templates, properties

def labelmap(tag):
    return dict(enumerate({'A':'pqxabcyz','B':'pqstabyz','C':'pqtsabyz',
                           'D':'pqxabyrs','E':'pqxabyrs'}[tag[0]]))

def layout(edges):
    g='digraph P {rankdir=BT; graph [nodesep=0.12,ranksep=0.16]; node [shape=circle, fixedsize=true, width=0.27, height=0.27, label=""]; edge [arrowhead=none];'
    g+=' '.join('%d;'%i for i in range(8))+' '.join('%d->%d;'%e for e in sorted(edges))+'}'
    rows=run(['dot','-Tplain'],input=g,text=True,check=True,capture_output=True).stdout.splitlines()
    vals=[split(s) for s in rows]; w,h=map(float, vals[0][2:4]); nodes={}; curves=[]
    for v in vals[1:]:
        if v[0]=='node':
            nodes[int(v[1])]=(float(v[2]),float(v[3]))
        elif v[0]=='edge':
            k=int(v[3]); coords=list(map(float,v[4:4+2*k]))
            curves.append((int(v[1]),int(v[2]),list(zip(coords[::2],coords[1::2]))))
    return w,h,nodes,curves

def svg():
    W,H=1156,1146
    print(f'<svg xmlns="http://www.w3.org/2000/svg" width="{W}" height="{H}" viewBox="0 0 {W} {H}" role="img" aria-labelledby="title desc">')
    print('<title id="title">Eight-point posets violating the antichain facet-gap upper bound</title>')
    print('<desc id="desc">All 25 isomorphism classes. Each panel shows the ordinary upward Hasse diagram, and the unique violating maximal antichain as filled teal vertices. Every panel reports actual gap, proposed upper bound, cover count, and purity and width status.</desc>')
    print('<style>text{font-family:DejaVu Sans, sans-serif;fill:#192c35}.label{font-size:11.0px;text-anchor:middle;dominant-baseline:central}.muted{fill:#415862}</style>')
    print(f'<rect width="{W}" height="{H}" fill="#f9faf8"/>')
    print('<text x="24" y="37" font-size="27" font-weight="bold">An atlas of the 25 smallest counterexamples</text>')
    print('<text x="25" y="62" font-size="14" class="muted">Order and chain polytopes · Theorem 10 upper bound · eight vertices in each ordinary Hasse diagram · read upwards</text>')
    print('<circle cx="33" cy="83" r="7" fill="#12675b"/><text x="49" y="88" font-size="13">unique violating maximal antichain</text>')
    print('<text x="340" y="88" font-size="13">* = order dual</text><text x="468" y="88" font-size="13">pure = all maximal chains of equal length</text><text x="821" y="88" font-size="13">max = antichain is maximum</text>')
    graphs=sorted(templates(),key=lambda t:(t[0][0],t[0].endswith('*'),t[0]))
    for i,(tag,edges,a) in enumerate(graphs):
        x0=22+(i%5)*224; y0=102+(i//5)*202
        gap,bad,width,pure=properties(edges); assert sorted(a)==bad[0][0]
        bound=bad[0][1]; labels=labelmap(tag); ismax=len(a)==width
        print(f'<g transform="translate({x0},{y0})">')
        print(f'<title>{escape(tag)}: gap {gap}, upper bound {bound}, {len(edges)} covers, width {width}</title>')
        print('<rect width="216" height="194" rx="6" fill="white" stroke="#cbd6d3"/>')
        print(f'<text x="10" y="20" font-size="14" font-weight="bold">{tag}</text><text x="206" y="20" font-size="12" text-anchor="end">Δ = {gap} &gt; U = {bound}</text>')
        w,h,nodes,curves=layout(edges)
        scale=min(183/w,130/h)
        def trans(p): return (108+(p[0]-w/2)*scale,96-(p[1]-h/2)*scale)
        # Graphviz returns Bezier control points clipped at its (small) nodes.
        # Draw continuation to centres; filled vertices mask the ends.
        for u,v,pts in curves:
            a0=trans(pts[0]); ae=trans(pts[-1]); aint=[trans(p) for p in pts[1:]]
            pdat=('M %.2f,%.2f '%a0)+'C '+' '.join('%.2f,%.2f'%p for p in aint)
            for end, center in ((a0,trans(nodes[u])),(ae,trans(nodes[v]))):
                print('<path d="M %.2f,%.2f L %.2f,%.2f" fill="none" stroke="#5b7074" stroke-width="1.4"/>'%(*center,*end))
            print(f'<path d="{pdat}" fill="none" stroke="#5b7074" stroke-width="1.4"/>')
        for v,p in nodes.items():
            x,y=trans(p); sel=v in a
            print('<circle cx="%.2f" cy="%.2f" r="7.4" fill="%s" stroke="%s" stroke-width="1.15"/>'%(x,y,'#12675b' if sel else '#fafcfb','#0e584e' if sel else '#314c56'))
            print('<text class="label" x="%.2f" y="%.2f" style="fill:%s">%s</text>'%(x,y,'white' if sel else '#1d3440',labels[v]))
        footer=f'{len(edges)} covers · width {width}'
        if pure:footer+=' · pure'
        if ismax:footer+=' · max'
        print(f'<text x="108" y="184" text-anchor="middle" font-size="11.5" class="muted">{footer}</text></g>')
    print('<text x="23" y="1129" font-size="12" class="muted">Template identifiers follow the structural classification; vertex labels follow the corresponding family before order duality. Generated from check_templates.py.</text>')
    print('</svg>')
if __name__=='__main__': svg()
