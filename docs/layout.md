# How the tree is laid out

`Source/` follows the game's own modules, and inside each the folders its source paths name (`D2Game/Quests/`,
`D2Win/Src/`). Includes are rooted at the tree: `#include "Source/D2Common/Items/Items.h"`.

|Module|What it is|
|-|-|
|`Game`|the program's entry|
|`D2Client`|the game client: input, panels, automap, what is drawn|
|`D2Game`|the game's rules, run by the server: monsters, quests, items, skills, trade|
|`D2Common`|what both share: units, stats, items, paths, map generation, the data tables|
|`D2Net`, `D2MCPClient`, `D2Multi`, `Bnclient`|connections: the game's, the realm's, the lobby and chat|
|`D2Launch`, `D2Win`|the menus before a game, and the controls and fonts they use|
|`D2gfx`, `D2CMP`|the drawing interface, and sprites and palettes|
|`D2Uni`|the software renderer|
|`D2WebGpu`|the WebGPU renderer, which sends each frame's draws to `web/renderer.mjs`|
|`D2Sound`|sound and music|
|`D2Lang`, `D2Hell`|strings, and archive access|
|`Fog`, `Storm`|memory, logs, tables and sockets; files, archives and compression|
|`Win32Posix`|the platform layer: the part of Win32 the game calls, on the browser or on Linux|
|`D2Headers`, `globals`|the shared headers, and data no single module holds|

Outside `Source/`:

|Directory|What it is|
|-|-|
|`web/`|the page, the presenter and renderer, saves, sound output, the local server and the test driver|
|`OpenD2/`|the servers, the replay records, and the videos and pictures on FFmpeg and stb|
|`selfhost/`|what a host runs|
|`cmake/`|the toolchains and target definitions|
|`3rdparty/`|vendored code, each under its own license|
