#!/bin/sh
set -eu
python3 /tmp/work/controls.py
strace -f -qq -s 512 -e trace=execve -o /tmp/work/package-exec.log /bin/sh /tmp/work/install_and_check.sh
