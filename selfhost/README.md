# Self-hosting

One line installs the server on a Linux machine: the page and the Battle.net realm, from a package built beforehand.

    curl -fsSL https://opend2.com/install | bash

That address leads to `install.sh` of the latest release on GitHub.

It asks one thing: the web address others should reach the server at, or Enter for this computer only. At the end it
prints the link of your admin page. The package holds no game files: you need your own copy of Diablo II: Lord of
Destruction, patched to 1.14d.

If you already have the files in a folder on the machine, name it. The server then only reads that folder:

    curl -fsSL https://opend2.com/install | bash -s -- /path/to/your/mpq-folder

## What the host needs

- Linux on x86-64, with `bash`, `curl` and `tar`.
- Docker with the Compose plugin. Where it is missing, the installer says what it would do, and on a typed `yes` runs
  Docker's own script (<https://get.docker.com>) with `sudo` and adds you to the group `docker`. **Whoever is in that
  group can do anything on the machine: it is the same as being root.** It goes on without logging out. Without a
  terminal it stops and says what is missing.
- A web address needs a name that points at the machine, and ports 80 and 443 free and open (*HTTPS*).

Run it as your own user. On a machine that has only root it works too: the containers then run as user 61114, which
owns their files.

## What the line does

It checks the machine, downloads the package over HTTPS and checks its SHA-256, unpacks it into
`~/.local/share/d2-host` (`D2_HOME` names another folder), builds the images, starts the server and waits until it is
healthy. The server starts again with the machine unless you stop it.

Without a folder the installation has one of its own, `~/.local/share/d2-host/game`, which the web server may write
and the realm only reads.

Such a server starts without game files, and players see that it is being set up. Open the admin link: you choose a
password, whether the server hosts the files or players bring their own, and drag the files (*Your game files*, below)
into the page, which checks each one and goes on where it stopped after a lost connection. Then you choose who may
play, and the server is running.

With a terminal it asks only for the web address, and only the first time. Everything can instead be given as
variables to the `bash` after the pipe (*Settings*); without a terminal nothing is asked.

## The command

    ~/.local/share/d2-host/d2-host status | logs | stop | start
    d2-host admin
    d2-host invite <name> | invites | uninvite <name>
    d2-host reset-password <account>
    d2-host update | uninstall

It is written `d2-host` below. Settings are remembered in `~/.local/share/d2-host/settings`; one given again replaces
the remembered one, and given empty (`D2_PORT=`) returns it to the default: `D2_PORT=9000 d2-host start`.

## Update

    d2-host update

or the one line again. Accounts, characters, invitations and settings stay. If the new version does not download,
does not check or does not start, the version that ran keeps running. Games running at that moment end; a character is
saved as the realm last received it. Back up first all the same (*Backups*).

A server installed by version 1.1.3 or earlier stays as it is: the keeper and HTTPS are not turned on by an update.

## The keeper

A new installation has one more container, the keeper, so that the admin page can restart and update the server and
change its port, address, realm and connections per player.

**It has Docker's socket, which is as good as root on the machine.** It publishes no port, is not on the realm's
network, listens only on a socket that the web server alone shares, and takes a fixed list of requests. Whoever gets
into your admin page can use that list, and somebody who breaks into the web server can send it. `D2_KEEPER=off`
leaves it out, `D2_KEEPER=on d2-host start` puts it in.

## HTTPS

**From anywhere but the machine itself the page must be HTTPS.** Browsers give WebGPU and shared memory only to HTTPS
pages and to `localhost`.

Give the installer a web address and it is done: Caddy runs beside the server, gets the certificate and renews it, and
the web server then listens to this computer and Caddy only. Before anything is changed the installer checks that the
name points at an address of this machine and that ports 80 and 443 are free. Behind a router or a cloud provider's
address translation the machine does not have the public address itself; the installer then asks whether to go on.
Without a terminal it stops unless `D2_HTTPS=on` says so.

On a server that is installed already: `D2_URL=https://play.example.com/ D2_HTTPS=on d2-host start`; `D2_HTTPS=off`
turns it off. If no certificate arrives, `d2-host logs` says why.

HTTP/3 is off. `D2_HTTP3=on` (with `D2_HTTPS=on`) lets Caddy offer it too, which can help players on a link that
loses packets. It opens UDP port 443, which your firewall or router has to let through; browsers that cannot reach it
go on over TCP. `D2_HTTP3=off` closes the port again.

For testers: `D2_ACME_CA` (a certificate authority's directory address) and `D2_ACME_ROOT` (the file of the root to
trust it by) use another authority.

### A proxy of your own

Where a proxy is there already, leave `D2_HTTPS` off, keep `D2_BIND` at `127.0.0.1` and give the address:

    D2_URL=https://game.example.com/ D2_TRUSTED_PROXY=<the proxy's address> d2-host start

With Caddy:

    game.example.com {
        reverse_proxy 127.0.0.1:8080
    }

Whatever proxy you use must forward WebSocket upgrades, keep the `Host` header, pass the server's headers on unchanged
(`Cross-Origin-Opener-Policy` and `Cross-Origin-Embedder-Policy` let the page use threads), and set `X-Forwarded-For`.

`D2_TRUSTED_PROXY` is the proxy's address as the server sees it: the one in the server's log after `for` when you open
the game through it (with the proxy on this machine and Docker's default publishing, the gateway of the Compose
network). Without it every player counts as the proxy, and one person's wrong passwords lock out all of them.

## Who gets in

Whoever can open the page can read your game archives through it, unless `D2_ASSETS=own`. So a server that can be
reached from outside this machine lets in only the people you invite:

    d2-host invite anna        # prints anna's link, once
    d2-host invites            # the names, when each was made and last used
    d2-host uninvite anna      # ends it

The admin page does the same. Send each person their own link, privately. Opening it gives that browser a cookie for a
year. A link is not used up: it works on the person's other devices, and for anyone they pass it to, until you
`uninvite` the name, which also closes their game connections. An invitation is not a realm account: whoever is in
makes their own, and `uninvite` does not delete it. Ten wrong codes from one address in five minutes make it wait.

`D2_ACCESS` is `invited` or `open`. Unset, it is `open` only while `D2_BIND` is a loopback address and no
`D2_TRUSTED_PROXY` is set (HTTPS by itself counts as one). Open by default means open to this machine only: a request
under another name than `localhost`, or one a proxy says it passed on, is refused. **With a proxy of your own on this
machine, set `D2_ACCESS=invited`** (or `D2_TRUSTED_PROXY`): one that hides both cannot be told from your own browser.

On the internet, give invitations only to people who may have your game archives.

## The admin page

    d2-host admin

prints a link to `/admin` on your server, once. The first time you choose a password; from then on you sign in at
`/admin` with the name `admin` and that password, and the link is for the day it is forgotten: each works once. It is
yours alone, because whoever has it can change the server. `d2-host admin off` ends it. A browser stays signed in for
30 days, 7 when it is not used. Ten wrong passwords from one address, or thirty for one name, make it wait five
minutes; the link works all the same. What cannot be taken back asks for the password again.

- **Players**: who is online and the games that run. Send everyone a message, kick, ban, end a game.
- **Accounts**: every account with its characters and what they carry. Make an account, reset a password, ban, delete.
  A deleted account or character is kept for 30 days and can be brought back. One that a player deletes in the game is
  gone at once.
- **Ladder**: the standings by class, for ordinary and hardcore characters. Take a character off the ladder and put it
  back. End the season now or on a date: the standings are kept, the characters of the old season become ordinary ones
  with everything they had, and the next season begins with an empty ladder. Games of ladder characters end at that
  moment. A season ended by hand makes a backup first; one that ends on its date does not.
- **Channels**: who is in which chat channel. Move somebody, throw them out, silence them, close a channel, choose
  where people arrive. A chat helper is a player who may `/kick`, `/ban` and `/unban` in the channels. A silence covers
  the channels and not the chat inside a game.
- **Realm**: bans with an end and a reason, which the player reads when logging on; banned addresses; whether new
  accounts can be made; the most games, players in a game and new accounts an hour; which kinds of characters and games
  are allowed; the realm's name and the line above its news; and how many played on each day.
- **Settings**: whether the server hosts the game files or players bring their own, who may play, invitations, where
  single-player characters are saved, and sending in game files.
- **Backups**: see *Backups*.
- **Server**: state, logs, restart, update, port, address, HTTPS, the realm on or off, and closing for maintenance with
  a message. While closed nobody can come in; the admin page works on. An update or a setting that does not start goes
  back to what ran before. Without the keeper this tab only shows the state and the commands.
- **Admins**: who may use this page. An *owner* may do everything. A *helper* looks after the players: online, bans,
  chat, passwords, messages and the news; deleting, seasons, settings, backups and the server are an owner's. Every
  action is written down with who did it, for 90 days. One person can do 600 things in an hour, so that nobody fills
  the record.

## Your game files

`d2data.mpq`, `d2char.mpq`, `d2sfx.mpq`, `d2speech.mpq`, `d2music.mpq`, `d2exp.mpq`, `d2xmusic.mpq`, `d2xtalk.mpq`,
`d2xvideo.mpq`, `patch_d2.mpq`, and for its videos `d2video.mpq`. `patch_d2.mpq` must come from an expansion
installation: the one the classic 1.14d patcher makes crashes the Assassin and the Druid, and the server refuses it.

Where the players bring their own copy (`D2_ASSETS=own`), three are enough: `d2data.mpq`, `d2exp.mpq` and
`patch_d2.mpq`. In a folder you name they must be the files themselves, not links that lead out of it, and readable by
the user the server runs as. They are never copied into an image.

## Battle.net realm

Players choose *Battle.net*, make an account and a character, and make or join a game. It is your own realm: no client
is ever sent to Blizzard's. The realm has no published port and is on a network with no way out; browsers reach it
through the page's own address. `D2_REALM=off` leaves it out.

Anyone who can open the page can make an account, unless you close new accounts on the admin page. Passwords are
stored as hashes. An account is logged on once at a time; a browser whose network vanished is dropped after about 25
seconds, with its character saved.

**A forgotten password.** The realm sends no mail. The player asks you; you press *Reset password* on the admin page
or run `d2-host reset-password <account>`, and pass the one-time code on privately. The player opens *Account
Settings, Change Password* and gives the code as the old password. It works once and for 24 hours.

**E-mail addresses** that the client asks for are kept in the accounts volume, shown to nobody, and nothing is sent to
them. `/email` in the lobby shows, sets or removes one.

**In the lobby** `/help` lists the chat commands. The news (500 letters) is yours to write on the admin page, which
also names chat helpers.

**Limits**, kept in memory, in five minutes: ten wrong passwords for one account from one address, and fifty from one
address over all accounts. After a hundred on one account from anywhere, that account answers every logon five seconds
late. An IPv6 /64 counts as one address. One address can make ten accounts an hour, or what you set on the admin page.

## How players connect

At your web address, or `http://localhost:8080/` on the machine itself. Everything goes through that one address: the
page, the archives and the game's connections.

Players need a current Chrome or Edge (or another browser built on Chromium) with hardware acceleration on. Firefox
runs the game where it has WebGPU on; on Linux it is off by default (`dom.webgpu.enabled` in `about:config`). The page
says what is missing. In full screen, hold Escape to leave: a short press goes to the game.

## Characters

**Realm accounts and characters** are on the server, in the Docker volume `d2-selfhost_accounts` (the names here
follow `D2_NAME`).

**Single-player characters** of a server that hosts the game files are saved on the server and in the player's
browser. The game plays from the browser's copy; each save is sent within seconds, and what is newer on the server is
fetched before the game starts. A character played in two browsers at once is asked about. They are in the folder
`saves` of the volume `d2-selfhost_access`, at most about a hundred a player, 1 GB together.

- An invited player's go with the name of their invitation. A new link for the same name finds them again.
- On an open server they belong to the browser that made them. *Characters* on the page's menu has a link that brings
  them to another browser.
- Behind a proxy with a sign-in of its own, `D2_USER_HEADER` names the request header with the player's name or
  address (`Cf-Access-Authenticated-User-Email` with Cloudflare Access). It is believed from `D2_TRUSTED_PROXY` only,
  and that proxy must not let a visitor set it.

Where players bring their own files, single-player characters are saved **in each player's browser** only
(`D2_SAVES=server` or `browser` changes that). A player backs up with *Characters, Export* and restores with *Import*,
then restarts the game.

## Backups

The server makes one every day by itself: the realm's accounts and characters, single-player characters,
invitations and settings in one `.tar` file. Seven daily and four weekly ones are kept; those made by hand (*Back up
now*), before a restore or sent in stay 30 days. The admin page's *Backups* lists them, to download, delete or restore.
They are in the folder `backups` of the volume `d2-selfhost_access`, on the same disk as everything else: **download
one now and then.** A backup holds e-mail addresses and password verifiers: keep it private. Admins, their passwords
and the record of what they did are not in it, and a restore never changes them.

*Restore*, from the list or from a file you downloaded, puts back everything, one Battle.net account with its
characters, or the single-player characters. What is there is backed up first. Restoring everything disconnects
everybody on Battle.net; characters in a game are saved. What was made since that backup is gone. To move to another
server, install it, open its admin page and send the file under *Restore from a file*. A restore never opens a server
that is closed to strangers, nor makes it hand out game files when it does not; set that under *Settings* afterwards. The
page names the invitations that a backup would make valid again: send in files of your own only.

*Download backup* puts the realm's accounts alone in one file, and *Download characters* the single-player ones. By
hand, on the server:

    docker cp -a d2-selfhost-realm-1:/accounts/. - > accounts.tar
    docker cp -a d2-selfhost-web-1:/access/saves/. - > characters.tar

The page takes its own download back under *Restore from a file*. Without the page, start once with `d2-host` (which
makes the volumes), then

    docker stop d2-selfhost-realm-1
    docker cp -a - d2-selfhost-realm-1:/accounts < accounts.tar
    docker start d2-selfhost-realm-1
    docker cp -a - d2-selfhost-web-1:/access/saves < characters.tar

What is in such a file goes back to how it was then; accounts made since stay. The files belong to `D2_UID`: keep it
the same. `docker compose down -v` deletes the volumes, the backups with them.

## Uninstall

    d2-host uninstall

removes the containers, the images and the installed files. It keeps the Docker volumes with accounts, characters,
invitations and certificates, the game files you added, and the settings, so that installing again finds them, and
says where they are. `d2-host uninstall --delete-accounts` deletes all of that. A folder you named is never touched.

## Settings

| Variable | Default | What |
|---|---|---|
| `D2_URL` | `http://localhost:8080/` (with your port) | the address players open |
| `D2_HTTPS` | `on` for a new installation given an `https` name and no proxy | `on`: Caddy gets the certificate for `D2_URL`'s name; ports 80 and 443 |
| `D2_HTTP3` | `off` | `on`, with `D2_HTTPS=on`: HTTP/3 too, on UDP port 443 |
| `D2_KEEPER` | `on` for a new installation | the container that lets the admin page restart, update and change settings |
| `D2_BIND` | `127.0.0.1` | address of this machine to listen on; `0.0.0.0` for every interface. With `D2_HTTPS=on` always `127.0.0.1` |
| `D2_PORT` | `8080` | port |
| `D2_ASSETS` | `hosted` | `hosted`: players read your game archives through the page. `own`: each player chooses the files of their own copy, which stay on their computer; of your folder only `patch_d2.mpq` and the title screen's pictures are served |
| `D2_ACCESS` | see *Who gets in* | `invited` or `open` |
| `D2_SAVES` | `server` with hosted files, `browser` with `own` | where single-player characters are saved |
| `D2_STASH` | `0` | `1`: single-player characters of the expansion get more stash pages and a stash they share. A player can switch it either way under *Characters*. For the realm it is a rule on the admin page |
| `D2_AUTO_GOLD` | `0` | `1`: single-player characters pick up the gold they walk over. A player can switch it either way under *Loot* |
| `D2_LADDER_ITEMS` | `0` | `1`: the runewords of ladder games work in single player, whose games have the ladder's unique items and cube recipes in any case. A player can switch it either way under *Characters*. For the realm a rule on the admin page has all three in every game |
| `D2_PANDEMONIUM` | `0` | `1`: single-player games have the Pandemonium Event (the keys and Uber Tristram, in Hell). Switched in the same places |
| `D2_IMMUNITY_CHARMS` | `0` | `1`: single-player games have six rare grand charms the original lacks, which break monsters' immunities and weaken their carrier. The hardest areas of Hell and its Terror Zones drop them. Switched in the same places |
| `D2_TERROR_ZONES` | `1` | `0`: single-player games have no Terror Zones. The original lacks them: once a character has beaten Baal, every 30 minutes another group of areas has monsters of that character's level, which give a quarter more experience. Switched in the same places |
| `D2_USER_HEADER` | none | the request header in which your proxy's sign-in names the player |
| `D2_TRUSTED_PROXY` | none | address of your TLS proxy as the server sees it, comma separated |
| `D2_REALM` | `on` | the Battle.net realm and its game server |
| `D2_MAX_PER_IP` | `8` | game connections one player's address may hold |
| `D2_UID`, `D2_GID` | yours (61114 for root) | user the server runs as; not root |
| `D2_NAME` | `d2-selfhost` | Compose project name |
| `D2_NET` | `172.31.62` | first three numbers of the realm's inner network; HTTPS takes the next one too |
| `D2_BACKGROUNDS` | off | folder with the paintings beside the menus in the wide view (`manifest.json` and its pictures) |
| `D2_GAME_SERVER` | off | `host:port` of a dedicated server for TCP/IP play, bridged at `/net/4000`; needs `D2_REALM=off`. Not checked in this package |
| `D2_HOME` | `~/.local/share/d2-host` | where to install; not remembered |
| `D2_PACKAGE_URL` | where `install.sh` came from | where the package is (https; http only from this machine) |

The admin page changes `D2_ASSETS`, `D2_ACCESS` and `D2_SAVES` as well; the last one said counts.

## Building from source

With the source tree the same command builds the game first, then starts it (no keeper):

    selfhost/d2-host /path/to/your/mpq-folder

- No compiler is needed: the build runs in Emscripten's image, which Docker fetches the first time
  (`D2_WASM_IMAGE` names another), and that first build also fetches SDL3's source.
- About 8 GB of memory and 5 GB of disk for the first build.
- An FFmpeg source folder (6.1.2 is what is tested) for the videos, named in `D2_FFMPEG_SRC`; see
  `cmake/ffmpeg-build.README.md`, also for what its licence asks of anyone who hands a build on. Without it the game
  is built without videos, and `d2-host` says so.
- `D2_SKIP_BUILD=1` uses the builds already in `build-wasm/` and `build-realm/`; `D2_JOBS` is the number of compile
  jobs (`6`).
- To update, update the tree and run the same command again. Nothing is remembered: give the settings each time.

## Making the package

From a tree whose builds are finished:

    selfhost/pack <output folder> [<tree with build-wasm/ and build-realm/>] [<address>] [<notes file>]

writes `d2-host-<version>.tar.gz`, its `.sha256` and `install.sh` into the folder: the files of the images,
`d2-host`, the licences and the realm server without its symbols. The program is compressed here, with `brotli`
(which the machine that packs needs), and the server sends that copy. `d2-host-<version>.symbols` beside the package,
not in it, names the program's functions for reading crash reports ([building.md](../docs/building.md#crash-reports)).
It lists what it packed, and refuses game archives,
Windows programs and pictures. `<address>` is where the folder will be served, over HTTPS; it is written into
`install.sh`. A notes file is put beside them as `notes.txt`: what is new, which the admin page shows before an update.
For the releases:

    selfhost/pack out https://github.com/Virtastic/d2-web/releases/latest/download
