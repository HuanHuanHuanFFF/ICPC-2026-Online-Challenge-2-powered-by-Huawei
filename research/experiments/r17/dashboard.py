"""Render a standalone, local and interactive ledger. All values are from verified receipts."""
from prepare import a as HERE
from lineage import rows as read
ref={int(t['test']):float(t['points']) for t in read(HERE.parent/'r16/points.csv') if t['version']=='V131'}
import json
rows=sorted(read(HERE/'online.csv'),key=lambda z:int(z['submission']))
points=read(HERE/'points.csv')
groups={'V'+x['version']:x['lane'] for x in read(HERE/'lineage.csv')}
records=read(HERE/'coverage.csv')
data=[]
for i,x in enumerate(rows,1):
    y=[p for p in points if p['submission']==x['submission']]
    assert len(y)==25
    data.append(dict(seq=i,v=x['version'],id=x['submission'],g=groups[x['version']],s=float(x['official']),
       t=x['date'][11:19],name=x['source'].split('-')[2],ms=int(x['ms']),mem=int(x['memory_bytes'])/2**20,
       diff=[round(float(z['points'])-ref[int(z['test'])],10)for z in y],pts=[float(z['points']) for z in y]))
meta=dict(total=round(sum(max(float(x['best']),float(x['history'])) for x in records),3),
          records=[dict(n=x['test'],v=x['versions'],gain=x['gain']) for x in records if float(x['gain'])>0])
body=r'''<!doctype html>
<html lang="zh-Hans"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>CF2291A · R17 六路实交复盘</title>
<style>
*{box-sizing:border-box}body{background:#f3f5f7;color:#182d43;font:15px/1.55 system-ui,"Microsoft YaHei",sans-serif;margin:0;font-variant-numeric:tabular-nums}
main{max-width:1160px;margin:auto;padding:28px 20px 50px}header,.line,.legend{display:flex;align-items:center;justify-content:space-between;flex-wrap:wrap;gap:12px}
header{margin-bottom:20px}h1{margin:0;font-size:clamp(22px,3vw,33px);font-weight:700;letter-spacing:-.7px}
h2{font-size:19px;margin:0}p{margin:6px 0;color:#50657a}small,.meta{font-size:13px;color:#526880}
.tag{letter-spacing:1.5px;font-weight:bold;color:#176357;font-size:12px}a{color:#125f9c}
section{padding:22px;margin:16px 0;border:1px solid #d7e0e8;border-radius:14px;background:white}
.metrics{display:grid;grid-template-columns:repeat(4,1fr);gap:16px;background:#102d45;color:white;border:none}
.metrics small{display:block;color:#b9cfde}.metrics b{display:block;font-size:clamp(22px,3.3vw,34px);margin:3px 0;color:white}.metrics div:first-child b{color:#63dfbc}
select,button{border:1px solid #c3cfda;color:#133450;font:inherit;border-radius:8px;padding:6px 11px;background:white;cursor:pointer;max-width:100%}
button[aria-pressed=true]{background:#163d59;color:#fff;border-color:#163d59}.legend{justify-content:flex-start;margin:8px 0 3px;color:#3a5168;font-size:13px}
.legend span:before{display:inline-block;content:"";border-radius:50%;width:9px;height:9px;background:var(--ink);margin-right:6px}
.plot{overflow:auto}svg{display:block;width:100%;min-width:730px}svg text{font:12px system-ui;fill:#4f6578}
.dot{cursor:pointer;outline:none}.dot:hover,.dot:focus{stroke:#142942;stroke-width:3}
.info{background:#eef4f7;border-radius:7px;padding:9px 12px;margin-top:6px;min-height:40px;font-size:14px}
.positive{color:#006e58}.negative{color:#ad3a2a}
table{width:100%;border-collapse:collapse;white-space:nowrap;text-align:right}td,th{padding:8px 10px;border-bottom:1px solid #e4eaf0}
th{background:#f4f7fa;color:#50657a;font-weight:500}td:first-child,th:first-child{text-align:left}details{margin-top:14px}
summary{cursor:pointer;color:#1a4669}#records{display:flex;gap:9px;flex-wrap:wrap;margin-top:10px}#records span{border-radius:6px;padding:6px 10px;background:#e4f6ef;color:#12664f}
@media(max-width:740px){.metrics{grid-template-columns:1fr 1fr}main{padding:16px 9px}section{padding:15px}select{width:100%}}
</style></head><body><main>
<header><div><div class="tag">CF2291A &nbsp; / &nbsp; 2026.12.15 &nbsp; / &nbsp; HuanF</div><h1>R17 六路研究与正式提交</h1></div><div class="meta">初测 25 点 · 北京时间<br>本地报告，无外部依赖</div></header>
<section class="metrics" id="metrics"></section>
<section><div class="line"><h2>按实交顺序看得分</h2><div><button id="zoom" aria-pressed="true">909 分以上</button> <button id="all" aria-pressed="false">全部分数</button></div></div>
<p>点击圆点或使用下方选择框查看逐点表现。灰色虚线对应 V131 的 910.620 分。</p>
<div class="legend" id="legend"></div><div id="trend" class="plot"></div><div id="hover" class="info" aria-live="polite"></div></section>
<section><div class="line"><h2>相对 V131 的逐点变化</h2><select aria-label="选择参赛版本" id="select"></select></div>
<div class="line" id="detail"></div><div id="bars" class="plot"></div><p id="extreme"></p>
<details><summary>查看精确分数和差值</summary><div class="plot"><table id="table"></table></div></details></section>
<section><h2>相对开跑前历史最好单点的突破</h2><p>每点按 0.001 分对齐。把不同版本的最好单点加总只用于分析，无法作为单份程序提交。</p><div id="records"></div></section>
<footer class="meta">初测最高分与最后一份正分程序分别展示。最终成绩以平台系统测试为准。横轴代表提交序号，间距不表示实际耗时。</footer>
</main><script>
const rows=__ROWS__,meta=__META__,get=id=>document.getElementById(id),f=x=>x.toFixed(3),sign=x=>(x>0?'+':'')+x.toFixed(4);
const colors={'EvoX 成熟':'#04785c','EvoX Mosaic':'#2975be','KDA-RLAR':'#9156b3','主控融合':'#cc6135','Flame Chase':'#a87a07'};
function family(x){if(x.g.startsWith('E'))return 'EvoX 成熟';if(x.g.startsWith('G'))return 'EvoX Mosaic';if(x.g==='C')return 'Flame Chase';if(x.g==='Fusion')return '主控融合';return 'KDA-RLAR'}
const best=rows.reduce((a,b)=>a.s>=b.s?a:b),last=rows.filter(x=>x.s>0).at(-1);
let current=best,zoom=true;
get('metrics').innerHTML=[['初测新高',f(best.s),best.v+' · '+sign(best.s-910.620)],['最后正分',f(last.s),last.v+' · 终测待判'],['历史逐点拼合',f(meta.total),'原 912.453 · 仅供诊断'],['本轮实交',rows.length,rows.length*25+' 条逐点记录']].map(t=>'<div><small>'+t[0]+'</small><b>'+t[1]+'</b><small>'+t[2]+'</small></div>').join('');
get('legend').innerHTML=Object.entries(colors).map(([k,c])=>'<span style="--ink:'+c+'">'+k+'</span>').join('');
get('records').innerHTML=meta.records.map(x=>'<span>第 '+x.n+' 点　'+x.v+'　+'+x.gain+'</span>').join('');
get('select').innerHTML=rows.map(x=>'<option value="'+x.seq+'">'+x.v+' · '+x.name+'　'+f(x.s)+'</option>').join('');
function axis(x,y,w){return '<line x1="'+x+'" x2="1060" y1="'+y+'" y2="'+y+'" stroke="#dfe7ef"/><text x="'+(x-8)+'" y="'+(y+4)+'" text-anchor="end">'+w+'</text>'}
function desc(x){get('hover').textContent='#'+x.seq+'　'+x.t+'　'+x.v+'　'+family(x)+' / '+x.name+'　'+f(x.s)+' 分　'+x.ms+' ms　'+x.mem.toFixed(1)+' MiB'}
function select(x){current=x;draw()}
function draw(){
 const min=zoom?909:Math.floor(Math.min(...rows.map(v=>v.s))/10)*10,max=zoom?Math.max(911,Math.ceil(best.s)):920,dt=zoom?(max-min)/4:20;
 let xx=x=>82+(x.seq-1)*957/(rows.length-1),yy=y=>232-210*(y-min)/(max-min),s='<svg viewBox="0 0 1080 264" role="img" aria-label="提交分数图">';
 for(let y=min;y<=max;y+=dt)s+=axis(63,yy(y),y.toFixed(zoom?2:0));
 s+='<line x1="63" x2="1060" y1="'+yy(910.620)+'" y2="'+yy(910.620)+'" stroke="#567287" stroke-dasharray="5 5"/>';
 for(const x of rows){let a=xx(x),b=yy(x.s);if(x.seq===1||x.seq%5===0)s+='<text x="'+a+'" y="253" text-anchor="middle">'+x.seq+'</text>';
 if(x.s<min)continue;
 if(x===current)s+='<circle cx="'+a+'" cy="'+b+'" r="11" fill="none" stroke="#142942"/>';
 s+='<circle tabindex="0" aria-label="'+x.v+' '+x.s+'" class="dot" data-seq="'+x.seq+'" cx="'+a+'" cy="'+b+'" r="6.5" fill="'+colors[family(x)]+'"><title>'+x.v+' '+x.s+'</title></circle>';
 if(x===best)s+='<text x="'+a+'" y="'+(b-15)+'" font-weight="bold" text-anchor="middle">'+x.v+' '+f(x.s)+'</text>'}
 get('trend').innerHTML=s+'</svg>';get('zoom').setAttribute('aria-pressed',zoom);get('all').setAttribute('aria-pressed',!zoom);
 document.querySelectorAll('.dot').forEach(el=>{let x=rows[+el.dataset.seq-1];el.onmouseenter=el.onfocus=()=>desc(x);el.onmouseleave=()=>desc(current);el.onclick=()=>select(x);el.onkeydown=e=>{if(e.key==='Enter'||e.key===' ')select(x)}});desc(current);
 const x=current,ds=x.diff,n=ds.filter(t=>t>0).length,k=ds.filter(t=>t===0).length,peak=Math.max(.01,...ds.map(Math.abs)),up=ds.indexOf(Math.max(...ds)),down=ds.indexOf(Math.min(...ds));
 get('select').value=x.seq;get('detail').innerHTML='<p><b>'+f(x.s)+' 分</b>　总差 '+sign(x.s-910.620)+'　<span class="positive">'+n+' 胜</span>　'+k+' 平　<span class="negative">'+(25-k-n)+' 负</span></p><a href="https://codeforces.com/contest/2291/submission/'+x.id+'">核对 CF 回执 ↗</a>';
 let b='<svg viewBox="0 0 1080 245" role="img" aria-label="相对基线的逐点增减">'+axis(70,15,sign(peak))+axis(70,115,0)+axis(70,215,sign(-peak));
 let table='<tr><th>点号</th><th>V131</th><th>'+x.v+'</th><th>差值</th></tr>';
 ds.forEach((v,j)=>{let h=Math.abs(v)/peak*100,left=80+j*39.2,c=v>0?'#087e65':v<0?'#cd583b':'#8696a3';b+='<rect x="'+left+'" y="'+(v>0?115-h:115)+'" width="25" height="'+Math.max(h,1)+'" rx="1.5" fill="'+c+'"><title>第 '+(j+1)+' 点　'+sign(v)+'</title></rect><text text-anchor="middle" x="'+(left+12)+'" y="236">'+(j+1)+'</text>';table+='<tr><td>'+(j+1)+'</td><td>'+(x.pts[j]-v).toFixed(8)+'</td><td>'+x.pts[j].toFixed(8)+'</td><td style="color:'+c+'">'+sign(v)+'</td></tr>'});
 get('bars').innerHTML=b+'</svg>';get('table').innerHTML=table;get('extreme').textContent='最大差值在第 '+(up+1)+' 点（'+sign(ds[up])+'），最小差值在第 '+(down+1)+' 点（'+sign(ds[down])+'）。纵轴按当前版本缩放。';
}
get('select').onchange=e=>{const x=rows[+e.target.value-1];if(x.s<909)zoom=false;select(x)};get('zoom').onclick=()=>{zoom=true;if(current.s<909)current=best;draw()};get('all').onclick=()=>{zoom=false;draw()};draw()
</script></body></html>'''
def encode(x):return json.dumps(x,ensure_ascii=False,separators=(',',':')).replace('<','\\u003c')
result=body.replace('__ROWS__',encode(data)).replace('__META__',encode(meta))
(HERE/'dashboard.html').write_text(result,encoding='utf8',newline='\n')
print(len(data),meta['total'],len(result))
