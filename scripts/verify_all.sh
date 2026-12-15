#!/usr/bin/env bash
# Run each group in its own temporary copy. Keep the other results if one fails.
set -u
cd "$(dirname "$0")/.." || exit 1
for tool in make c++ timeout python3; do
	if ! command -v "$tool" >/dev/null 2>&1; then
		echo "Missing tool: $tool" >&2
		exit 1
	fi
done

status=0
run_suite() {
	echo "== $* =="
	if ! "$@"; then
		echo "FAILED: $*" >&2
		status=1
	fi
}

run_suite bash scripts/verify_cpp00_04.sh
run_suite bash scripts/verify_cpp05_09.sh
run_suite python3 scripts/verify_cpp09.py --quick
exit "$status"
