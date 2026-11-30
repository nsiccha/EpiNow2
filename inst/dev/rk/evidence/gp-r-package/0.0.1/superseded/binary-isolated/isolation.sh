#!/bin/sh
set -eu
python3 /work/controls.py
strace -f -qq -s 512 -e trace=execve -o /work/package-exec.log /bin/sh /work/install_and_check.sh
