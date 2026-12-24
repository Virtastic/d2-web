# D2Uni

The software renderer: it draws the 8-bit frame, and `sdlCore.cpp` hands it to the page. It is the reference the WebGPU
renderer (`Source/D2WebGpu`) is checked against, pixel by pixel, and shares its settings and drawing slots with it. The
page uses it only when asked with `-software`.
