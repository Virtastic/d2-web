# OpenD2

What the project adds around the game's own modules.

|Folder|What it is|
|-|-|
|`Server/`|the server library and its C API (`include/opend2/server.h`), the hosts on it (`d2host`, `testrealm`), the realm (`realm/`) and the tests (`test/`)|
|`Replay/`|the game's state as records, one set per tick, for comparing two runs|
|`x64/`|the videos and screenshots, on FFmpeg and stb|
|`tools/`|sanitizer and coverage runs, and readers for replay logs|

`d2_static_init.cpp` runs the game's static initialisers in their original order.

The server's API is described in [docs/server-api.md](../docs/server-api.md), the tests in
[docs/testing.md](../docs/testing.md).
