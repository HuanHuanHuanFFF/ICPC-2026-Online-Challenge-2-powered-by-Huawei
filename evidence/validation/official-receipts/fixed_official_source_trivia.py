#!/usr/bin/env python3
"""Companion to the 125-ID fixed official-source repeatability audit.

Result: among 125 distinct self-owned submission IDs (118 with total score)
and 7,057,477 signed source bytes there is NO repeated canonical byte string
after deleting comments and whitespace outside literals. 124 different lengths
already separate all but one pair; that remaining 39,291-byte pair differs at
three positions, starting at zero-based 25,691: ASCII 49 vs 48. This is not an
estimate of online variability. Different canonical source can yield the same
executable or behavior. Identical coarse strings would NOT alone establish
semantic identity (directive line breaks, line macros, stringization, lexer
boundaries, build environment). Raw strings, line splicing and trigraphs do
not occur in this fixed corpus. No compiler or contest program is invoked.

Use: python -B fixed_official_source_trivia.py MANIFEST_DIR SHARED_DIR ZIP_DIR
      [CHECKOUT_CONTAINING_68_REGISTERED_SOURCES]
No network, judge access, disk writes, archive scan or speculative source recovery.
With no checkout, reports precisely how many originals are re-read; siblings'
published source/score manifests must match the two stored byte digests. The
125 diagnostic receipts below were each computed on the full original bytes:
68 exact GitHub blobs of fixed commit 320e488afb9adfc879e03f25862bcc9aced09b51
and 57 exact sources from the previous 4 own ledgers; each ID's original
SHA256 AND Git blob ID verified before analysis. This file prints no source.
"""
from pathlib import Path
import sys,json,hashlib,re,zipfile,collections
def sha(x):return hashlib.sha256(x).hexdigest()
def git(x):return hashlib.sha1(b'blob '+str(len(x)).encode()+b'\0'+x).hexdigest()
def canonical(raw,keep=False):
 x=raw.removeprefix(b'\xef\xbb\xbf').replace(b'\r\n',b'\n').replace(b'\r',b'\n')
 spliced=len(re.findall(rb'\\[ \t]*\n',x))
 x=re.sub(rb'\\[ \t]*\n',b'',x)
 assert not re.search(rb'\?\?[=/(\'!)<>-]',x), 'requires trigraph review'
 for h in re.findall(rb'(?m)^\s*#\s*(?:include|include_next|import)\s*<([^>\n]*?)>',x):
  assert b'//' not in h and b'/*' not in h and b'"' not in h and b"'" not in h, 'requires header-name review'
 rx=re.compile(rb'''(?P<ws>[ \t\v\f\n]+)|(?P<line>//[^\n]*)|(?P<multi>/\*.*?\*/)|(?P<raw>(?:u8|[LuU])?R"(?P<delim>[^ \t\v\f\n()\\]{0,16})\()|(?P<literal>(?:u8|[LuU])?"(?:\\.|[^"\\\n])*"|(?:u8|[LuU])?'(?:\\.|[^'\\\n])*')|(?P<number>(?:[0-9]|\.[0-9])(?:[eEpP][+-]|[a-zA-Z0-9_.]|'[a-zA-Z0-9_])*)|(?P<id>[a-zA-Z_\x80-\xff][a-zA-Z_0-9\x80-\xff]*)|(?P<other>.)''',re.S)
 i=0;sig=[];nums=[];ids=[];count=collections.Counter()
 while i<len(x):
  m=rx.match(x,i);g=m.lastgroup;t=m.group();i=m.end()
  if g in ('ws','line','multi'):continue
  if g=='raw':
   stop=b')'+m.group('delim')+b'"';j=x.index(stop,i)+len(stop);t+=x[i:j];i=j;count[g]+=1
   assert not spliced,'spliced raw source needs review'
  elif g=='other':
   assert t not in (b'"',b"'") and not (t==b'/'and x[i:i+1]==b'*'), 'unclosed literal/comment'
  elif g=='number':nums.append(t)
  elif g=='id':ids.append(t)
  sig.append(t)
 out=b''.join(sig)
 return dict(norm=sha(out),num=sha(b'\0'.join(nums)),idents=sha(b'\0'.join(ids)),normbytes=len(out),raw_literals=count['raw'],splices=spliced),out if keep else None
def normreg(row,b):
 assert len(b)==row['bytes']and sha(b)==row['sha']and git(b)==row['git']
 k,_=canonical(b)
 return dict(id=str(row['id']),rawsha=row['sha'],git=row['git'],has_score=row.get('score') is not None,**k)
def loadreg(p):
 a=p/'main-valid-source.json';b=p/'cloud-prior-aggregate.json'
 assert sha(a.read_bytes())=='ecbe789691d6e7b5f6b3f78b525b1e138266b4e1be99c8b537ccbac3869a974c'
 assert sha(b.read_bytes())=='fa9ccea07c35bbc64e2dcdf4cce2fa13de84be8fc0f65acaefa2d71e1f817a47'
 out=json.loads(a.read_bytes())+json.loads(b.read_bytes())['unique']
 assert len(out)==len({r['id']for r in out})==125
 return {str(r['id']):r for r in out}
def checks():
 f=lambda b:canonical(b,True)[1]
 assert f(b'a/**/ + + b')==f(b'a++b')
 assert f(b'char c=\'/\';const char*s="a b//";')!=f(b'char c=\'/\';const char*s="ab//";')
 assert f(b'char const *s=R"tag(/* xx //)tag";')==b'charconst*s=R"tag(/* xx //)tag";'
 assert f(b"int x=1'000; // comment\\\n int y=40;\n") == b"intx=1'000;"

REC="""402285123,16296,2f1297aeee71f1dcd1069488b5629f641e965d5714720b35d9923387e05227bd
402285555,24764,dbc8c7ae9206a025cc58831eacabd9e6d1a0197a5652a715f5e09a6a5fd62332
402286541,25681,71dbdcdb6749e1947cff72b7abfd6b2a6439802e68c5c19c2a6934d602cd71cf
402288004,26322,96c22d968fc76dce0a64e7bf0a433c751debb3ead7a818289e5d552429b7e2da
402291169,27058,c0e2db8207ba6ab0341908f9a6d9f290c0ed796bd5cc32747f2878e431f7b56f
402292900,27121,b651e94368e465db078e0fc9294a3e6403b8a23ec52e5977e6ea776ee33045c2
402294562,29761,f2112f649d3813ee246760230a4ad406b57a9cf7465583939d96bf7c72929c75
402299491,34282,17c6398d036dc3f589c4432dbc1c5a41c50909a9e122a733460e7933c5b0f212
402300168,39291,a89daeee3f1989bb67a54c4fbf80a7a0477b51c442f7a20ecb18ed9bc396855e
402301555,33064,1b1054464d31f188e1cd53570b7b325221ce13afd1c94af9c147a0e71b2a2cfd
402302480,41875,9e39e04f392ac3a4caa14f38aacfd1f3bbd78fc3b77f49547f0a42ce764c7ea0
402303441,43619,d4e6b2d974bdf768d8bb42d9b5c5425dbbea74bfa04d66de495d5b98e1b33146
402304434,39291,ae99c0e00b1b2be366b391dc3f52d1e5794ba37a5be6c50e6ea18840aa0f2cb3
402305193,39290,ec0dbd4264dbcab31274d9ad086540600d457424417c2e1e317fecf88f90f45b
402306187,39329,2db056de8442c6c193352f4ba14da29681caa16315066e28e2bf8a61dd831e96
402310790,49571,6fc4240abbf31b87054035e3bc7bdd61f89c8c4abb35877a0edd77d12bf7dd0c
402313118,48277,e59f757c329fd281a6f927b599c1876295995471cf61fb694ac43285482030ac
402320266,51010,b5464a9f5eec26c98b7d0a49b00898a4562772b80072ce5dba9e694dff8c435e
402327829,52632,c80a2a6f83b6a5544f95da594854ad1ae79d799219b5ba475bff7331b0d4d2e4
402336393,52988,fb69648490273f33dde55bf6cc9d4540335143935b4b4a1a2dd96b1e11f96509
402337771,49980,37ed69222dd3a6994cb21060d8f234401e458ba499514815d608b13b831cbbf9
402341764,50755,92ed6b7d1eb20b076e15ee83f294ee33224c7b46756149059ecea4a56797cb3a
402348662,50498,6ecc66a325ff5eb72198fb0bfb634b82cda2b849f824d8e611a99e67c4fb69bb
402351137,51139,d65d4964106dd87840c43bfae64670fc8c0e31d0ab1b91abf923eaa7f48fde92
402352249,48997,8fa109251bfa2cdb239c5cc0ac3695223adb289e9aac5095e768ad822467c07a
402355678,48648,6d1bfa75ae50652459e669c59f49b24b925aedb24472734f3527bc6799b10957
402358104,49209,31ac51549b94350b9e968f43870d30fe776de95d84d423c691906a63ebaa1b62
402360214,49965,82d0e44aa81204a72d3ee8323c4436c790086426a9f652a4e71c4b73ca4fdd38
402361051,50937,23fded0e2faa480a792173873c3ad95485179572c1957f595a641bd6ce8076ec
402365068,48655,afa3c73971e4c869c5bf29e7d63605131466e571026306dc636c2f81d0db8287
402366724,49825,b26408afa5ffe795be02b460c859fcf41a69b19636f9460911b403687f73f786
402546126,16488,351617250d4da3f9791992f338c5ef04c6b7f1dc9a9b87a11e3556fda11e23a8
402547702,19407,b43c3ed353f6af879d5e700431fda0715319b979ff3a8b1333ee7c250c48ef44
402550620,26167,35eab4bafea08777d9fed49cd480a034bdf03aa17fcca1b6a718fa3a4261bd2d
402552768,25111,3359add0aa89fe8e156fd6a4a32eaee767423386b2461450ee5d38c4a79c6b5d
402554912,28251,f85018930495253016cf99ed5150ff60eb81f9bf11320a772d6e821a3f249bdf
402557063,28768,4164cc52ada01b063deb7a64eaaae662d97d34e05a6440830c97566868013da2
402561486,30636,d4bbbc31d1ce05bbaccdad12ce17126fa37b04932f92f1fa7e16bbc8c2a31b13
402563282,37829,3444246fc372d12bc70c6a0f67d929671b9ade79d59a90b0f5d34bf0cc48ebfd
402564070,38284,70ddc220c520023b1fb9567747f92b423d71c58c1fc49e5752a17bcca88f55e7
402566193,41029,a0737f1db3e76ac275889b929b9229947091ab386fdd95d58f39404259e43421
402567750,44295,961e5bc458363ef7d70abf7a5b81735037a81fe8fbd9c75fc7a7f0fbf2eef58f
402568443,46433,08c59db9aa4ddea85272abd0d9d2e6ddf346be5d7b48804de544053b5ee5f49a
402569289,46555,e63bfd1fe71bec7f1c917721e1c82f9a4f7f58ee5e406bcbc868ca1a4477c2f8
402570811,46736,c5b1a48f7722f7640826dc142d48defd399309778a6c6048425e6e90307b030a
402571555,43882,59c324681c919aa4018aadff0f24561a1680c025d417d5cb296274d6d68fa63e
402572436,45887,71bf8ec4679f413b7a8e396fe60a354e77946ef0fbbbbe01c7d2ed5345024041
402572997,42026,0cb2c6d6def784cf6e0442bb2a234cdf20ba8f3e2478d20ef92a7dcda572ce26
402573640,43421,78620f99150771f1c6283afa141f03647444878cf84a8e39a16455386107788a
402574570,44381,3e9c37fff51ce51ce8ccde00e85a0f63c6ac41ecd13767e8670635cd897a9b6b
402575129,42774,d7b9f8366fe3c0f42b129a68ae30e05a620cc7d112d03971856835a32b2de7c8
402576040,43943,ba1102319d966733c8f5dd130548b18eef77e6d348a13287ba98bf2c19255a7f
402576611,45245,aaa8056fcebd1265051a336d37d62da4a91eda5a4291c695950da21580dd6ce0
402577150,46521,e90ff2533894871904ea488e2dfa4ccd02bf7e676211403ac27c4c30928fa20e
402577772,44984,c3400e4e1996fa5027da5a9b6e762f715905ed9fe73d5f613661d4b965ed7a54
402578771,49482,2dca4e6ba98fd964d3ed4763b5513c33229c4a6082328c14ba0e6f1c93e0c84d
402579427,49754,86d6794e879617f0042913d7229a43f473eaeee87087fe4b5742a29ca6f6f02f
402673468,53058,cd04a8b1b04605f524187b2a5ec846781de3307a38fd32ac910f5eb4c3fa7ec1
402673528,52892,0405eeea823510e895ca5b627a3d1548af02a6a2d199d1a62874ab15442c4c97
402674671,54151,ff73e6d8d45af8be97e053bc641147fc898644e58d437c690ed16e24ee124784
402674786,54154,afe236b4059c0308973f3c458fe20964b710b23c22e7327bccd19760e6aadb57
402675939,42124,92ac8c9fb64e277c0419aad1f317bf79d45109691a464dd8563882bfa65d0752
402675954,52895,952638887926e75e8627ed6bb38104c639575e54d6a6ba88001fe28c07e54adb
402676924,54242,8ed1fc9ec34e3dd9c7ea02d822daf15921f3d59f9dfb29f79ef89bc0a591111a
402676943,53021,fee6af7f68d018da7dfa0ad3d12f3e86edb842a9e1b1e21a810da00941ce73aa
402677779,53074,0fb4d5045cfcf128dd82358c7bfb460e96b370658f9baaae906fd1fc0af24229
402677798,55591,e24b7697e7e9099f5d1c6993d573f40d4ccb297da8a521ae66bfdc8ca4df1818
402678651,54562,0c7ece28532aa0fdcd71196fa5cce130bbd8b630d17eb138f52a77f1ebcdc9a8
402678733,55987,f1156b9017512ff2d8c8f24e1a87a169023c0b0f5b6137db5fc9c87a139ecd6e
402679631,53497,c896ff7455532122f1eff1ec8b356e99c983b2e238da12e533976484ea80a17d
402679773,55679,73ca1fc8136c5c2ea70798de5013e8a243ab5fd6b9cffa72e39cc803e502c4d6
402680809,55668,17f632717bafa710252d811d8a1af5e6794f0dafddb9adb8b32bd0ef7e896ddd
402680836,54268,05f0ead8e0cbf7e23fe92f51cd94be334285b7dd4f8b3ba3aed4ad69f8c23562
402681841,55632,af856f5f1a7c7f0fe2a41f95431d1b701eefd1680fe496da0a19fd0df409b15e
402681870,54638,a22252a2c49542178b6673cca4769cc2de7befd0b41d5670c49796f42ea99369
402682878,55706,c8a7dc1d23dbb15a0a854e2ba327b3b6c6a1139a9bf6c9935e7a80c75f875b4d
402682896,54045,3a0d67df468cd0306cab589a2acf3dae15e2ec4160af61b6636b7d060633f76e
402684364,53617,09c1e3f1d6e794a5cc600ef2cc4be39bebbb0e3eed04ac6c50f45ef65825502a
402684414,54220,a570cae2ee4cfc7d77ade7cf385ca4d9af2c16b773f049c5aa58d50254301cf9
402685668,55812,309f8a7c6f8e4b1821bf450556544b4534daf0d06fa4aeb090a6d7461ab92bce
402685696,55899,6200755d766be6208c558213412eba4b5fc8b22ec546c7d68664499812a76514
402686941,54077,1d3118fb97feafb0de0c082c2aec9842753903352c79949c008c8eef74fa9407
402686971,54859,b156d1e6e184b3120324057ed6988c8f2ba2e374249b696d68e7b178e0f5dfe2
402792948,55594,675525e672937a2db5e8686753db62a364ac5484411ac46d8782eaf0eedf41af
402814527,55751,e59d0888ef4cca908e6bfb95d80683a3529bd3c6654c201e490d4372ab8e138e
402815475,55779,393a9035cc68a6a64b8e6491dfedcfc6d0d9aee201ad981d506ae3c89693bf3e
402816644,55663,0cc3bf3f49c5d86292feec6c53165973a309ec627feaf7342d09550a59abf1d2
402816699,55419,f786ca8da1bb546d9b789c2e8b9f681677d1b0ca5add47f74d906ab0a02b331c
402818526,53765,1212bbc1a514a91e9582a40fd5bcda61fed7cb4f3db087f8b140b610aa5cf7a0
402818564,55775,50a498cdcf6be14595962cc1a9651fd7953a5ff2eb867f24cd04ac768fc9dd37
402821026,55407,acc9ccbbd706cbbc939ae0d4b4b9b2c7df50424bab867e2631f4af52fcbcd9cc
402821055,55833,2f3f17efdf800fa5b260d57906520a109eff45351949d19123e33b783c5f9421
402823150,55777,c34c6d835374e0facfee6982b79b1a1c1cde7b078a24d9470befbba435665bc8
402823192,56422,b202e724fb510595b007c9f080ba33b81274e65a94cbfc07dda9cecc31d96fde
402825638,55466,0907bf78cb0c06f71ee83f3c2e4a1ff784079cb5f531b264052b22b999318cc2
402825684,54630,a5dc5144f8745a5ed51f2ef116749a2241c318cb88ca8cc0f7e51075d7da6df0
402827719,54121,26107f744fe05d69544a870ad4ff48217af3b860833e176fcac97d54ff162f1b
402827768,56447,395eba7f10d198bccf26010d83bbb58dd9f41c01d473e994f8858a778d35c377
402830942,55078,ccecaba861343ae36a7caee900ddc4e690b4070edb76e1b7b58d926a17093f97
402831027,54138,5d74cf021ea5d92e77ff1e0f1bae6d215625527626dfb231f118bcbe18ae92d3
402831946,55923,9b444748dd0011493b29491482aa15881315423df99f8c04d1998ca08e90fc9a
402832037,55828,58ceaed9cf18bbf3b7e81e1171ecf9ea9413e70b93212f36e043b6d31f45f175
402834039,55950,3f02defc589ebd909074deb12abf1c4ec5c465152660d34cc731e000672c48cb
402834085,55967,515d75ce04b53658a002412701b5477a2eb2c0aca34ca1fa250adb89e32c22bb
402836261,55990,2e615fccd36043e03f4055113ac3a8827ac305ce58e38d2d2985fe60cebc633b
402836302,56385,221e042f5d8bb6dca069589f56c6dbe563bb6dcbf434dcbba5ff417fe9c32d73
402838573,55879,7fc5f027feaa40e44578c7ba5565b4267334d2ee52648ab615f625696b2e0aaf
402838623,52973,0b2ab95ef4723c6d9774929cb0eda65c7877b777257003bc5b4d195851e04197
402840919,55536,753e19b7ea1e62fbdb4616a41cd3bb8430c044150c465a4f286d71725b48b0d6
402840959,54408,262bdfec462cd232c5069a29ada299c5863fe2bd93b9fa875e4874e743fb34a5
402843822,54943,f7f4e238415b4b5e4d468c026b4bef90a37db1c6fd284f1d0bbee6a8f74c3c76
402843868,55778,fdb949ba980b33a54751dc7c7bf0a731e17d90d0249db84766be4704d62a985b
402846571,50419,522efd1564cf07cd913edb447dbb70d1c2c286edd22eca4d95a1b22ede11f0a7
402846613,56133,5b392a3529e22f734a090b85ef9f9c56597bc848de8513e80eaf7f614b619eef
402848987,51241,5e7615dab9472510964f8e144ec13c7e877f14d31c5501567b1b2056dc7339ce
402849025,56309,4eb3cb0c3501889f91159af8d1f208970541811b0ef5af08b664c2bf1e9baceb
402905956,55869,f3c4a1d3d012779c5c0cbae0b4a2de8b60418ab5e461bc6f39466ad9ff32df35
402907779,55964,f9f192bc440432047a70a9a2324358ebb21070c5ab194da7193e006e62977a08
402909660,55882,e1fbe4ed353779d693c01b064fdf9476687c1a677f964760711664f80196a4e4
402911708,55906,1ad7575da546146cefac4f5422e81e119a8d7a8026f0ed3d1d136a74821738a4
402915214,55979,a0cd8ec334001687e7d98dc1e6e6735d20111090ff316556e007c6a4cdecf276
402916468,55960,38a6cede7933a4e617da3ca875db20383ab40daaf091eb98a605acea4bbdfa6e
402922248,55835,d0a455a6a552326cd2290cdff0855e8b1f382e9015f3ea66dcd47632f348544f
402927330,58754,4b650b5a13d837d336f4fff342231fcd713c81068a4392b2bfad5f47761efccd
402940586,58290,6d2470af9ab813c5e81297f97b68f9a74f69cfa81934b5f562c70d0e254212b4"""
def certify(mdir,base,zipdir,checkout=None):
 checks()
 reg=loadreg(Path(mdir)); expected={line.split(',')[0]:(int(line.split(',')[1]),line.split(',')[2]) for line in REC.splitlines()}
 assert set(expected)==set(reg) and len(reg)==125
 assert sum(q.get('score')is not None for q in reg.values())==118
 assert sum(q['bytes']for q in reg.values())==7057477
 wanted_pair=['402300168','402304434'];pair={};read=0
 for ID,row in reg.items():
  if 'where' in row:
   path=row['where']
   if '!' in path:
    fn,member=path.split('!',1);assert fn=='CF2291A-\u7814\u7a76\u4ea4\u63a5-2026-12-17.zip'
    with zipfile.ZipFile(Path(zipdir)/fn) as z:b=z.read(member)
   else:b=(Path(base)/path).read_bytes()
  else:
   if not checkout:continue
   b=(Path(checkout)/row['path']).read_bytes()
  k=normreg(row,b);assert(k['normbytes'],k['norm'])==expected[ID]
  assert not k['raw_literals'] and not k['splices']
  if ID in wanted_pair:pair[ID]=canonical(b,True)[1]
  read+=1
 assert len(set(n for n,h in expected.values()))==124 and len(set(h for n,h in expected.values()))==125
 A,B=(pair[k]for k in wanted_pair); d=[j for j,(x,y)in enumerate(zip(A,B))if x!=y]
 assert(len(A),len(B),len(d),d[0],A[d[0]],B[d[0]])==(39291,39291,3,25691,49,48)
 print('Original source bytes re-read for %d/125 IDs on this invocation; 125 archived lexical receipts, 124 lengths, zero repeats. No execution comparison.'%read)
if __name__=='__main__':certify(*sys.argv[1:])
