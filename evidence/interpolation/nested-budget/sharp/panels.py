"""Replay by default. --build regenerates the finite proof and checks it first."""

from functools import cache
from hashlib import sha256
from pathlib import Path
from tempfile import TemporaryDirectory
import subprocess
import sys
import zlib

HERE = Path(__file__).resolve().parent
TAPE = HERE / "forest-proof.zlib"
LOG = HERE / "replay.log"


@cache
def trees(k):
    if k == 0:
        return ("",)
    return tuple("(" + s + ")" + t for j in range(k) for s in trees(j)
                 for t in trees(k-1-j))


def required(word):
    if word > word[::-1].translate(str.maketrans("()", ")(")):
        return False
    if len(word) <= 16:
        return True
    count, pieces = 0, []
    for j, ch in enumerate(word, 1):
        count += 1 if ch == "(" else -1
        if count == 0:
            pieces.append(j//2-sum(pieces))
    return max(pieces) <= 7 and min(pieces[0], pieces[-1]) > 1


def command(tmp, name):
    exe = tmp/(name+".exe")
    subprocess.run(["g++", "-std=c++17", "-O2", str(HERE / (name+".cpp")), "-o", str(exe)],
                   check=True)
    return str(exe)


def create(tmp):
    all_words = [w for k in range(1, 10) for w in sorted(trees(k)) if required(w)]
    primary = subprocess.check_output(
        [command(tmp, "price_check")], input="\n".join(all_words), text=True).splitlines()
    assert len(primary) == len(all_words)
    pending = [w.split()[0] for w in primary if w.endswith(" gap")]
    other = subprocess.check_output(
        [command(tmp, "dual_check"), "8000"], input="\n".join(pending), text=True).splitlines()
    records = {w.split()[0]: w for w in primary + other}
    tape = "".join(records[w]+"\n" for w in all_words).encode("ascii")
    assert b"gap" not in tape
    return tape


def main():
    if not __debug__:
        raise RuntimeError("Enable assertions for the proof checks")
    generate = "--build" in sys.argv
    with TemporaryDirectory(prefix="cf-pair-budget-check-") as temp:
        tmp = Path(temp)
        tape = create(tmp) if generate else zlib.decompress(TAPE.read_bytes())
        log = subprocess.check_output([command(tmp, "replay")], input=tape)
        log = log.replace(b"\r\n", b"\n")
        print(log.decode(), end="")
        print("uncompressed", len(tape), sha256(tape).hexdigest())
        if generate:
            TAPE.write_bytes(zlib.compress(tape, level=9))
            LOG.write_bytes(log)
        else:
            assert log == LOG.read_bytes()


if __name__ == "__main__":
    main()
