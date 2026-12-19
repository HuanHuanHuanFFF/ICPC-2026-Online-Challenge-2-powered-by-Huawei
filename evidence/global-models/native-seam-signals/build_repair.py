#!/usr/bin/env python3
"""Compile the unchanged frozen cone implementation with a different diagnostic entry point."""
from pathlib import Path
import argparse,subprocess
H=Path(__file__).resolve().parent;p=argparse.ArgumentParser();p.add_argument('--out',required=True,type=Path);a=p.parse_args();a.out.parent.mkdir(exist_ok=True,parents=True);s=(H/'cones.cpp').read_text();a1=s.rfind('\nint main(');assert a1>0
src=a.out.with_suffix('.cpp');src.write_text(s[:a1]+'\n'+(H/'repair_tail.inc').read_text());subprocess.run(['g++','-std=c++23','-O2','-pipe','-I',str(H),str(src),'-o',str(a.out)],check=True)
