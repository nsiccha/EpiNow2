#!/usr/bin/env bash
# Open the assembled page (build_page.sh) with ?report=<browser>&autofit=1 in
# headless Chrome (Chrome for Testing's headless shell), headless Firefox and
# WebKitGTK's MiniBrowser under Xvfb, one at a time. Each page evaluates all
# 12 initial draws, checks the worker and fixed-state online_step call 1, runs
# the full 4-chain evidence-ended browser fit, and posts its JSON summary to
# ../evidence/wasm/serve.py, which writes OUT_DIR/<browser>-*.txt.
#
# Usage: run_page_check.sh SITE_DIR OUT_DIR [QUERY_EXTRA]
#   QUERY_EXTRA defaults to '&autofit=1' (pass '' to skip the full fit).
set -uo pipefail
SITE=$1 O=$2 EXTRA=${3-&autofit=1}
HERE=$(cd "$(dirname "$0")" && pwd)
SERVE="$HERE/../evidence/wasm/serve.py"
mkdir -p "$O"
PROFILES=$(mktemp -d "$O/profiles.XXXX")
free_port() {
  python3 -c 'import socket; s = socket.socket(); s.bind(("127.0.0.1", 0)); print(s.getsockname()[1])'
}
run() {
  local tag=$1; shift
  local port
  port=$(free_port)
  python3 "$SERVE" "$SITE" "$O" "$port" "$tag" 600 &
  local server=$!
  sleep 1
  setsid bash -c 'echo $$ > "$0"; exec "$@"' "$PROFILES/$tag.pgid" "$@" \
    "http://127.0.0.1:$port/index.html?report=$tag$EXTRA" > "$O/$tag-browser.log" 2>&1 &
  wait $server
  echo "$tag: server exit $?"
  local group
  group=$(cat "$PROFILES/$tag.pgid")
  builtin kill -s TERM -- "-$group" 2>/dev/null
  sleep 3
  builtin kill -s KILL -- "-$group" 2>/dev/null
  sleep 1
  echo "$tag: processes left in group $group: $(ps -eo pgid= | awk -v g="$group" '$1 == g' | wc -l)"
}
run chrome /home/niko/.local/bin/google-chrome --no-sandbox --user-data-dir="$PROFILES/chrome"
mkdir -p "$PROFILES/firefox"
run firefox /snap/bin/firefox --headless --no-remote --profile "$PROFILES/firefox"
GDK_DEBUG=no-portals GTK_USE_PORTAL=0 WEBKIT_DISABLE_SANDBOX_THIS_IS_DANGEROUS=1 \
  run webkit dbus-run-session -- xvfb-run -a /usr/lib/x86_64-linux-gnu/webkitgtk-6.0/MiniBrowser
rm -rf "$PROFILES"
