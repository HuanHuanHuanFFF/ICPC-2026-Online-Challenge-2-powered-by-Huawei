from lab import *
def rustbuild(name, extra=(), debug=False, source=None):
    if source is None:source=(auto/'solvers'/'CF2291A-Direct-Perf-Codex-V21-PerfRS.rs').read_bytes()
    rustc=tool/'rust'/'bin'/'rustc.exe'
    env=os.environ.copy()
    env['PATH']=str(rustc.parent)+os.pathsep+env['PATH']
    cmd=[rustc,'--edition=2024','-O','--cfg','ONLINE_JUDGE','-C','link-args=-Wl,--stack=268435456','-o',d/(name+'.exe'),*extra]
    if debug:cmd+=['-C','debug-assertions=yes','-C','overflow-checks=yes']
    with (d/(name+'.warnings')).open('wb') as f:
        ret=sp.run([*cmd,'-'],input=source,env=env,stderr=f)
    if ret.returncode:
        print((d/(name+'.warnings')).read_text(errors='replace')[:2000]);raise RuntimeError('rust build')
if __name__=='__main__':
    src=(auto/'solvers'/'CF2291A-Direct-Perf-Codex-V21-PerfRS.rs').read_bytes()
    if sys.argv[1]=='cross':
        src+=b'\n'+(here/'cross.rs').read_bytes()
        for tag,check in [('xrs',False),('xrsdbg',True)]:rustbuild(tag,['--cfg','perf_cross','-A','dead_code'],check,src)
    else:
        rustbuild('perfrs')
        rustbuild('hperfrs',['--cfg','perf_lab'])
        rustbuild('hrscheck',['--cfg','perf_lab'],True)
        print('rust',len(src),hashlib.sha256(src).hexdigest())


