# The platform layer

`Win32Posix/` is the part of Win32 the game calls, written for the browser (Emscripten, SDL3) and for Linux, where the
servers run.

- `Kernel*`: files, paths, memory, threads, events, time, the registry.
- `User*`: the window, messages, keys, mouse, clipboard. `UserHeadless.cpp` stands in for them in the servers, and
  `UserScript.cpp` plays the scripts of `web/scripts/`.
- `DirectSound*`, `WebAudio*`: the mixer and its way to the page.
- `Sockets*`: BSD sockets for the servers (`SocketsBsd.cpp`), WebSockets for the page (`SocketsWeb.inl`).
- `WebHost*`, `WebArchive*`, `WebReadAhead*`: the page's side: frames, the width, archives read by byte ranges, saves.
- `KernelLockstep.cpp`: the clock of a lockstep run.
- `Tests/`: the layer's tests ([docs/testing.md](../../docs/testing.md)).
