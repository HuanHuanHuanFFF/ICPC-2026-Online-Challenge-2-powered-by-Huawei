#!/bin/sh
# Usage: sh reproduce.sh [output directory] [optional existing catalogue directory]
set -e
here=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
out="$1"; [ -n "$out" ] || out="reproduction"
mkdir -p "$out"; out=$(cd "$out" && pwd)
inputs="$2"; [ -n "$inputs" ] || inputs="$out/inputs"
[ -n "$CXX" ] || CXX=c++
export PYTHONDONTWRITEBYTECODE=1
python3 "$here/census.py" --fetch --inputs "$inputs" --out "$out"
"$CXX" -std=c++17 -O3 -Wall -Wextra -pedantic "$here/certify.cpp" -o "$out/certify"
(cat "$inputs"/hasse[1-8].txt; gzip -dc "$inputs/hasse9.txt.gz") | "$out/certify" > "$out/completeness.txt"
cmp "$here/completeness.txt" "$out/completeness.txt"
python3 "$here/test_census.py" --inputs "$inputs" --certifier "$out/certify" --deletions "$out"
"$CXX" -std=c++17 -O3 "$here/original/poset-census.cpp" -o "$out/earlier-census"
"$out/earlier-census" --list > "$out/earlier-transcript.txt"
cmp "$out/earlier-transcript.txt" "$here/original/poset-census.txt"
python3 "$here/crosswalk.py" "$out/earlier-transcript.txt" "$out/violations-8.jsonl" > "$out/witness-crosswalk.tsv"
python3 "$here/compare_templates.py" "$out/violations-8.jsonl" > "$out/template-crosswalk.json"
for f in summary.json violations-8.jsonl violations-9.jsonl deletions-9.json witness-crosswalk.tsv template-crosswalk.json; do
  cmp "$here/../data/$f" "$out/$f"
done
python3 "$here/check_templates.py"
python3 "$here/test_cut.py"
python3 "$here/verify-families.py"
echo 'PASS: both enumerations, completeness, all marked witnesses, cut tests and family checks.'
