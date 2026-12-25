# Self-hosting

One line installs the server on a Linux machine: the page and the Battle.net realm, from a package built beforehand.
No source tree and no compiler on that machine. A player opens the address and plays.

    curl -fsSL https://github.com/Virtastic/d2-web/releases/latest/download/install.sh | D2_PACKAGE_URL=https://github.com/Virtastic/d2-web/releases/latest/download bash -s -- /path/to/your/mpq-folder

`D2_PACKAGE_URL` is wherever the package is offered, here this project's newest release; there is no default. The
package holds no game files: `selfhost/pack` refuses to put one in.

## What the host needs

- Linux on x86-64, with `bash`, `curl` and `tar`.
- Docker with the Compose plugin, a running daemon, and a user who may use it. The installer checks each and says
  what is missing; it installs nothing and never asks for root.
- The base images `node:24-alpine` and `alpine:3`, which Docker fetches by itself the first time.
- Your own copy of Diablo II: Lord of Destruction, patched to 1.14d, in one folder (below).

## Your game files

Put these in one folder: `d2data.mpq`, `d2char.mpq`, `d2sfx.mpq`, `d2speech.mpq`, `d2music.mpq`, `d2exp.mpq`,
`d2xmusic.mpq`, `d2xtalk.mpq`, `d2xvideo.mpq`, `patch_d2.mpq`, and if you want its videos too `d2video.mpq`.
`patch_d2.mpq` must come from an expansion installation: the one the classic 1.14d patcher makes crashes the
Assassin and the Druid, and the server refuses it.

Where the players bring their own copy (`D2_ASSETS=own`, below), three are enough: `d2data.mpq`, `d2exp.mpq` and
`patch_d2.mpq`. The realm reads them to run its games.

The files themselves, not links that lead out of the folder: only the folder is mounted. The server only reads them;
they are never copied into an image.

## What the one line does

1. Checks the machine (above).
2. Downloads the package over HTTPS (plain `http` only from `localhost` or `127.0.0.1`) and checks its SHA-256. A
   package that does not match is not unpacked.
3. Unpacks it into `~/.local/share/d2-host` (`D2_HOME` names another folder), makes the two images from it, checks
   your folder, starts the server and waits until it is healthy.

Without a folder argument it asks for one when there is a terminal. The first time it also asks there whether the
server hosts the game files or players bring their own, and who may play; Enter takes the first answer. Given
`D2_ASSETS` and `D2_ACCESS` (*Settings*), or without a terminal, it asks nothing.

The server starts again with the machine unless you stop it. The command is then `~/.local/share/d2-host/d2-host`:

    d2-host status | logs | stop | start
    d2-host admin
    d2-host invite <name> | invites | uninvite <name>
    d2-host reset-password <account>
    d2-host update | uninstall

It is written `d2-host` below. The settings you give are remembered in `~/.local/share/d2-host/settings`; a setting
given again replaces the remembered one, and given empty (`D2_PORT=`) returns it to the default.

## Update

    d2-host update

or the one line again (the folder may be left out). Accounts, characters, invitations and settings stay. If the new
version does not download, does not check or does not start, the version that ran keeps running. Players get the new
version at their next reload. Games running at the moment of the update end; a character is saved as the realm last
received it. Back the accounts up first all the same (*Characters and backup*).

## Uninstall

    d2-host uninstall

removes the containers, the images and the installed files, and keeps the Docker volumes with the realm accounts,
characters and invitations, and the settings, so that installing again finds them. It prints the volumes' names and
where Docker keeps them. `d2-host uninstall --delete-accounts` deletes those too. Your game folder is never touched.

## The admin page

    d2-host admin

prints a link to `/admin` on your server, once. The page asks whether this server hosts the game files or players
bring their own, and who may play here; later it shows both as settings, with the invitations. A change is in effect
at once and stays after a restart or an update. Hosting the files needs all of them in your folder: the page says
which are missing.

With the realm on, the page has two more parts:

- **Players**: who is online, with character, game or channel and address, and the games that run. *Kick* ends a
  player's connection; a character in a game is saved as it leaves. *Ban* also keeps the account out until you unban
  it, and the address they play from if you tick that: everybody behind the same router or proxy shares it.
- **Accounts**: every account with its characters, found by its name or by a character's whole name. Reset a
  password, ban and unban, or delete an account with its characters.

*Server* then also has the news players read on Battle.net, and a backup of all accounts to download (*Characters and
backup*). Starting, stopping, updating and the port stay with `d2-host`: a web page that could do those would need
control of Docker, and so of your machine.

- The link is yours alone: whoever has it can change the server. `d2-host admin` again makes a new one and ends the
  old one everywhere; `d2-host admin off` ends it without a new one. A browser that opened it stays in for 30 days.
- Going from hosted files to the players' own takes the files away from games in progress; those players reload the
  page. Going from open to invited disconnects whoever has no invitation.
- *Server* also says where single-player characters are saved (*Characters and backup*).
- `D2_ASSETS`, `D2_ACCESS` and `D2_SAVES` given to `d2-host` are the same three settings. The last one said counts, on
  the page or on the command line. Everything else in the table below is set on the command line only.
- The realm's log names what was done to which account, and never a code. The page reaches the realm through a socket
  in a volume that only the two containers share; no port is opened for it.
- Anyone may open `/admin`, and without the link sees only a box to paste it in. Ten wrong codes from one address in
  five minutes make it wait.

## Settings

Environment variables, given to `d2-host` or, for the one line, to the `bash` after the pipe:

| Variable | Default | What |
|---|---|---|
| `D2_BIND` | `127.0.0.1` | address of this machine to listen on. `0.0.0.0` for every interface |
| `D2_PORT` | `8080` | port |
| `D2_ASSETS` | `hosted` | `hosted`: players read your game archives through the page. `own`: each player chooses the files of their own copy on a title screen; the files stay on their computer. Of your folder the server then hands out only `patch_d2.mpq`, so that every version plays, and the title screen's pictures |
| `D2_ACCESS` | see *Who gets in* | `invited` or `open` |
| `D2_SAVES` | `server` with hosted files, `browser` with `own` | where single-player characters are saved: on the server and in the player's browser, or in the browser only (*Characters and backup*) |
| `D2_USER_HEADER` | none | the request header in which your proxy's sign-in names the player (*Characters and backup*) |
| `D2_URL` | `http://localhost:8080/` (with your port) | the address players open, for the invitation links |
| `D2_UID`, `D2_GID` | yours | user the server runs as; must be able to read the folder; not root |
| `D2_NAME` | `d2-selfhost` | Compose project name |
| `D2_BACKGROUNDS` | off | folder with the paintings beside the menus in the wide view (`manifest.json` and its pictures). Without it the menus stand between black sides |
| `D2_GAME_SERVER` | off | `host:port` of a dedicated server for TCP/IP play, bridged at `/net/4000`; needs `D2_REALM=off`. Not checked in this package |
| `D2_REALM` | `on` | the Battle.net realm and its game server (below). `off` for the page alone |
| `D2_MAX_PER_IP` | `8` | game connections one player's address may hold |
| `D2_TRUSTED_PROXY` | none | address of your TLS proxy as the server sees it, comma separated |
| `D2_NET` | `172.31.62` | first three numbers of the realm's inner network; change it if taken |
| `D2_HOME` | `~/.local/share/d2-host` | where the one line installs; not remembered |
| `D2_PACKAGE_URL` | none | where the package is |

## Who gets in

Whoever can open the page can read your game archives through it, unless `D2_ASSETS=own`. So a server that can be reached from outside this
machine lets in only the people you invite:

    d2-host invite anna        # prints anna's link, once
    d2-host invites            # the names, when each was made and last used
    d2-host uninvite anna      # ends it

These work once the server has been started (they use its image), running or stopped. The admin page does the same.
Send each person their own link, privately. Opening it gives that browser a cookie for a year and goes on to the
game; a browser without one gets a page saying that an invitation is needed, where the link or the code after its
`#` can be pasted, and nothing else of the server. `uninvite` works while the server runs: within a second the
person's game connections are closed (the realm saves their character) and every further request is refused.

`D2_ACCESS` is `invited` or `open`. Unset, it is `open` only while `D2_BIND` is a loopback address and no
`D2_TRUSTED_PROXY` is set; otherwise it is `invited`. `open` on a reachable server has to be said.
Open by default means open to this machine only: a request under another name than `localhost`, or one a proxy
says it passed on, is refused until you set `D2_ACCESS`. **With a proxy on this machine, set `D2_ACCESS=invited`**
(or `D2_TRUSTED_PROXY`, which does it too): one that hides both cannot be told from your own browser.

Set `D2_URL=https://game.example.com` when starting, so the links carry your public address. (From a source tree
nothing is remembered: give the settings each time you run `selfhost/d2-host`.)

Things to know:

- A link is not used up: it works on the person's other devices, and for anyone they pass it to, until you
  `uninvite` the name. For a new link, `uninvite` and `invite` again; the old cookie and link are then dead.
- What a browser already downloaded stays in that browser.
- Ten wrong codes from one address in five minutes make it wait. Behind a proxy that needs `D2_TRUSTED_PROXY`.
- The cookie is marked `Secure` when the trusted proxy says the page came by https (`X-Forwarded-Proto`, which
  Caddy sets).
- The invitations and the key that signs the cookies are in the volume `d2-selfhost_access`, only hashes of the
  links' secrets among them. They survive restarts and updates; `d2-host uninstall --delete-accounts` deletes them.
- An invitation is not a realm account: whoever is in makes their own account, and `uninvite` does not delete it.

## Battle.net realm

The one command starts the page, the realm and the game server. `D2_REALM=off` leaves the last two out.

Players choose *Battle.net*, make an account, make a character, and make or join a game. It is your own realm: no
client is ever sent to Blizzard's. The realm runs as a second service with no published port, on a network with no
way out; browsers reach its ports 6112, 6113 and 4000 through the page's own address at `/net/<port>`. So the address
the realm tells clients to dial is never used, and there is none to set.

Passwords are stored as hashes. Anyone who can open the page can make an account; there is no administrator account.
An account is logged on once at a time: a second logon is refused until the first leaves. A browser whose network
vanished without closing is noticed by the web server's ping and dropped after about 25 seconds, with its character
saved. Players can change their own password (*Account Settings*).

### A forgotten password

The realm sends no mail. The player asks you, and you press *Reset password* on the admin page or run

    d2-host reset-password <account>

which gives a one-time code. Pass it on privately. The player opens *Account Settings, Change Password*, gives the
account's name, the code as the old password, and a new password. The code works once and for 24 hours; a new one
replaces the last. Only a verifier of it is kept, and it is in no log. Characters are not touched. The account's own
password still logs on until the code is used, and logging on with it ends the code. After ten wrong tries in five
minutes not even the right code is taken from that address. The client's *Get New Password* screen says to ask you.

### E-mail addresses

After making an account the client asks for an address; *Don't register* is fine. It is kept in
`accounts/<account>.email` in the accounts volume, is in no log and is shown to nobody, and nothing is sent to it.
*Change E-mail* on the login screen changes it, given the old one. Logged on, `/email` says whether there is one,
`/email name@host` adds one and `/email none` removes it.

Sending mail is not built. It would need TLS and a login to the mail server, which nearly every mail provider asks
for (a TLS library in the realm's static build and image, or a relay of your own beside it), a way out of the realm's
closed network only when a server is set, and a mailed code for *Get New Password* with its own limits.

### In the lobby

`/help` lists the chat commands: whispers, friends (`/f`), `/who`, `/whois`, `/away`, `/dnd`, `/me`, `/email`. There
are no channel operators: you kick and ban on the admin page, and `/ignore` is each player's own. The text in the news
panel and the lobby is yours: write it on the admin page (500 letters). It is `motd.txt` in the accounts volume. The
ladder lists the realm's ladder characters by experience. The profile a player writes (sex, location, description) is
shown to whoever clicks them in a channel.

Stop or update the server with `d2-host` or `docker stop`, which save every character in a game. The limits are
kept in memory. In five minutes: ten wrong passwords for one account from one address, and fifty from one address
over all accounts, after which no more are taken from it. After a hundred on one account from anywhere, that account
answers every logon five seconds late and refuses nobody for it, so a stranger cannot keep its owner out. An IPv6 /64
counts as one address. One address can make ten accounts an hour; the eleventh person behind one address (a school, a
VPN) is told so. Waiting an hour, or restarting the realm, lets them in. Refused connections are logged once a minute
for each address, with a count, and Docker keeps at most 30 MB of each log.

A player whose browser stopped while joining a game can join again at once.

The realm counts its limits (connections, wrong passwords, new accounts) by the player's address. **Behind a TLS
proxy, set `D2_TRUSTED_PROXY`**, or every player counts as the proxy and one person's wrong passwords lock out all of
them. It is the address in the server's log after `for` when you open the game through the proxy (with the proxy on
this machine and Docker's default publishing, the gateway of the Compose network). The server then takes the player's
address from the last entry of `X-Forwarded-For`, which Caddy sets by itself.

## How players connect

On the machine itself: `http://localhost:8080/`.

**From anywhere else the page must be HTTPS.** Browsers give WebGPU and shared memory only to HTTPS pages and to
`localhost`; over plain `http://192.168...` the page only says so. On a public server keep `D2_BIND` at `127.0.0.1`
and put a TLS proxy in front, for example with Caddy, which gets the certificate itself:

    game.example.com {
        reverse_proxy 127.0.0.1:8080
    }

Everything goes through that one port: the page, the archives, and the game's connections, which an HTTPS page opens
as `wss://game.example.com/net/...`. So nothing else needs to be open to the outside. Whatever proxy you use must:

- forward WebSocket upgrades (Caddy does by itself);
- keep the `Host` header: the server refuses a WebSocket whose `Origin` is another host;
- pass the server's headers on unchanged. `Cross-Origin-Opener-Policy: same-origin` and
  `Cross-Origin-Embedder-Policy: require-corp` are what let the page use threads;
- set `X-Forwarded-For`, with `D2_TRUSTED_PROXY` set as above.

Tried behind a small TLS proxy of the tests' own (`OpenD2/Server/realm/test/tls.mjs`), not behind Caddy.

On the internet, only the invited should get in (*Who gets in*, above): give invitations only to people who may
have your game archives.

Players need a current Chrome or Edge (or another browser built on Chromium) with hardware acceleration on. Firefox runs
the game too where it has WebGPU on; on Linux it is off by default (`dom.webgpu.enabled` in `about:config`). Other
browsers work only if they have WebGPU and 64-bit WebAssembly. The page says what is missing.

The first visit downloads about 1.5 MB of program; the game then reads the parts of the archives it needs, 1 MB at
a time, and the browser may keep them. The game takes the browser window's shape, up to 21:9, as the page loads. The
small button in the page's top right corner opens full screen, whole-pixel scaling, the original 4:3 view and the
character files. In full screen, hold Escape to leave: a short press goes to the game.

## Characters and backup

**Realm accounts and characters** are on the server, in the Docker volume `d2-selfhost_accounts` (the names here
follow `D2_NAME`). *Download backup* on the admin page puts them in one `.tar` file while players play; on the server
itself

    docker cp -a d2-selfhost-realm-1:/accounts/. - > accounts.tar

does the same. The invitations and the settings are not in it. It holds e-mail addresses and password verifiers: keep
it private.

To restore, start once with `d2-host` (which makes the volume), then

    docker stop d2-selfhost-realm-1
    docker cp -a - d2-selfhost-realm-1:/accounts < accounts.tar
    docker start d2-selfhost-realm-1

What is in the backup goes back to how it was then; accounts made since stay. The files belong to `D2_UID`: keep it
the same. `docker compose down -v` deletes the volume.

**Single-player characters** of a server that hosts the game files are saved on the server and in the player's
browser. The game plays from the browser's copy; each save it finishes is sent within seconds, and what is newer on
the server is fetched before the game starts. A character that was played in two browsers at once is asked about: the
player picks the version that goes on. The automap and the video and sound options stay in the browser.

Whose characters they are:

- An invited player's go with the name of their invitation. A new link for the same name finds them again.
- On an open server they belong to the browser that made them. *Characters* on the page's menu has a link that brings
  them to another browser. Whoever has it can play and change them, and a player who clears the browser needs it to
  get them back.
- Behind a proxy with a sign-in of its own, `D2_USER_HEADER` names the request header with the player's name or
  address (`Cf-Access-Authenticated-User-Email` with Cloudflare Access): they then find their characters wherever they
  sign in. It is believed from `D2_TRUSTED_PROXY` only, and that proxy must not let a visitor set it.

They are in the folder `saves` of the volume `d2-selfhost_access`. *Download characters* on the admin page puts them
in one `.tar` file; it holds the players' names, or their e-mail addresses if the sign-in gives those. To put them
back:

    docker cp -a - d2-selfhost-web-1:/access/saves < characters.tar

One player may keep about a hundred characters, all of them together 1 GB. When there is no room, or the server
cannot be reached, the browser's copy is the only one and the page says so under *Characters*.

Where players bring their own files, single-player characters are saved **in each player's browser** only.
`D2_SAVES=server` or `browser`, or the admin page, changes that for either kind of server. The browser's copy belongs
to the exact address: another host name, port or `http`/`https` has a list of its own, and clearing the browser's site
data deletes it.

- A player backs up with *Characters, Export* (a `.d2s` file) and restores with *Import*, then restarts the game.
- Leave the game from its own menu (*Save and Exit Game*) before closing the tab.

## Building from source

With the source tree the same command builds the game first, then starts it:

    selfhost/d2-host /path/to/your/mpq-folder

- No compiler is needed: the build runs in Emscripten's image, which Docker fetches the first time
  (`D2_WASM_IMAGE` names another), and that first build also fetches SDL3's source.
- About 8 GB of memory and 5 GB of disk for the first build.
- An FFmpeg source folder (6.1.2 is what is tested) for the videos, named in `D2_FFMPEG_SRC`. Nothing is
  downloaded. The first build compiles the few parts it needs; see `cmake/ffmpeg-build.README.md`, also for what
  its licence asks of anyone who hands a build on. Without it the game is built without videos (every video is
  skipped), and `d2-host` says so.
- `D2_SKIP_BUILD=1` uses the builds already in `build-wasm/` and `build-realm/`; `D2_JOBS` is the number of compile
  jobs (`6`).
- To update, update the tree and run the same command again. It rebuilds what changed and replaces the running server.

## Making the package

From a tree whose builds are finished:

    selfhost/pack <output folder> [<tree with build-wasm/ and build-realm/>]

writes `d2-host-<version>.tar.gz`, its `.sha256` and `install.sh` into the folder: the files of the two images,
`d2-host`, the licences and the realm server without its symbols. It lists what it packed, and refuses game archives,
Windows programs and pictures. Serve the folder as it is, over HTTPS.
