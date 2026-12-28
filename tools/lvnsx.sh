#!/bin/sh
# tools/lvnsx.sh <LVNSX.EXE, unpatched>: translates it to lvnsx/exe.c
set -e
mkdir -p lvnsx
python3 tools/lvnsx_setup.py "$1" lvnsx
IAT=$(python3 -c "import re;print('-'.join(re.findall(r'IAT_\w+ 0x(\w+)u',open('lvnsx/program.h').read())))")
WA_EXE="$1" LIFT_IAT=$IAT python3 tools/lift.py lvnsx/exe.c $(cat lvnsx/roots.txt)
rm lvnsx/roots.txt
