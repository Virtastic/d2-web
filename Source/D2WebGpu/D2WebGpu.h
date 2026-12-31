// D2WebGpu: D2gfx's renderer for WebGPU. Browser build only.
//
// It is a D2gfx renderer function table of its own. The game keeps renderer mode 2 (software), so
// it makes the same calls with the same arguments as it does for D2Uni; only the table differs (D2gfx/Src/D2GFX.cpp). Each draw becomes one instance record: an 8-bit picture in an atlas
// and the game's own tables, looked up in WGSL (web/renderer.mjs). The scene is drawn in palette
// indices, as the software renderer draws it, and turned into colours once, at the end. So the two
// are compared index for index. The page may ask for full colour instead (its "colour" setting): the
// same calls, with the light's intensity and the kind of blend in the record in place of table rows.
//
// With frames drawn between ticks a tick's own picture is not shown. It is drawn only where a check,
// a shot or a lockstep record looks at it.
//
// -gpucheck also runs the software renderer over every call and sends its buffer with each
// frame; the page counts the differing pixels and classes them by the slot and draw mode that wrote
// the GPU's pixel.
//
// ---- the slots and what each draws
//
//  0 Initialize            as D2Uni            | 28 SetPalette          D2Uni, and the palette record
//  1 InitPerspective       as D2Uni            | 29 SetPaletteTable     D2Uni; blend tables are re-hashed
//  2 Release               as D2Uni            | 30 SetGlobalLight      D2Uni (nothing)
//  3 CreateWindow          as D2Uni            | 31 DrawGroundTile      floor blocks, lit from 5x5 light points
//  4 DestroyWindow         as D2Uni            | 32 DrawPerspectiveImage  as DrawImage (step 5: project)
//  5 EndCutScene           as D2Uni            | 33 DrawImage           sprite: shade, palette, blend
//  6 BeginScene            clear to 0, or keep | 34 DrawShiftedImage    sprite with a palette shift
//  7 EndScene1             as D2Uni            | 35 DrawVerticalCropImage  rows of a sprite
//  8 EndScene2             check, shot, frame  | 36 DrawShadow          half-height sheared silhouette
//  9 ResizeWindow          as D2Uni            | 37 DrawImageFast       nothing, as D2Uni
// 10 GetBackBuffer         scene read back     | 38 DrawClippedImage    sprite in a rectangle
// 11-13 window, options    as D2Uni            | 39 DrawWallTile        wall blocks, lit from two columns
// 14-18 cutscene, Smacker  as D2Uni            | 40 DrawTransWallTile   roof blocks, lit and blended
// 19-27 size, scale, gamma, perspective        | 41 DrawShadowTile      shadow blocks, plain or blended
//       as D2Uni                               | 42-43 DrawRect, DrawRectEx   lines
//                                              | 44-45 DrawSolidRect, Square  fills
//                                              | 46-47 DrawSolidRectEx, Alpha fills through a table
//                                              | 48 DrawLine            a line
//                                              | 49 ClearScreen         fill 0
//                                              | 50 DrawString          D2Uni's, whose text comes back here
//                                              | 51 DrawLight           nothing, as D2Uni
//                                              | 52 DebugFillBackBuffer as D2Uni (halts)
//                                              | 53 ClearCaches         nothing: pictures are keyed by content
//
// ---- the stream
//
// A single-producer single-consumer ring in shared memory (Src/wgStream.cpp). The header is 64
// bytes of 32-bit words: head (bytes written, free running), tail (bytes consumed), frames done on
// the GPU, reads done, device epoch (the page adds one when it lost its device: every picture and
// table is then sent again), ring bytes, frames shown, what the page wishes for (1 full colour,
// 2 places finer than a pixel), the mouse (x and y, 16 bits each). A record is {opcode, bytes
// including this header}, padded to 4 bytes and never split over the end:
//   0 wrap                                   the rest of the ring is unused
//   1 scene     width, height                the target's size, cleared
//   2 picture   layer, x, y, w, h, texels    two bytes a texel: palette index, coverage (0 none; a
//                                                                       tile: 1 + the column in its run)
//   3 table     row, rows, bytes             256 bytes a row
//   4 draws     count, runs, their ends, instances
//                                            20 words each (Src/wgStream.h); a run is a stretch put
//                                            the same way (Put, in the end's top two bits)
//   5 sync      x0, y0, x1, y1               copy the scene into the backdrop, where blends read
//   6 palette   256 words 0xAARRGGBB
//   7 frame     view x, y, w, h, scale mode, show the scene; counted when the GPU has finished it
//               record time, place (6 words)  (the place: WebGpu_Place's, kind 0 for none)
//   8 check     width, height, bytes         the software renderer's buffer for the next frame
//   9 submit    this frame                   submit before an atlas region or table row is reused. The
//                                            kept frame before can then not be drawn again; with a 1
//                                            nor can what was recorded of this one
//  10 read      address low, high            the scene's indices into memory, width bytes a row
//  11 bare      background                   a menu's full-screen picture has just been drawn: keep
//                                            the scene as it is, for the wide view's painting
//  12 world                                  the world is drawn, no panel or text yet: the page's
//                                            enhancements keep the scene as it is
//  13 held                                   the end of a picture that is not shown (a tick's own,
//                                            with frames drawn between ticks): only its check runs
//  14 mode      wishes                       those in use from here on
//  15 keep                                   the draws from here to 16 are a tick's, for the page to
//                                            draw at every refresh until the next tick's (web/kept.mjs)
//  16 kept      view x, y, w, h, scale mode, recording time in us, 1 it moves + 2 finer than a pixel,
//               mouse x, y, the edges tiles are cut to (left, right, bottom), the tick's time in ms (f64),
//               place (6 words)
//  17 lights    count, ambient, then 7 words a light
//                                            the room's own light (0 to 255), and the game's lights on
//                                            this picture: x, y, reach across and
//                                            down (game pixels in eighths), red | green << 8 | blue << 16 |
//                                            owner's unit type << 24, an id, gamma (web/lights.mjs)
//
// A video's pictures do not come through the ring: the software driver presents them into
// WebHost.cpp's mailbox, which the page's renderer takes while the ring is silent.
//
// The game never has more than two frames unfinished on the GPU, and waits rather than grow.
//
// Eviction: pictures go into the current atlas layer, shelf by shelf. When it is full the next
// layer is taken, in turn, and everything in it is forgotten. Table rows are handed out in order;
// when they run out all are forgotten.
#pragma once

#if defined(__EMSCRIPTEN__)

#include <stdint.h>

struct D2RendererFunctionsStrc;

// D2gfx selects this unless the page asks for the software renderer (D2_WEBGPU, which the page sets).
D2RendererFunctionsStrc * D2WebGpu_Table();

// Around the game's drawing of its world; what is drawn outside is the interface. In the
// perspective view the software renderer draws no such world, so a check run gives it ours when
// the world is drawn and compares the rest.
extern "C" void WebGpu_WorldBegins(void);
extern "C" void WebGpu_WorldDrawn(void);

// The camera's place for the next frame sent, in eighths of a pixel. nKind 1: the world's at the
// picture's (0, 0); 2: the perspective view's, the ground under the world's middle, which stands
// nShift pixels right of the picture's. Only told where it is outdoors; the page's atmosphere lays
// its mist by it. nBeforeX, nBeforeY: from there to where it was at the tick before, for a kept frame.
extern "C" void WebGpu_Place(int32_t nX, int32_t nY, int32_t nKind, int32_t nShift, int32_t nBeforeX,
                             int32_t nBeforeY);

#endif
