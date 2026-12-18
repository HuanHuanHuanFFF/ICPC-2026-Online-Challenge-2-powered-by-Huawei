// Exercise the four button states using the exact embedded data, with no browser or network.
'use strict'
const fs=require('node:fs'),vm=require('node:vm'),path=require('node:path'),assert=require('node:assert/strict')
const html=fs.readFileSync(path.join(__dirname,'wait52.html'),'utf8')
const endpoints=Array.from(html.matchAll(/data-mark="(\d+)"/g),m=>({dataset:{mark:m[1]},style:{}}))
assert.equal(endpoints.length,21)
const ids=Object.fromEntries(Array.from(html.matchAll(/ id="([^"]+)"/g),m=>[m[1],{style:{},checked:true,addEventListener(type,handler){this.change=handler}}]))
const document={getElementById:k=>ids[k],querySelectorAll:()=>endpoints}
const ctx={document}
vm.runInNewContext(html.split('<script>')[1].split('</script>')[0],ctx)
for(let k=0;k<4;k++){
 ids.one.checked=!!(k&1)
 ids.two.checked=!!(k&2)
 ids.one.change();ids.two.change()
 assert.equal((ids.a.innerHTML.match(/<span/g)||[]).length,7)
 assert.equal((ids.b.innerHTML.match(/<span/g)||[]).length,6)
 assert.equal(endpoints.filter(t=>t.style.opacity==='1').length,3*((k&1?3:0)+(k&2?4:0)))
 let fee=h=>Number(ids[h].textContent.replaceAll(',',''))
 assert.equal(fee('linear')+fee('extra'),fee('fee'))
 assert.equal(fee('extra'),k&2?165353113:0)
 assert.equal(fee('gain')>0,k!==0)
 console.log(k,fee('gain'),fee('fee'))
}
