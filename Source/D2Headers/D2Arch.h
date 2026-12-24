// What a build is for. The game is built for the browser (wasm64); the servers and the tests for
// Linux on x86-64 or ARM64. All are 64-bit and little-endian. D2_OS_WEB marks what the browser
// build does its own way.
#pragma once

#if defined(__EMSCRIPTEN__)
#define D2_OS_WEB 1
#elif !defined(__linux__)
#error "D2Arch.h: OpenD2 builds for the browser (Emscripten) and for Linux"
#endif

#if !defined(__wasm64__) && !defined(__x86_64__) && !defined(__aarch64__)
#error "D2Arch.h: unsupported architecture (expected wasm64, x86-64 or ARM64)"
#endif
