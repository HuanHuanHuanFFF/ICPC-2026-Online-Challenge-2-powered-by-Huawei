// Run the local dashboard's handlers with a minimal DOM and check every submission.
const fs=require('node:fs'),assert=require('node:assert/strict'),vm=require('node:vm')
const html=fs.readFileSync(__dirname+'/dashboard.html','utf8')
const els=new Map([...html.matchAll(/ id="(\w+)"/g)].map(m=>[m[1],{setAttribute(){}}]))
const document={getElementById:k=>els.get(k),querySelectorAll:()=>[]}
const code=html.split('<script>')[1].split('</script>')[0]
vm.runInNewContext(code+`
get('all').onclick()
assert.equal(get('trend').innerHTML.match(/class="dot"/g).length,rows.length)
for (let x of rows) {
  get('select').onchange({target:{value:x.seq}})
  assert.equal(get('table').innerHTML.match(/<tr>/g).length,26)
  assert.equal(get('bars').innerHTML.match(/<rect /g).length,25)
  assert.ok(get('detail').innerHTML.includes(x.id))
  assert.ok(!get('trend').innerHTML.includes('NaN'))
}
get('zoom').onclick()
console.log(rows.length,best.v,last.v,meta.total)
`,{document,assert,console},{timeout:3000})

