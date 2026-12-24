#!/bin/sh
# Saves a character, reloads the page, loads it, and compares what the game says before and after.
#   web/scripts/check-reload.sh <mpq folder> <out folder> [more arguments for the game, as -software]
# D2_BROWSER=firefox runs it in Firefox (drive.mjs --browser).
# D2_VIEW=1280x720 runs it in the wide view that fits a window of that size.
set -eu
mpq=$1
out=$2
more=${3:-}
here=$(dirname "$0")
rm -rf "$out"
mkdir -p "$out"
for step in 5a-save 5b-reload; do
    node "$here/../drive.mjs" --mpq "$mpq" --script "$here/$step.txt" --out "$out/$step" --build wasm \
        --browser "${D2_BROWSER:-chromium}" --secs 900 --args "-seed 1234 $more" --profile "$out/profile" \
        ${D2_VIEW:+--wide fit --view "$D2_VIEW"} >"$out/$step.json"
done
# What a save keeps: not life, position or unit ids.
what() {
    grep -E '^script: (STATE (saved|loaded)|ITEM)' "$out/$1/wasm/log.txt" |
        sed -E 's/STATE (saved|loaded).*( level=[0-9]+ exp=[0-9]+ statpts=[0-9]+ skillpts=[0-9]+ str=[0-9]+ dex=[0-9]+ vit=[0-9]+ ene=[0-9]+ gold=[0-9]+ inv=[0-9]+ belt=[0-9]+ body=[0-9]+)/STATE\2/; s/ guid=[0-9]+//' |
        sort
}
what 5a-save >"$out/saved.txt"
what 5b-reload >"$out/loaded.txt"
cat "$out/loaded.txt"
diff "$out/saved.txt" "$out/loaded.txt" && echo "reload: the same"
