#!/bin/bash
set -eu
cd "$(dirname "$0")"
r="$PWD"
export PATH="$r/bin:$PATH"
lane="$1"; effort="$2"; duration="$3"; log="$4"; reviewer="$5"
cd "$r/work/$lane"
[ "$(command -v codex)" = "$r/bin/codex" ]
codex --version
[ ! -e "$r/$log.ndjson" ]
exec hmz exec -f "$r/flows/rlar" -a actor=codex/gpt-6.3-astra:"$effort" -a reviewer=codex/gpt-6.3-astra:"$reviewer" -p budget.duration="$duration" -p budget.graceful=false --backup none --json "$(cat TASK.md)" > "$r/$log.ndjson" 2> "$r/$log.err"

