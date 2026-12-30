#!/bin/sh
# tools/lvnsx.sh <LVNSX.EXE, unpatched>: translates it to lvnsx/exe.c
set -e
mkdir -p lvnsx
python3 tools/lvnsx_setup.py "$1" lvnsx
IAT=$(python3 -c "import re;print('-'.join(re.findall(r'IAT_\w+ 0x(\w+)u',open('lvnsx/program.h').read())))")
# where port/lvnsx_save.c comes in: the right-click menu, the wait for a key, the start of a game, a message begins
HOOKS=401db0-404630-40b480-40e7a0
WA_EXE="$1" LIFT_IAT=$IAT LIFT_HOOKS=$HOOKS python3 tools/lift.py lvnsx/exe.c $(cat lvnsx/roots.txt)
rm lvnsx/roots.txt
