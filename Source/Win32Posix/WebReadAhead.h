// Win32Posix in the browser: a video's bytes, read ahead of its decoder.
//
// The archives are read by range from the server, a megabyte at a time, and a read waits for the
// fetch. A thread of its own does the reading here, so the game's thread takes a video's bytes
// from memory. The file handle is that thread's alone between Open and Close.
#pragma once

#if defined(__EMSCRIPTEN__)

#include <stdint.h>

struct WebReadAhead;

// The video starts at nBase of hFile and is nSize bytes long (0: to the end of the file).
// Returns null when no thread can be started: the caller then reads the handle itself.
WebReadAhead* WebReadAhead_Open(void* hFile, int64_t nBase, int64_t nSize);
void WebReadAhead_Close(WebReadAhead* pAhead);

// Bytes of the video from nAt, at most nWanted: the count, 0 at the end, -1 on a read error.
int WebReadAhead_Read(WebReadAhead* pAhead, int64_t nAt, uint8_t* pOut, int nWanted);

#endif  // __EMSCRIPTEN__
