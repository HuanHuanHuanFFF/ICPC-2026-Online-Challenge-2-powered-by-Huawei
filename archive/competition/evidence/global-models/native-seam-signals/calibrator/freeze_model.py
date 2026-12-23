#!/usr/bin/env python3
"""Commit all models, source, controls, and evaluation before any auxiliary label.
The label/evaluation entry points verify the gate bytes."""
import argparse,hashlib,json,sys
from pathlib import Path
H=Path(__file__).resolve().parent;V=H.parents[2]/'validation/paired-continuations';p=argparse.ArgumentParser();p.add_argument('--tmp',type=Path,required=True);a=p.parse_args();sha=lambda b:hashlib.sha256(b).hexdigest();gate=H/'model-freeze.json';assert not gate.exists()and not (H/'aux-release.json').exists() and not (H/'aux-teacher.json.gz').exists() and not(H/'aux-evaluation.json.gz').exists()
files='FROZEN-DESIGN.md prepare.py regen.py split-commitment.json train-manifest.json build_teacher.py teacher-build.json labels.py train-teacher.json.gz train.py weights.json features.py build_solver.py solver_core.inc native-edge-calibrator.cpp audit_features.py micro-check.json evaluate.py freeze_model.py'.split()
assert json.loads((H/'micro-check.json').read_text())['entry_runs']==420
data={'files':{n:sha((H/n).read_bytes())for n in files},'solver_binary_sha256':sha((a.tmp/'calibrator').read_bytes()),'generator_sha256':sha((V/'generator.py').read_bytes()),'independent_judge_sha256':sha((V/'checker.py').read_bytes()),'base_source_sha256':sha((H.parent/'duplex.cpp').read_bytes()),'release_gate':'model, dictionary, 24 sweeps × top8 per tail and paid raw controls fixed before any auxiliary teacher query'}
gate.write_text(json.dumps(data,sort_keys=True,indent=1)+'\n')
print('MODEL FREEZE',sha(gate.read_bytes()),'sources',len(files),'full_source',data['files']['native-edge-calibrator.cpp'])
