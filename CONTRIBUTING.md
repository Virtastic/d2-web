# Contributing

Thanks for helping. A few rules:

- **Never commit Blizzard's content**: no MPQs, programs, extracted art, sound or tables. `.gitignore` and
  `tools/leak-check.sh` stop the common ones; look at your diff anyway.
- **Diablo II 1.14d is the reference.** Where behaviour is unclear, do what the original game does, and say in the pull
  request how you checked. Where the code leaves it on purpose, a comment says so.
- **Built for the browser.** The game is the WebAssembly build, drawn with WebGPU. The servers are the only native
  programs.
- One fix or feature per pull request, and comments that say what the code does and why.

## Before you open a pull request

1. Build the game, and the servers if you touched them: [docs/building.md](docs/building.md).
2. Run the tests that cover your change: [docs/testing.md](docs/testing.md). `node --test web/*.test.mjs
   web/door/*.test.mjs` takes a few seconds and needs no game files.
3. Play it. `web/drive.mjs` runs a script through the browser build without a window and reports errors.

Turn the checks on in your clone with `git config core.hooksPath tools/hooks`.

You need no write access: fork, branch, push to your fork, and open the pull request against `main`. For anything
bigger than a small fix, open an issue first, so that we agree on the approach.

A bug report says what you did, what you expected, what happened, and which browser and graphics card you have.

Questions: [Discord](https://discord.gg/PzFfDkbSue). Security problems: [SECURITY.md](SECURITY.md).
