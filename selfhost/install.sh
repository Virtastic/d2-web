#!/usr/bin/env bash
# Installs or updates a self-hosted server from a package (written by selfhost/pack):
#
#   curl -fsSL <address>/install.sh | D2_PACKAGE_URL=<address> bash -s -- /path/to/mpq-folder
#
# It changes nothing outside D2_HOME (~/.local/share/d2-host) and what Docker keeps, installs
# nothing on the system and never asks for root. Everything is in main, called on the last line:
# a download that was cut short runs nothing.
set -euo pipefail

say() { echo "d2-host: $*"; }
die() {
  echo "d2-host: $*" >&2
  exit 1
}

usage() {
  cat >&2 <<'EOF'
Usage: curl -fsSL <address>/install.sh | D2_PACKAGE_URL=<address> bash -s -- /path/to/mpq-folder

  D2_PACKAGE_URL  where the package is (https; http only from this machine). No default.
  D2_HOME         where to install (~/.local/share/d2-host)
  D2_PORT, D2_ACCESS, D2_URL, D2_REALM and the other settings are remembered.

The folder holds your own Diablo II: Lord of Destruction 1.14d .mpq files.
EOF
  exit 2
}

prerequisites() {
  local tool why
  [ "$(uname -s)" = Linux ] || die "this server runs on Linux; this is $(uname -s)."
  [ "$(uname -m)" = x86_64 ] || die "this package is for x86-64; this machine is $(uname -m)."
  for tool in curl tar gzip sha256sum readlink mktemp; do
    command -v "$tool" >/dev/null || die "$tool is not installed: install it with your distribution's packages, then run this again."
  done
  command -v docker >/dev/null || die "Docker is not installed. Get it from your distribution or https://docs.docker.com/engine/install/ , then run this again."
  docker compose version >/dev/null 2>&1 || die "Docker has no Compose plugin. Install the package docker-compose-plugin (docker-compose on some distributions): https://docs.docker.com/compose/install/linux/"
  why="$(docker info 2>&1 >/dev/null)" || die "the Docker daemon cannot be reached: ${why##*$'\n'}
d2-host: start Docker, and see that your user may use it: https://docs.docker.com/engine/install/linux-postinstall/"
}

# A setting as the last successful start remembered it.
saved() {
  [ -f "$home/settings" ] || return 0
  local key value
  while IFS='=' read -r key value; do
    [ "$key" != "$1" ] || printf '%s' "$value"
  done <"$home/settings"
}

# The running containers of one Compose project.
running() { docker ps -q --no-trunc --filter "label=com.docker.compose.project=$1" | sort; }

fetch() {
  curl -fsSL --proto "=$scheme" --proto-redir =https --noproxy localhost,127.0.0.1 -o "$2" "$1" ||
    die "could not download $1. Nothing was installed or changed."
}

# Every variable d2-host remembers, taken out of the environment: what is left is what was saved.
without_settings() {
  env -u D2_DATA -u D2_NAME -u D2_PORT -u D2_BIND -u D2_ASSETS -u D2_ACCESS -u D2_URL -u D2_REALM -u D2_UID -u D2_GID \
    -u D2_NET -u D2_MAX_PER_IP -u D2_TRUSTED_PROXY -u D2_BACKGROUNDS -u D2_GAME_SERVER -u D2_PACKAGE_URL \
    -u D2_ASSETS_AT -u D2_ACCESS_AT -u D2_SAVES -u D2_SAVES_AT -u D2_USER_HEADER "$@"
}

# One question on the terminal with numbered answers, the first taken by Enter. Prints the number.
choice() {
  local question="$1" answer number=1
  shift
  {
    printf '\n%s\n' "$question"
    for answer in "$@"; do
      printf '  %d  %s\n' "$number" "$answer"
      number=$((number + 1))
    done
  } >/dev/tty
  while :; do
    printf 'Your choice [1]: ' >/dev/tty
    read -r answer </dev/tty || answer=
    answer="${answer:-1}"
    if [[ $answer =~ ^[1-9]$ ]] && [ "$answer" -le "$#" ]; then
      printf '%s' "$answer"
      return 0
    fi
    printf 'Type a number from 1 to %d.\n' "$#" >/dev/tty
  done
}

# A first installation asks what the host has not said, where there is a terminal to ask on.
questions() {
  [ ! -e "$home/current" ] && [ ! -f "$home/settings" ] || return 0
  { : </dev/tty; } 2>/dev/null || return 0
  if [ -z "${D2_ASSETS+set}" ]; then
    case "$(choice 'Where do the game files come from?' \
      'This server hosts them: players open the page and play. Whoever gets in can also download your files.' \
      'Players bring their own: each picks the files of their own copy, which stay on their computer.')" in
      1) export D2_ASSETS=hosted ;;
      2) export D2_ASSETS=own ;;
    esac
  fi
  # Reachable from outside, a server that was told nothing lets in only the invited.
  if [ -z "${D2_ACCESS+set}" ] && [ -z "${D2_BIND:-}" ] && [ -z "${D2_TRUSTED_PROXY:-}" ]; then
    case "$(choice 'Who may play here?' \
      'Only this computer, for now' \
      'People I invite, each with a link of their own' \
      'Anyone who has the address')" in
      2) export D2_ACCESS=invited ;;
      3) export D2_ACCESS=open ;;
    esac
  fi
  printf '\nBoth can be changed later, on the server'"'"'s admin page.\n\n' >/dev/tty
}

# On the way out: the download goes, and so does a D2_HOME in which nothing got installed.
tidy() {
  rm -rf "$work"
  [ ! -e "$home/current" ] || return 0
  rm -f "$home/.lock"
  rmdir "$home/versions" "$home" 2>/dev/null || true
}

main() {
  local version='@VERSION@' url folder name installed_name archive want got previous before new volume created=()

  [ $# -le 1 ] || usage
  case "${1:-}" in -h | --help) usage ;; esac
  [[ $version =~ ^[0-9]{8}-[0-9a-f]{8}$ ]] || die "this is the template of install.sh: use the one selfhost/pack wrote."
  prerequisites

  home="${D2_HOME:-${HOME:?HOME is not set: name a folder in D2_HOME}/.local/share/d2-host}"
  url="${D2_PACKAGE_URL:-$(saved D2_PACKAGE_URL)}"
  url="${url%/}"
  [ -n "$url" ] || die "D2_PACKAGE_URL is not set: it is the address the package is downloaded from."
  if [[ $url =~ ^https:// ]]; then
    scheme=https
  elif [[ $url =~ ^http://(localhost|127\.0\.0\.1)(:[0-9]+)?(/.*)?$ ]]; then
    scheme=http
  else
    die "D2_PACKAGE_URL must begin with https:// (plain http only for localhost and 127.0.0.1): $url"
  fi

  folder="${1:-$(saved D2_DATA)}"
  if [ -z "$folder" ]; then
    # The script itself may be coming in on stdin, so the answer is read from the terminal.
    { : </dev/tty; } 2>/dev/null || usage
    printf 'Folder with your Diablo II .mpq files: ' >/dev/tty
    read -r folder </dev/tty || usage
    [ -n "$folder" ] || usage
    # shellcheck disable=SC2088  # a tilde typed at the prompt
    case "$folder" in '~/'*) folder="$HOME/${folder#??}" ;; esac
  fi
  [ -d "$folder" ] || die "$folder is not a folder."
  folder="$(cd "$folder" && pwd)"
  [ "$(id -u)" != 0 ] || [ -n "${D2_UID:-$(saved D2_UID)}" ] || die "do not run the server as root: run this as your own user, or set D2_UID and D2_GID."

  installed_name="$(saved D2_NAME)"
  installed_name="${installed_name:-d2-selfhost}"
  name="${D2_NAME:-$installed_name}"
  previous="$(readlink "$home/current" 2>/dev/null || true)"
  previous="${previous#versions/}"
  if [ -n "$previous" ]; then
    [ "$name" = "$installed_name" ] || die "the server installed in $home is named $installed_name, not $name: give another D2_HOME for a second one."
  else
    [ -z "$(running "$name")" ] || die "a server named $name is already running and was not installed here: stop it, or give another D2_NAME."
  fi
  questions

  mkdir -p "$home/versions"
  home="$(cd "$home" && pwd)"
  if command -v flock >/dev/null; then
    exec 9>"$home/.lock"
    flock -n 9 || die "another installation is running in $home."
  fi
  work="$(mktemp -d "$home/.download.XXXXXX")"
  trap tidy EXIT

  archive="d2-host-$version.tar.gz"
  say "downloading $url/$archive"
  fetch "$url/$archive.sha256" "$work/sum"
  fetch "$url/$archive" "$work/$archive"
  read -r want _ <"$work/sum" || true
  got="$(sha256sum "$work/$archive")"
  got="${got%% *}"
  [ "$want" = "$got" ] || die "the package does not match its SHA-256 ($url/$archive): it is damaged, cut short or altered. Nothing was unpacked."

  new="$home/versions/$version"
  if [ ! -d "$new" ]; then
    mkdir "$work/unpacked"
    tar -C "$work/unpacked" --no-same-owner -xzpf "$work/$archive"
    [ "$(cat "$work/unpacked/d2-host-$version/VERSION")" = "$version" ] || die "the package is not version $version."
    mv "$work/unpacked/d2-host-$version" "$new"
  fi

  before="$(running "$name")"
  # The volumes this run would make: a failed first installation takes them away again. One that
  # is already there holds somebody's accounts and stays.
  for volume in "${name}_accounts" "${name}_access"; do
    docker volume inspect "$volume" >/dev/null 2>&1 || created+=("$volume")
  done
  if D2_PACKAGE_URL="$url" bash "$new/selfhost/d2-host" "$folder" </dev/null 9>&-; then
    ln -sfn "versions/$version" "$home/current"
    ln -sfn current/selfhost/d2-host "$home/d2-host"
    local old
    for old in "$home"/versions/*; do
      [ "$old" != "$new" ] || continue
      docker image rm "$name:${old##*/}" "$name-realm:${old##*/}" >/dev/null 2>&1 || true
      rm -rf "$old"
    done
    say "installed version $version. Commands: $home/d2-host status | logs | stop | start | admin | invite <name> | update | uninstall"
    return 0
  fi

  # It failed. Put back what ran before, and leave nothing of the new version.
  echo "d2-host: version $version did not start (the reason is above)." >&2
  if [ -n "$before" ] && [ "$(running "$name")" != "$before" ]; then
    echo "d2-host: starting version $previous again" >&2
    without_settings bash "$home/versions/$previous/selfhost/d2-host" start </dev/null 9>&- ||
      echo "d2-host: it did not start either: see $home/d2-host logs" >&2
  elif [ -z "$before" ]; then
    D2_PACKAGE_URL="$url" bash "$new/selfhost/d2-host" stop </dev/null 9>&- >/dev/null 2>&1 || true
  fi
  if [ "$version" != "$previous" ]; then
    docker image rm "$name:$version" "$name-realm:$version" >/dev/null 2>&1 || true
    rm -rf "$new"
  fi
  if [ -z "$previous" ]; then
    for volume in "${created[@]}"; do
      docker volume rm "$volume" >/dev/null 2>&1 || true
    done
    die "nothing was installed."
  elif [ -n "$before" ]; then
    die "the update failed: version $previous is running as before."
  else
    die "the update failed: version $previous stays installed (it was not running)."
  fi
}

{ main "$@"; }
