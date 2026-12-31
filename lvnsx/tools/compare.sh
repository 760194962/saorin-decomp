#!/bin/sh
# compare.sh <translated exe> <exe from the sources> <game folder> <out folder> <virtual end, ms> <keys file>...
# Runs both programs on the made-up clock (RC_VCLOCK, port/win32.c) with the same keys, all files at the same time,
# and compares every picture, the sound and the messages.  Keys files: lvnsx/tools/keys.py.
A=$1; B=$2; GAME=$3; O=$4; END=$5; shift 5
one() {
    n=$(basename "$1" .txt)
    for v in a b; do
        D="$O/$n-$v"; rm -rf "$D"; mkdir -p "$D/sv"; [ $v = a ] && X=$A || X=$B
        SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy RC_FIXED_TIME=1 RC_MSGLOG=1 RC_VCLOCK=10 RC_VEND=$END RC_VLOG="$D/v.txt" \
            RC_KEYS="$(cat "$1")" timeout "${LIMIT:-110}" "$X" --dir "$GAME" --save "$D/sv" > "$D/log" 2>&1 &
    done
    wait
    r=same
    cmp "$O/$n-a/v.txt" "$O/$n-b/v.txt" || r=DIFFERENT
    cmp "$O/$n-a/log" "$O/$n-b/log" || r=DIFFERENT
    echo "$n: $r, $(grep -c ' fb ' "$O/$n-a/v.txt") pictures, $(grep -c '^\[msg' "$O/$n-a/log") messages, $(grep -c 'back at' "$O/$n-a/log") calls, to $(tail -n 1 "$O/$n-a/v.txt" | cut -d' ' -f1) ms"
}
for k in "$@"; do one "$k" & done
wait
