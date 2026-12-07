#!/usr/bin/env bash
# Run browser.html in headless Chrome (Chrome for Testing's headless shell),
# headless Firefox and WebKitGTK's MiniBrowser (under Xvfb), one at a time.
# Each browser runs in its own session; its process group is stopped once its
# results are in, and the script checks that nothing of it is left.
# Usage: run_browsers.sh BUILD_DIR OUT_DIR
set -uo pipefail
B=$1 O=$2
HERE=$(cd "$(dirname "$0")" && pwd)
cp "$HERE/browser.html" "$HERE/core.mjs" "$B/"
PROFILES=$(mktemp -d "$O/profiles.XXXX")
port=18431
run() {
  local tag=$1; shift
  python3 "$HERE/serve.py" "$B" "$O" $port "$tag" 600 &
  local server=$!
  sleep 1
  # setsid forks when its caller leads a group, so record the new group's id
  # from inside the session rather than from $!.
  setsid bash -c 'echo $$ > "$0"; exec "$@"' "$PROFILES/$tag.pgid" "$@" \
    "http://127.0.0.1:$port/browser.html?tag=$tag" > "$O/$tag-browser.log" 2>&1 &
  wait $server
  echo "$tag: server exit $?"
  local group
  group=$(cat "$PROFILES/$tag.pgid")
  builtin kill -s TERM -- "-$group" 2>/dev/null
  sleep 3
  builtin kill -s KILL -- "-$group" 2>/dev/null
  sleep 1
  echo "$tag: processes left in group $group: $(ps -eo pgid= | awk -v g="$group" '$1 == g' | wc -l)"
  port=$((port + 1))
}
run chrome /home/niko/.local/bin/google-chrome --no-sandbox --user-data-dir="$PROFILES/chrome"
mkdir -p "$PROFILES/firefox"
run firefox /snap/bin/firefox --headless --no-remote --profile "$PROFILES/firefox"
GDK_DEBUG=no-portals GTK_USE_PORTAL=0 WEBKIT_DISABLE_SANDBOX_THIS_IS_DANGEROUS=1 \
  run webkit dbus-run-session -- xvfb-run -a /usr/lib/x86_64-linux-gnu/webkitgtk-6.0/MiniBrowser
rm -rf "$PROFILES"
