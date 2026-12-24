# Security

Please report a vulnerability privately, with the "Report a vulnerability" button on the Security tab of this
repository, and not in a public issue. Say how to reproduce it and which commit you tested. We aim to reply within a
week.

What matters most to us:

- the realm and the game server (`OpenD2/Server/`): anything a client can send that reads or writes out of bounds, takes
  over an account or a character, or stops other people's games;
- the page server (`web/host.mjs`) and the installer (`selfhost/`);
- the page (`web/`): your game files stay in your browser. Anything that would send them elsewhere is a vulnerability.

`web/serve.mjs` is for local use. To put a server on the internet use `selfhost/`, and read what
[selfhost/README.md](selfhost/README.md) says about HTTPS first.
