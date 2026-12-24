#!/bin/sh
# Written by hand. Headless browsers, one for each named script, against a running self-host
# server (selfhost/d2-host).
#
#   OpenD2/Server/realm/test/web.sh <url> <out folder> <secs> [<script name>...]
#
# The scripts are alice and bob unless named: on a new accounts volume they make their accounts
# and meet in a game. "again second" afterwards: a wrong password, alice back to her character,
# and a second logon of alice while she is on. Frames and logs land in <out>/<name>/wasm, the
# reports in <out>/<name>.json. MPQ: a folder with the 1.14d archives, which web/drive.mjs asks
# for even with a server of its own to drive.
set -u
root=$(cd "$(dirname "$0")/../../../.." && pwd)
url=$1
mkdir -p "$2"
out=$(cd "$2" && pwd)
secs=$3
shift 3
[ $# -gt 0 ] || set -- alice bob
pids=
began=$(date +%s)
for name in "$@"; do
    # What follows the connect runs 30 s later than a script says (a page reads its archives as it
    # goes, slowly on a busy machine), and "quit" is left out so the last frame can be checked. A
    # script runs by the clock: a pass here says the page had no error, and the pictures (or the
    # realm's log) say how far it got.
    # A script that makes an account (the click that agrees to the terms) is then asked for an
    # e-mail address: "don't register", "continue", and what follows waits that much longer.
    awk '$2 == "quit" { next } $1 >= 13000 { $1 += 30000 + late } { print }
         $2 == "click" && $3 == 590 && $4 == 496 { print $1 + 5000, "click 401 555"; print $1 + 7000, "click 479 395"; late = 8000 }' \
        "$root/OpenD2/Server/realm/test/$name.txt" >"$out/$name.txt"
    node "$root/web/drive.mjs" --mpq "${MPQ:-$root/../../../retail/D2/1.14d/data}" --url "$url" --script "$out/$name.txt" \
        --out "$out/$name" --build wasm --secs "$secs" --tail 40 >"$out/$name.json" 2>&1 &
    pids="$pids $!"
done
status=0
for pid in $pids; do
    wait "$pid" || status=1
done
# A script runs by the clock whether or not the menus kept up, so a browser that stalled still
# ran every step. What the realm saw is the proof: each "# expect: <regex>" line of a script
# must be in its log since this run began.
log=$(docker logs --since "$began" "${D2_STACK:-d2-selfhost}-realm-1" 2>&1) || status=1
for name in "$@"; do
    expected=$(sed -n 's/^# expect: //p' "$root/OpenD2/Server/realm/test/$name.txt")
    [ -n "$expected" ] || { echo "$name: the script expects nothing"; status=1; }
    while read -r pattern; do
        [ -z "$pattern" ] || printf '%s\n' "$log" | grep -Eq -- "$pattern" || { echo "$name: the realm never said: $pattern"; status=1; }
    done <<EOF
$expected
EOF
done
[ $status = 0 ] && echo PASS || echo FAIL
exit $status
