#!/bin/sh
# Clients join testrealm's game, scripted and headless, in a network of their own (loopback
# only), so that nothing else on the machine can reach the server or be reached.
#
#   web/netplay.sh <mode> <out folder> [<mpq folder>]
#     web       a browser (build-wasm) joins it through web/bridge.mjs
#     two       two browsers, a barbarian and a sorceress, in the one game at once
#
# Needs: ninja -C build-server testrealm (the server), and the wasm d2_modern.
# Frames land under <out folder>.
set -eu
if [ -z "${D2_NETPLAY_NS:-}" ]; then
    # As this user, not root: Chromium will not run as root.
    exec env D2_NETPLAY_NS=1 unshare --user --map-current-user --keep-caps --net "$0" "$@"
fi
ip link set lo up

mode=$1
mkdir -p "$2"
out=$(cd "$2" && pwd)
root=$(cd "$(dirname "$0")/.." && pwd)
mpq=${3:-$root/../../../retail/D2/1.14d/data}
cd "$root"

# The characters the server holds: each made once in the browser, single player.
# make_character <name> <its class's x> <y> on the class screen.
make_character() {
    [ -f "$out/$1.d2s" ] && return 0
    mkdir -p "$out/create-$1"
    sed -e "s/402 250/$2 $3/" -e "s/Webbarb/$1/" web/netplay/create.txt >"$out/create-$1/script.in"
    node web/drive.mjs --mpq "$mpq" --script "$out/create-$1/script.in" --out "$out/create-$1" \
        --saves --secs 60 >"$out/create-$1.json"
    cp "$out/create-$1/wasm/$1.d2s" "$out/$1.d2s"
}

# browser <run> <name> <class x> <y> <walk ms> <again ms> <walk x> <walk y>
browser() {
    mkdir -p "$out/$1"
    sed -e "s/CLASSX CLASSY/$3 $4/" -e "s/NAME/$2/" -e "s/^WALK1/$5/" -e "s/^WALK2/$6/" -e "s/WALKTO/$7 $8/" web/netplay/join-web.txt >"$out/$1/script.in"
    node web/drive.mjs --mpq "$mpq" --script "$out/$1/script.in" --out "$out/$1" \
        --game 127.0.0.1:4000 --secs 124 --tail 40 >"$out/$1.json" || {
        echo "netplay: the $1 browser failed, see $out/$1.json"
        return 1
    }
}

make_character Webbarb 402 250
[ "$mode" != two ] || make_character Websorc 626 300

rm -rf "$out/chars"
mkdir -p "$out/chars"
cp "$out/Webbarb.d2s" "$out/chars/"
[ "$mode" != two ] || cp "$out/Websorc.d2s" "$out/chars/"
# The server writes default.key beside the archives: it gets a folder of links, not theirs.
mkdir -p "$out/data"
for f in "$mpq"/*.mpq "$mpq"/*.MPQ; do [ ! -e "$f" ] || ln -sf "$(realpath "$f")" "$out/data/"; done
# A browser reaches its join about a minute after it starts: the game is made later then.
after=30
D2_MPQ_DIR="$out/data" build-server/testrealm "$out/chars" -after $after \
    >"$out/server.log" 2>&1 &
server=$!
trap 'kill $server 2>/dev/null || true' EXIT
sleep 4

case $mode in
web)
    browser web Webbarb 402 250 86000 89000 150 200
    names=Webbarb
    ;;
two)
    # The sorceress walks after the barbarian has, towards him, so each screen holds both.
    browser one Webbarb 402 250 86000 89000 150 200 &
    first=$!
    browser two Websorc 626 300 101000 104000 200 300
    wait $first
    names="Webbarb Websorc"
    ;;
*)
    echo "netplay: unknown mode $mode" >&2
    exit 2
    ;;
esac

grep -v alive "$out/server.log" | grep -E "testrealm: (join|load|enter|save|leave|game)|HALT"
for name in $names; do
    # In the game, and before anyone left it.
    sed '/testrealm: leave/q' "$out/server.log" | grep -q "testrealm: enter $name " || {
        echo "FAIL $mode: $name was not in the game with the others"
        exit 1
    }
done
echo "PASS $mode: the server had $names in its game"
