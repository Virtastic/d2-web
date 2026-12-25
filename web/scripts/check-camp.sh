#!/bin/sh
# Everything a player does with items in the Act 1 camp, one script after another.
#   web/scripts/check-camp.sh <mpq folder> <out folder> [more arguments for the game, as -software]
# Ends with one line per run: "<name> pass|FAIL".
# D2_BROWSER=firefox runs them in Firefox (drive.mjs --browser).
# D2_VIEW=1280x720 runs them in the wide view that fits a window of that size.
set -u
mpq=$1
out=$2
more=${3:-}
here=$(dirname "$0")
rm -rf "$out"
mkdir -p "$out"
result=0

# run <name> <script> <secs> [drive arguments]
run() {
    name=$1 script=$2 secs=$3
    shift 3
    # D2_RUN_WRAPPER goes before each run, as "flock <file>" where the GPU is shared.
    if ${D2_RUN_WRAPPER:-} node "$here/../drive.mjs" --mpq "$mpq" --script "$here/$script.txt" --out "$out/$name" --build wasm \
        --browser "${D2_BROWSER:-chromium}" --secs "$secs" --args "-seed 1234 $more" \
        ${D2_VIEW:+--wide fit --view "$D2_VIEW"} "$@" >"$out/$name.json"; then
        echo "$name pass"
    else
        echo "$name FAIL"
        result=1
    fi
}

run sorceress 0-sorceress 200 --keep-saves
node "$here/make-character.mjs" "$out/sorceress/wasm/Websorc.d2s" "$out/rich.d2s" --act 1 --name Webrich \
    --gold 300000 --keys 36 --left 0 >"$out/make.log" || exit 1
# With an unidentified item in her pack, and weak: a blow wears a weapon one time in twenty-five, so a
# script that waits for wear needs many blows, not a kill with each.
node "$here/make-character.mjs" "$out/sorceress/wasm/Websorc.d2s" "$out/unid.d2s" --act 1 --name Webrich \
    --gold 300000 --keys 36 --left 0 --unid --str 10 >>"$out/make.log" || exit 1
run shop 7-shop 600 --d2s "$out/rich.d2s"
run poor 7b-poor 300
run stash 8a-stash 600 --d2s "$out/rich.d2s" --profile "$out/stash-profile"
run stash-reload 8b-stash-reload 300 --profile "$out/stash-profile"
run services 9a-services 1800 --d2s "$out/unid.d2s" --profile "$out/services-profile"
run services-reload 9b-services-reload 600 --profile "$out/services-profile"
run items 10-items-skills 600 --d2s "$out/rich.d2s"
exit $result
