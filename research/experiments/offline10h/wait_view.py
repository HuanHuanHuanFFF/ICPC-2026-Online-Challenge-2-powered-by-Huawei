"""Self-contained, computed 4-way explanation of the 52.573 s event."""
from junction import *
import check

def data():
    folder=HERE/'evidence';rows=read(folder/'wait52.csv')
    x,y=[list(map(int,r['order'].split())) for r in rows]
    z,h=run.readcase(rows[0]['case']);assert all(r['input_sha']==h for r in rows)
    a=np.array(x)-1;pos=np.argsort(a);N=z.n+1
    V=np.column_stack((np.r_[0,z.p[a].cumsum()],np.r_[0,z.o[a].cumsum()]))
    assert sorted(t for t,i in enumerate(x,1) if i!=y[t-1])==list(range(205,212))+list(range(233,239))
    rec=[];target=check.scorer()
    for mask in range(4):
        p=x.copy()
        for index,(i,j) in enumerate([(204,211),(232,238)]):
            if mask>>index&1:p[i:j]=y[i:j]
        out=bench.score(z,np.array(p)-1);assert out['status']=='ok'
        q=dict(case=rows[0]['case'],version='T93-view',input_sha=h,order=p,**out)
        result=check.check_record(q,target);assert result['verdict']=='valid'
        b=np.r_[0,pos[np.array(p)-1]+1]
        f=(np.roll(b,-1)[np.argsort(b)]-1)%N
        marks=[int(t) for t in np.where(f!=np.arange(N))[0]]
        linear=int(V[:,0]@V[f,1]-V[:,1]@V[f,0])
        fee=out['cost']-int(rows[0]['cost'])
        extra=fee-linear
        assert extra==(165353113 if mask&2 else 0)
        rec.append(dict(mask=mask,score=out['score'],gain=(out['score']-float(rows[0]['score'])) if mask else 0.,linear=linear,fee=fee,extra=extra,
                         angle=' '.join(map(str,marks)),**result))
    write(folder/'wait-view.csv',rec)
    return rec,x,y
def main():
    rec,x,y=data()
    seq=[]
    for h,(left,right) in enumerate([(204,211),(232,238)]):
        pos={v:k for k,v in enumerate(x,1)}
        def cells(jobs):
            return ''.join(f'<span class="c{pos[v]-left}"><b>{v}</b><i>{pos[v]}</i></span>' for v in jobs[left:right])
        seq.append(dict(initial=cells(x),alt=cells(y)))
    word='-205 +204 -204 +211 -211 +205 -237 +232 -234 +238 -232 +237 -238 +234'.split()
    graph=[]
    for z in sorted({int(a[1:])for a in word}):
        a,b=[66+66*i for i,t in enumerate(word) if int(t[1:])==z]
        rise=53+28*((b-a)//66)
        graph.append(f'<path data-mark="{z}" d="M {a} 145 C {a} {145-rise}, {b} {145-rise}, {b} 145" stroke-width="3.4" fill="none" />')
    for i,t in enumerate(word):
        u=66+66*i
        graph.append(f'<g data-mark="{t[1:]}"><circle cx="{u}" cy="145" r="5"/><text x="{u}" y="173" text-anchor="middle">{t}</text></g>')
    graph=''.join(graph)
    page=r'''<!doctype html><html lang="zh-CN"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>52.573 秒后的那次刷新</title>
<style>
*{box-sizing:border-box}body{margin:0;background:#f4f3ed;color:#172c36;font:16px/1.7 "Segoe UI","Microsoft Yahei",sans-serif}main{width:min(1070px,94vw);margin:auto;padding:44px 0}h1{font-size:clamp(26px,4.3vw,46px);line-height:1.28;letter-spacing:-.04em;margin:10px 0 14px}small,.sub{color:#526772}small{font-weight:650;letter-spacing:.07em}p{margin:12px 0}section{margin:22px 0;border:1px solid #d1dad8;border-radius:16px;background:#fff;padding:clamp(14px,3vw,26px)}h2{font-size:21px;margin:0 0 10px}.cols{display:grid;grid-template-columns:1fr 1fr;gap:24px}.seq{margin:14px 0;display:flex;gap:4px}.seq span{flex:1;text-align:center;border-radius:8px;padding:8px 1px;background:#d8eee7}.seq i{display:block;font:13px/1.6 Consolas,monospace;color:#375361}.seq .c1{background:#f7cf9d}.second .c2{background:#f7cf9d}.second :is(.c3,.c4,.c5){background:#dae7f6}.second .c6{background:#f1d4dd}
label{font-weight:650;cursor:pointer}input{accent-color:#126957;width:18px;height:18px;vertical-align:middle;margin:0 6px 2px 0}
.numbers{background:#123641;color:white;display:grid;gap:9px;grid-template-columns:1.2fr 1.1fr 1fr 1fr;padding:20px;border-radius:12px;margin:12px 0}.numbers b{display:block;font:600 clamp(15px,2.1vw,20px)/1.6 Consolas,monospace}.numbers div{color:#c3d8d7;font-size:14px}.numbers b{color:#fff}.numbers div:first-child b{color:#a4f3cb}
#marks{font-family:Consolas,monospace;font-weight:bold}svg{width:100%;display:block}text{font:16px Consolas,monospace}path{stroke:currentColor}circle,text{fill:currentColor}[data-mark]{transition:opacity .14s}code{background:#f1f5f4;padding:3px 6px;border-radius:4px;overflow-wrap:anywhere}a{color:#076957}footer{font-size:14px}
@media(max-width:740px){main{padding:20px 0}.cols{grid-template-columns:1fr;gap:13px}.numbers{grid-template-columns:1fr 1fr}.scroll{overflow-x:auto}svg{min-width:680px}.seq b{font-size:14px}}
</style>
<main><small>CF2291A　/　离线研究　/　dev0-local450</small>
<h1>52.573 秒后的那次刷新</h1>
<p>在 450 件任务中，只有相距较远的两小段改变了次序。已知第 941 份纪录后，仅用原图和该纪录，宽度 7 的动态规划在 31 次测试中用时中位 <strong>1.657 毫秒</strong>，完整重建第 942 份纪录。这里的时间是内核时间，取得第 941 份纪录的搜索另计。</p>
<section><h2>分开应用两段变化</h2>
<div class="sub">粗体是任务号，小字是原来的槽号。可以打开或撤销任一段，四种组合均经本地评分器核查。</div>
<div class="cols"><div><label><input type="checkbox" id="one" checked>第 205–211 槽</label><div class="seq" id="a"></div></div>
<div class="second"><label><input type="checkbox" id="two" checked>第 233–238 槽</label><div class="seq" id="b"></div></div></div>
<div class="numbers" aria-live="polite"><div>单图增分<b id="gain"></b></div><div>接缝报价<b id="linear"></b></div><div>交叉修正<b id="extra"></b></div><div>真实费用变化<b id="fee"></b></div></div>
<p>改变后继的旧缝为 <span id="marks"></span>。负费用变化表示更省。四组评分都按实际次序重算，两个单独增分不必相加等于总增分。</p></section>
<section><h2>哪些接缝的费用必须一起算</h2>
<div class="sub">每个缝号出现两次，按新序中的正负事件配对。两根弧在上方交叉，表示相应的费用有互相影响。灰色表示本次未用的缝。</div>
<div class="scroll"><svg role="img" aria-label="七个切口的费用交错关系" viewBox="0 0 988 186">SVG_HERE</svg></div>
<p id="explain"></p><p class="sub">对于第二段，旧缝 232 与 237 的前缀差为 (−22,188, −102,089)，234 与 238 的差为 (−15,067, −76,777)。两个向量的行列式正是遗漏的费用 165,353,113。</p></section>
<footer>轨迹种子 6067990547　·　只对应自造开发图。<a href="evidence/wait52.csv">原始顺序</a>　<a href="evidence/wait-view.csv">四次核判</a>　<a href="residue.md">证明</a></footer>
</main>
<script>
const data=DATA_HERE, blocks=SEQ_HERE, el=id=>document.getElementById(id)
function render(){
 const i=Number(el('one').checked)+2*Number(el('two').checked),d=data[i]
 for(let j=0;j<2;j++)el(j?'b':'a').innerHTML=blocks[j][i&(1<<j)?'alt':'initial']
 el('gain').textContent=(i?'+':'')+d.gain.toFixed(8)
 for(let k of ['linear','extra','fee'])el(k).textContent=(d[k]>0?'+':'')+d[k].toLocaleString('en-US')
 el('marks').textContent=d.angle||'空集'
 el('explain').textContent= i&2?'第二段的四条弦存在交错。只统计每条接缝会漏掉一笔正费用，须加回右侧四条弦的交互。':'目前没有激活交错。逐缝计算得到的净费用与整条序的真实变化相同。'
 for(let g of document.querySelectorAll('[data-mark]')){
   const a=+g.dataset.mark
   g.style.color=a<=211?'#087762':[232,237].includes(a)?'#bb5006':'#4055ae'
   g.style.opacity=(i&(a<=211?1:2))?'1':'.15'
 }
}
el('one').addEventListener('change',render);el('two').addEventListener('change',render);render()
</script></html>'''
    out=page.replace('SVG_HERE',graph).replace('DATA_HERE',json.dumps(rec)).replace('SEQ_HERE',json.dumps(seq))
    (HERE/'wait52.html').write_text(out,encoding='utf8',newline='\n')
    print([(v['mask'],v['gain'],v['fee']) for v in rec])
if __name__=='__main__':main()
