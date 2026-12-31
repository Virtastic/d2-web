#!/usr/bin/env bash
# Installs or updates a self-hosted server from a package (written by selfhost/pack):
#
#   curl -fsSL <address>/install.sh | bash
#
# It changes nothing outside D2_HOME (~/.local/share/d2-host) and what Docker keeps. Where Docker
# is missing it offers to set it up, and only that asks for root. Everything is in main, called on
# the last line: a download that was cut short runs nothing.
set -euo pipefail

say() { echo "d2-host: $*"; }
die() {
  echo "d2-host: $*" >&2
  exit 1
}

usage() {
  cat >&2 <<'EOF'
Usage: curl -fsSL <address>/install.sh | bash
       curl -fsSL <address>/install.sh | bash -s -- /path/to/mpq-folder

Without a folder the game files are added on the server's admin page. A folder of your own .mpq
files (Diablo II: Lord of Destruction 1.14d) is only read.

  D2_PACKAGE_URL  where the package is, if not where this script came from
  D2_HOME         where to install (~/.local/share/d2-host)
  D2_URL, D2_HTTPS, D2_PORT, D2_ACCESS, D2_REALM and the other settings are remembered.
EOF
  exit 2
}

# Whether this runs inside the server's own keeper container, as an update from the admin page does.
inside() { [ -f /.dockerenv ] && [ -f /app/job.mjs ]; }

# A terminal to ask on. The script itself may be coming in on stdin.
terminal() { { : </dev/tty; } 2>/dev/null; }

prerequisites() {
  local tool
  [ "$(uname -s)" = Linux ] || die "this server runs on Linux; this is $(uname -s)."
  [ "$(uname -m)" = x86_64 ] || die "this package is for x86-64; this machine is $(uname -m)."
  for tool in curl tar gzip sha256sum readlink mktemp awk; do
    command -v "$tool" >/dev/null || die "$tool is not installed: install it with your distribution's packages, then run this again."
  done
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
    -u D2_ASSETS_AT -u D2_ACCESS_AT -u D2_SAVES -u D2_SAVES_AT -u D2_USER_HEADER -u D2_KEEPER -u D2_HTTPS -u D2_HTTP3 \
    -u D2_ACME_CA -u D2_ACME_ROOT -u D2_DOCKER_SOCK -u D2_STASH -u D2_AUTO_GOLD \
    -u D2_LADDER_ITEMS -u D2_PANDEMONIUM -u D2_IMMUNITY_CHARMS -u D2_TERROR_ZONES "$@"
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

# The name in an address Caddy can get a certificate for: https, a name with a dot, no port.
https_name() {
  local name
  [[ $1 =~ ^https://([A-Za-z0-9-]+(\.[A-Za-z0-9-]+)+)(:443)?/?$ ]] || return 1
  name="${BASH_REMATCH[1],,}"
  [[ ${name##*.} =~ [a-z] ]] && printf '%s' "$name"
}

# The one question of a first installation.
question() {
  local answer url
  [ -z "${D2_ASKED:-}${D2_URL+set}${D2_HTTPS+set}${D2_BIND:-}${D2_TRUSTED_PROXY:-}" ] || return 0
  terminal || return 0
  printf '\n%s\n%s\n' 'Under which web address should others reach this server? A name that points at this machine,' \
    'such as play.example.com; HTTPS is then set up by itself.' >/dev/tty
  while :; do
    printf 'Web address, or Enter for this computer only: ' >/dev/tty
    read -r answer </dev/tty || answer=
    answer="${answer//[[:space:]]/}"
    export D2_ASKED=1
    [ -n "$answer" ] || return 0
    [[ $answer == *://* ]] || answer="https://$answer"
    if url="$(https_name "${answer%/}")"; then
      export D2_URL="https://$url/"
      return 0
    fi
    echo 'A name with a dot, without http, a port or a path: a certificate is not given to a number.' >/dev/tty
  done
}

# Whether something listens on this port of this machine.
listening() {
  cat /proc/net/tcp /proc/net/tcp6 2>/dev/null |
    awk -v end="$(printf ':%04X' "$1")" '$4 == "0A" && substr($2, length($2) - 4) == end { found = 1 } END { exit !found }'
}

own_addresses() {
  if command -v ip >/dev/null; then
    ip -o addr show | awk '{ sub("/.*", "", $4); print $4 }'
  else
    hostname -I | tr ' ' '\n'
  fi
}

# Before anything is changed: whether a certificate can be had for this name. No outside service
# is asked: the name is looked up and compared with this machine's own addresses.
https_check() {
  local name="$1" asked="$2" port busy='' there here foreign='' problem address answer
  for port in 80 443; do
    ! listening "$port" || busy+="${busy:+ and }$port"
  done
  there="$(getent ahosts "$name" | awk '{ print $1 }' | sort -u || true)"
  here="$(own_addresses)"
  for address in $there; do
    [[ $address == 127.* || $address == ::1 ]] || grep -qxF "$address" <<<"$here" || foreign+="${foreign:+, }$address"
  done

  if [ -n "$busy" ]; then
    problem="port $busy of this machine is in use, and HTTPS needs 80 and 443.
  Stop what uses it (ss -ltnp shows it) and run this again. If that is a web server or proxy of your
  own, keep it and give D2_HTTPS=off and D2_TRUSTED_PROXY (the guide says how)."
  elif [ -z "$there" ]; then
    problem="$name does not resolve. Where its domain is managed, add an A record (and AAAA, if you use
  IPv6) with this machine's public address, wait a few minutes, and run this again."
  elif [ -n "$foreign" ]; then
    problem="$name points to $foreign, which is no address of this machine. If that is not this machine,
  change the name's record, wait, and run this again."
  else
    return 0
  fi

  if ! terminal; then
    # A router or a provider may hand a public address on: who said D2_HTTPS=on knows.
    if [ -z "$busy" ] && [ -n "$there" ] && [ "$asked" = on ]; then
      say "note: $problem" >&2
      return 0
    fi
    die "HTTPS cannot be set up: $problem
  D2_HTTPS=off installs without it. Nothing was installed or changed."
  fi
  printf '\nd2-host: HTTPS cannot be set up: %s\n' "$problem" >/dev/tty
  if [ -z "$busy" ] && [ -n "$there" ]; then
    answer="$(choice 'What now?' 'Go on without HTTPS, for this computer only' \
      'Go on with HTTPS: a router or my provider hands that address on to this machine' 'Stop')"
  else
    answer="$(choice 'What now?' 'Go on without HTTPS, for this computer only' 'Stop')"
    [ "$answer" = 1 ] || answer=3
  fi
  case "$answer" in
    1) export D2_HTTPS=off D2_URL= ;;
    2) ;;
    *) die "nothing was installed or changed." ;;
  esac
}

# What keeps Docker from being used: nothing, missing, compose, permission or stopped.
docker_problem() {
  local why
  command -v docker >/dev/null || { echo missing; return 0; }
  docker compose version >/dev/null 2>&1 || { echo compose; return 0; }
  why="$(docker info 2>&1 >/dev/null)" && return 0
  case "$why" in *'permission denied'*) echo permission ;; *) echo stopped ;; esac
}

in_docker_group() { id -nG "$1" | tr ' ' '\n' | grep -qx docker; }

as_root() {
  if [ "$(id -u)" = 0 ]; then
    "$@" </dev/null
  else
    sudo "$@" </dev/null
  fi
}

# Goes on in a shell that has the group docker, without logging out. The script came in on stdin
# and cannot be run again from there, so what it holds is written to a file.
resume() {
  local file
  [ -z "${D2_IN_SG:-}" ] && command -v sg >/dev/null ||
    die "you are in the group docker now: log out and in again, then run the same line."
  file="$(mktemp)"
  {
    declare -f
    echo 'set -euo pipefail'
    printf 'rm -f %q\nmain' "$file"
    [ $# -eq 0 ] || printf ' %q' "$@"
    echo
  } >"$file"
  D2_IN_SG=1 exec sg docker -c "bash $(printf '%q' "$file")"
}

# Docker, set up or repaired where the host types yes. Takes main's arguments, for resume.
need_docker() {
  local problem user answer what plan=() step number=1 script manual
  problem="$(docker_problem)"
  [ -n "$problem" ] || return 0
  user="$(id -un)"
  # Added to the group already, in a shell from before.
  if [ "$problem" = permission ] && in_docker_group "$user"; then resume "$@"; fi

  case "$problem" in
    missing) what="Docker is not installed." manual='https://docs.docker.com/engine/install/' ;;
    compose) what="Docker has no Compose plugin." manual='https://docs.docker.com/compose/install/linux/' ;;
    stopped) what="the Docker daemon does not answer." manual='sudo systemctl enable --now docker' ;;
    permission) what="your user may not use Docker." manual="sudo usermod -aG docker $user, then log out and in" ;;
  esac
  case "$problem" in
    missing | compose)
      plan+=("download https://get.docker.com and run it as root: Docker's own script, which adds Docker's
     package source for this distribution and installs Docker with its Compose plugin")
      [ "$problem" = missing ] || plan+=("(Docker is here already: those packages may replace your distribution's. To keep yours,
     answer no and install its Compose plugin.)")
      plan+=("start Docker, now and with the machine")
      ;;
    stopped) plan+=("start Docker, now and with the machine (systemctl enable --now docker)") ;;
  esac
  if [ "$(id -u)" != 0 ] && [ "$problem" != stopped ] && ! in_docker_group "$user"; then
    plan+=("add $user to the group docker. Whoever is in that group can do anything on this machine:
     it is the same as being root.")
  fi

  terminal || die "$what Nothing was installed or changed. To do it yourself: $manual"
  [ "$(id -u)" = 0 ] || command -v sudo >/dev/null ||
    die "$what Setting it up needs root, and sudo is not installed. As root: $manual"
  {
    printf '\nd2-host: %s\nThis installer can see to it. With your yes it will, as root%s:\n' "$what" \
      "$([ "$(id -u)" = 0 ] || printf ' (sudo may ask for your password)')"
    for step in "${plan[@]}"; do
      if [[ $step == '('* ]]; then
        printf '     %s\n' "$step"
      else
        printf '  %d. %s\n' "$number" "$step"
        number=$((number + 1))
      fi
    done
    printf 'Type yes to go ahead: '
  } >/dev/tty
  read -r answer </dev/tty || answer=
  [ "$answer" = yes ] || die "nothing was installed or changed. To do it yourself: $manual"

  case "$problem" in
    missing | compose)
      script="$(mktemp)"
      curl -fsSL --proto '=https' --proto-redir =https -o "$script" https://get.docker.com ||
        die "could not download https://get.docker.com. Nothing was installed or changed."
      as_root sh "$script" || die "Docker's script failed (above). See $manual"
      rm -f "$script"
      ;;
  esac
  if [ "$problem" != permission ] && command -v systemctl >/dev/null; then
    as_root systemctl enable --now docker || say "systemctl could not start Docker." >&2
  fi
  if [ "$(id -u)" != 0 ] && [ "$problem" != stopped ] && ! in_docker_group "$user"; then
    as_root groupadd -f docker
    as_root usermod -aG docker "$user"
  fi
  problem="$(docker_problem)"
  if [ "$problem" = permission ] && in_docker_group "$user"; then resume "$@"; fi
  [ -z "$problem" ] || die "Docker still cannot be used ($problem). See $manual , then run this again."
}

# The end of a first installation: the way to the admin page.
box() {
  local link="$1" url="$2" port="$3" rule
  rule="$(printf '%72s' '' | tr ' ' '-')"
  echo
  echo "$rule"
  if [ -n "$link" ]; then
    echo "Open this to set up your server. Whoever has the link can change it:"
    echo "  $link"
  else
    echo "Set up your server on its admin page. This prints the link:"
    echo "  $home/d2-host admin"
  fi
  if [ -n "${SSH_CONNECTION:-}" ] && [ -z "$url" ]; then
    echo "From your own computer, first: ssh -L $port:localhost:$port $(id -un)@this-server"
  fi
  echo "$rule"
}

# On the way out: the download goes, and so does a D2_HOME in which nothing got installed.
tidy() {
  rm -rf "$work"
  [ ! -e "$home/current" ] || return 0
  rm -f "$home/.lock"
  rmdir "$home/game" "$home/versions" "$home" 2>/dev/null || true
}

main() {
  local version='@VERSION@' url folder name installed_name archive want got previous before new volume created=()
  local address='@ADDRESS@' fresh='' host='' link

  [ $# -le 1 ] || usage
  case "${1:-}" in -h | --help) usage ;; esac
  [[ $version =~ ^[0-9]{8}-[0-9a-f]{8}$ ]] || die "this is the template of install.sh: use the one selfhost/pack wrote."
  [[ $address =~ ^https?:// ]] || address=
  prerequisites

  home="${D2_HOME:-${HOME:?HOME is not set: name a folder in D2_HOME}/.local/share/d2-host}"
  [ ! -d "$home" ] || home="$(cd "$home" && pwd)"
  [ -e "$home/current" ] || [ -f "$home/settings" ] || fresh=1
  # Root installs too, on a machine that has nobody else; the containers still run as nobody's user.
  if [ "$(id -u)" = 0 ]; then
    if [ -z "${D2_UID:-$(saved D2_UID)}" ]; then
      [ -z "${SUDO_USER:-}" ] || [ "$SUDO_USER" = root ] ||
        die "run this without sudo, as $SUDO_USER: it asks for sudo itself where it needs it."
      export D2_UID=61114 D2_GID="${D2_GID:-61114}"
      say "run as root: the server's containers do not. They run as user and group $D2_UID, which own its files."
    fi
    [ "${D2_UID:-$(saved D2_UID)}" != 0 ] || die "do not run the server as root: set D2_UID and D2_GID to another number."
  fi

  url="${D2_PACKAGE_URL:-$(saved D2_PACKAGE_URL)}"
  url="${url:-$address}"
  url="${url%/}"
  [ -n "$url" ] || die "D2_PACKAGE_URL is not set: it is the address the package is downloaded from."
  if [[ $url =~ ^https:// ]]; then
    scheme=https
  elif [[ $url =~ ^http://(localhost|127\.0\.0\.1)(:[0-9]+)?(/.*)?$ ]]; then
    scheme=http
  else
    die "D2_PACKAGE_URL must begin with https:// (plain http only for localhost and 127.0.0.1): $url"
  fi

  # No folder: the installation's own, filled on the admin page.
  folder="${1:-$(saved D2_DATA)}"
  [ "$folder" != "$home/game" ] || folder=
  if [ -n "$folder" ]; then
    [ -d "$folder" ] || die "$folder is not a folder."
    folder="$(cd "$folder" && pwd)"
  fi

  local asked="${D2_HTTPS:-}"  # HTTPS by the host's own word, not only by the address
  if [ -n "$fresh" ]; then
    question
    # A bare name, and HTTPS for it unless a proxy of the host's own is in front.
    if [ -n "${D2_URL:-}" ]; then
      [[ $D2_URL == *://* ]] || export D2_URL="https://$D2_URL"
      [ -n "${D2_HTTPS+set}" ] || [ -n "${D2_TRUSTED_PROXY:-}" ] || ! https_name "$D2_URL" >/dev/null || export D2_HTTPS=on
    fi
    [ -n "${D2_KEEPER+set}" ] || export D2_KEEPER=on
  fi
  if [ "${D2_HTTPS-$(saved D2_HTTPS)}" = on ] && [ "$(saved D2_HTTPS)" != on ] && [ -z "${D2_CHECKED:-}" ]; then
    host="$(https_name "${D2_URL-$(saved D2_URL)}")" ||
      die "D2_HTTPS=on needs D2_URL=https://name, without a port: a certificate is for a name."
    https_check "$host" "$asked"
    export D2_CHECKED=1
  fi
  need_docker "$@"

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

  mkdir -p "$home/versions"
  home="$(cd "$home" && pwd)"
  if command -v flock >/dev/null; then
    exec 9>"$home/.lock"
    flock -n 9 || die "another installation is running in $home."
  fi
  work="$(mktemp -d "$home/.download.XXXXXX")"
  trap tidy EXIT
  if [ -z "$folder" ]; then
    folder="$home/game"
    mkdir -p "$folder"
  fi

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
  for volume in "${name}_accounts" "${name}_access" "${name}_caddy" "${name}_control" "${name}_keeper"; do
    docker volume inspect "$volume" >/dev/null 2>&1 || created+=("$volume")
  done
  if D2_PACKAGE_URL="$url" bash "$new/selfhost/d2-host" "$folder" </dev/null 9>&-; then
    ln -sfn "versions/$version" "$home/current"
    ln -sfn current/selfhost/d2-host "$home/d2-host"
    local old
    for old in "$home"/versions/*; do
      [ "$old" != "$new" ] || continue
      docker image rm "$name:${old##*/}" "$name-realm:${old##*/}" "$name-keeper:${old##*/}" >/dev/null 2>&1 || true
      rm -rf "$old"
    done
    # The keeper works in this folder as the server's user.
    if [ "$(id -u)" = 0 ] && ! inside && [ "$(saved D2_KEEPER)" = on ]; then
      chown -R "${D2_UID:-$(saved D2_UID)}:${D2_GID:-$(saved D2_GID)}" "$home"
    fi
    say "installed version $version. Commands: $home/d2-host status | logs | stop | start | admin | invite <name> | update | uninstall"
    if [ -z "$previous" ]; then
      if [ "$(saved D2_KEEPER)" = on ]; then
        say "the admin page can restart and update this server: a container of its own (the keeper) does that with Docker. D2_KEEPER=off leaves it out."
      fi
      link="$("$home/d2-host" admin </dev/null 9>&- 2>/dev/null | grep -Eo 'https?://[^[:space:]]+#[^[:space:]]+' || true)"
      box "$link" "$(saved D2_URL)" "${D2_PORT:-8080}"
    fi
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
    docker image rm "$name:$version" "$name-realm:$version" "$name-keeper:$version" >/dev/null 2>&1 || true
    rm -rf "$new"
  fi
  # Docker refuses one that a container has.
  for volume in "${created[@]}"; do
    docker volume rm "$volume" >/dev/null 2>&1 || true
  done
  if [ -z "$previous" ]; then
    die "nothing was installed."
  elif [ -n "$before" ]; then
    die "the update failed: version $previous is running as before."
  else
    die "the update failed: version $previous stays installed (it was not running)."
  fi
}

{ main "$@"; }
