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
run stash-pages 8c-stash-pages 600 --stash --d2s "$out/rich.d2s" --profile "$out/pages-profile"
run stash-pages-reload 8d-stash-pages-reload 300 --stash --profile "$out/pages-profile"
node "$here/make-character.mjs" "$out/sorceress/wasm/Websorc.d2s" "$out/pile.d2s" --act 1 --name Webrich \
    --pile 30 >>"$out/make.log" || exit 1
run loot-filter 8e-loot-filter 300 --loot "$here/8e-loot-filter.filter" --d2s "$out/pile.d2s"
run auto-gold 8f-auto-gold 900 --gold
run no-auto-gold 8g-no-auto-gold 900
run services 9a-services 1800 --d2s "$out/unid.d2s" --profile "$out/services-profile"
run services-reload 9b-services-reload 600 --profile "$out/services-profile"
run items 10-items-skills 600 --d2s "$out/rich.d2s"
node "$here/make-character.mjs" "$out/sorceress/wasm/Websorc.d2s" "$out/ladder.d2s" --act 1 --name Webrich \
    --keys 36 --left 0 \
    --pack crs@0,0+box@2,0+r07@4,0+r10@5,0+r09@6,0+r11@7,0+r23@4,1+r23@5,1+gsv@6,1 >>"$out/make.log" || exit 1
run ladder-items 11a-ladder-items 300 --ladder --d2s "$out/ladder.d2s" --profile "$out/ladder-profile"
run ladder-items-reload 11b-ladder-items-reload 300 --profile "$out/ladder-profile"
run no-ladder-items 11c-no-ladder-items 300 --d2s "$out/ladder.d2s"
node "$here/make-character.mjs" "$out/sorceress/wasm/Websorc.d2s" "$out/hell.d2s" --act 5 --hell --name Webhell \
    --keys 36 --left 0 \
    --pack box@0,0+pk1@2,0+pk2@3,0+pk3@4,0+mbr@5,0+dhn@6,0+bey@7,0 >>"$out/make.log" || exit 1
run pandemonium-keys 12a-pandemonium-keys 300 --pandemonium --d2s "$out/hell.d2s"
run pandemonium-organs 12b-pandemonium-organs 300 --pandemonium --d2s "$out/hell.d2s"
run no-pandemonium 12c-no-pandemonium 300 --d2s "$out/hell.d2s"
node "$here/make-character.mjs" "$out/sorceress/wasm/Websorc.d2s" "$out/charms.d2s" --act 1 --level80 --name Webcharm \
    --keys 36 --left 0 \
    --pack cold@0,0+fire@1,0+lightning@2,0+poison@3,0+physical@4,0+magic@5,0 >>"$out/make.log" || exit 1
run immunity-charms 13a-immunity-charms 300 --charms --d2s "$out/charms.d2s" --profile "$out/charms-profile"
run immunity-charms-reload 13b-immunity-charms-reload 300 --profile "$out/charms-profile"
node "$here/make-character.mjs" "$out/sorceress/wasm/Websorc.d2s" "$out/cold.d2s" --act 3 --hell --level80 --name Webcold \
    --keys 45 --pack cold@0,0 >>"$out/make.log" || exit 1
run immunity-broken 13c-immunity-broken 600 --charms --d2s "$out/cold.d2s"
run immunity-stands 13d-immunity-stands 600 --d2s "$out/cold.d2s"
node "$here/make-character.mjs" "$out/sorceress/wasm/Websorc.d2s" "$out/terror.d2s" --act 1 --hell --baal --level80 \
    --name Webterror --keys 45 >>"$out/make.log" || exit 1
run terror-zones 14a-terror-zones 300 --terror --terror-clock 1798775975 --d2s "$out/terror.d2s"
run no-terror-zones 14b-no-terror-zones 300 --d2s "$out/terror.d2s"
exit $result
