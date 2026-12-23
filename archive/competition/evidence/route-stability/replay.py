"""Check the sealed bytes, regenerate in a fresh directory, compare content."""
from pathlib import Path
import gzip
import hashlib
import shutil
import subprocess
import sys
import tempfile

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
HELM = HERE.parent/"controlled-reconnection/landing-mechanisms/helm/evidence"


def sealed():
    rows = (HERE/"MANIFEST.sha256").read_text(encoding="utf-8").splitlines()
    for row in rows:
        expected,name = row.split("  ",1)
        path = (ROOT/name).resolve(strict=True)
        assert path.is_relative_to(ROOT)
        assert hashlib.sha256(path.read_bytes()).hexdigest()==expected, name
    print("SHA-256 verified",len(rows),flush=True)


def main():
    sealed()
    with tempfile.TemporaryDirectory(dir=HERE,prefix="replay-") as tmp:
        scratch = Path(tmp).resolve()
        assert scratch.parent == HERE
        target = scratch/"route-stability"
        target.mkdir()
        for py in HERE.glob("*.py"):
            shutil.copyfile(py,target/py.name)
        for origin in HELM.rglob("case.in.gz"):
            folder = scratch/origin.parent.relative_to(HERE.parent)
            folder.mkdir(parents=True)
            for z in [origin,*origin.parent.glob("*.out")]:
                shutil.copyfile(z,folder/z.name)
        for script in ("casebook","profiles","radii","audit","small","spectrum","spectrum_check"):
            subprocess.run([sys.executable,"-B",str(target/(script+".py"))],check=True,cwd=target)
        def outputs(folder):
            return {p.relative_to(folder) for p in [*folder.glob("*.json"),*folder.glob("fixtures/*.gz")]}
        assert outputs(target) == outputs(HERE)
        for name in outputs(target):
            left,right = (p.joinpath(name).read_bytes() for p in (HERE,target))
            if name.suffix==".gz":
                left,right = gzip.decompress(left),gzip.decompress(right)
            assert left == right, name
        print("Reproduced",len(outputs(target)),"files",flush=True)
        exchange = target/"exchange"
        exchange.mkdir()
        for code in ("generate.py","check.py"):
            script = exchange/code
            shutil.copyfile(HERE/"exchange"/code,script)
            subprocess.run([sys.executable,"-B",str(script)],check=True,cwd=exchange)
        def types(folder):
            return {p.name for p in folder.iterdir() if p.suffix in (".json",".gz")}
        assert types(exchange)==types(HERE/"exchange")
        for file in types(exchange):
            old,new = ((p/file).read_bytes() for p in [HERE/"exchange",exchange])
            if file.endswith(".gz"):
                old,new = gzip.decompress(old),gzip.decompress(new)
            assert old==new,file
        print("Reproduced",len(types(exchange)),"exchange files",flush=True)
    sealed()


if __name__ == "__main__":
    assert __debug__ and sys.version_info >= (3,10)
    main()
