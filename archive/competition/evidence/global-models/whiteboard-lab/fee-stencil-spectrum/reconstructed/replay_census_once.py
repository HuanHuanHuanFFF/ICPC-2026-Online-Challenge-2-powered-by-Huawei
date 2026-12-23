#!/usr/bin/env python3
"""Replacement-host, single-core, shared-lock exact byte reconstruction of one previously measured mathematical census."""
from pathlib import Path
import os,time,hashlib,json,subprocess,gzip,fcntl,resource
W=Path(__file__).resolve().parent;lock=W.parent/'structural-benchmark.lock';old=json.loads((W/'pre-reset-receipts.json').read_text())['completed']['signed_census']
sha=lambda x:hashlib.sha256(x).hexdigest()
def run():
 expected_header='980af81bc9cf1476331b67e0b1ff6b63f74f7238ad03d42ff8cbc8f36608c5ab'
 assert sha((W/'signed_volume.hpp').read_bytes())==expected_header and sha((W/'signed_census.cpp').read_bytes())==old['original_census_cpp_sha']
 exe=W/'signed_census.rebuilt';rawfile=W/'signed-census-n500.csv.gz';assert not rawfile.exists(),'one-off replay already saved'
 with lock.open('a+b')as f:
  fcntl.flock(f,fcntl.LOCK_EX);assert time.time()<1797659950
  def cpu():
   core=min(os.sched_getaffinity(0));os.sched_setaffinity(0,{core});resource.setrlimit(resource.RLIMIT_CPU,(70,70))
  subprocess.run(['g++','-O2','-std=gnu++23','-pipe',str(W/'signed_census.cpp'),'-lgmpxx','-lgmp','-o',str(exe)],check=True,timeout=65,preexec_fn=cpu)
  st=time.monotonic();s=subprocess.check_output([str(exe),'500'],preexec_fn=cpu,timeout=75);spent=time.monotonic()-st
 gz=gzip.compress(s,compresslevel=8,mtime=0);rawfile.write_bytes(gz);rows=[tuple(map(int,v.split(b',')))for v in s.splitlines()[1:]];N=1+sum((q-1)*(1+(u!=v))for u,v,q in rows);asym=sum(2*(q-1)for u,v,q in rows if u!=v);assert len(rows)==124750 and str(N)==old['all_distinct_words']and str(asym)==old['all_unequal_nonidentity']
 status=dict(new_census_wall_seconds=spent,rows=len(rows),single_core=True,restored_raw_sha=sha(gz),old_raw_sha=old['census_raw_sha'],byte_identical_to_original_gzip=sha(gz)==old['census_raw_sha'],restored_uncompressed_sha=sha(s),source_byte_identical=True,header_byte_identical=True,new_binary_sha=sha(exe.read_bytes()),recovered_original_driver_sha=sha((W/'original-signed-census-driver.py').read_bytes()),original_driver_sha_expected=old['original_census_py_sha'],all_distinct=str(N),unequal_nonidentity=str(asym))
 (W/'census-replay-evidence.json').write_text(json.dumps(status,indent=1)+'\n');print(status,flush=True)
if __name__=='__main__':run()
