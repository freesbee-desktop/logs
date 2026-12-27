#!/bin/sh
# Smoke test: verify security notice, --version, and run freesbee-logs
# offscreen in --demo modes (system dark/light, important, restricted auth,
# and pt_BR), failing on QML errors or missing screenshots.
#
#   sh tools/ci/smoke.sh <build-dir> <screenshot-dir>
set -eu

build=${1:-build}
shots=${2:-shots}
bin="$build/freesbee-logs"

if [ ! -x "$bin" ]; then
    echo "FAIL: freesbee-logs executable not found in $build"
    exit 1
fi

export QT_QPA_PLATFORM=offscreen
tmp_runtime=""
if [ -z "${XDG_RUNTIME_DIR:-}" ]; then
    tmp_runtime=$(mktemp -d)
    XDG_RUNTIME_DIR="$tmp_runtime"
    export XDG_RUNTIME_DIR
    chmod 700 "$XDG_RUNTIME_DIR"
    trap 'rm -rf "$tmp_runtime"' EXIT
fi

errors='\.qml:[0-9]+|ReferenceError|TypeError|Binding loop|Cannot assign|is not a type|failed to load|module .* is not installed'
failed=0

for doc in README.md SECURITY.md; do
    if grep -q 'security@freesbee.dev' "$doc"; then
        echo "ok   security notice ($doc)"
    else
        echo "FAIL $doc: no security notice"
        failed=1
    fi
done

version_out=$(timeout 15 "$bin" --version 2>&1 || true)
case "$version_out" in
    freesbee-logs\ *) echo "ok   version ($version_out)" ;;
    *) echo "FAIL version: unexpected output: $version_out"; failed=1 ;;
esac

run_gui() {
    name=$1; shift
    dir="$shots/$name"
    mkdir -p "$dir"
    log="$dir/output.log"
    if ! FREESBEE_SCREENSHOT="$dir" timeout 60 "$@" >"$log" 2>&1; then
        echo "FAIL $name: exited with an error"; cat "$log"; failed=1; return
    fi
    if grep -Eq "$errors" "$log"; then
        echo "FAIL $name: QML errors"; grep -E "$errors" "$log"; failed=1; return
    fi
    if ! ls "$dir"/*.png >/dev/null 2>&1; then
        echo "FAIL $name: no screenshot"; cat "$log"; failed=1; return
    fi
    echo "ok   $name"
}

run_gui demo-system-dark     "$bin" --demo --dark --category system
run_gui demo-system-light    "$bin" --demo --category system
run_gui demo-important-dark  "$bin" --demo --dark --category important
run_gui demo-restricted-dark "$bin" --demo-restricted --dark --category auth

if [ -f "$build/translations/freesbee-logs_pt_BR.qm" ]; then
    run_gui pt_BR-demo-dark env LANG=pt_BR.UTF-8 LC_ALL=pt_BR.UTF-8 "$bin" --demo --dark --category system
fi

exit $failed
