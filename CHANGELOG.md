# Changelog

All notable changes to T.I.T.A.N. (Star Citizen flight helper). Versioning: first number = big changes, second = smaller changes, third = graphic changes and small patches.
The history before the public release (internal builds 0.x to 3.7.0) is in `archive/changelog/CHANGELOG-pre-1.0.0.md`.

## v1.0.1 (2026-12-12)

- Fix: armour pieces in the Blueprints and Database 3D viewer showed a default cube. Wearables are now exported with the gendered mesh (Male/Female) through StarBreaker's armour export, every exported model is checked (a placeholder box with fewer than 60 vertices is rejected and older cached boxes are deleted), and a clear message is shown when no real mesh exists.

## v1.0.0 (2026-12-12) – first public release

Everything built so far, as one release:

- **Dashboard** for a second screen (1920 x 1080, black-red "cyber brutalism" skin): flight, landing, G coach, systems, comms and log screens; runs in its own app window (F11 fullscreen, F10 borderless); also reachable from a phone or tablet.
- **T.I.T.A.N. voice**: harsh, deep combat-AI voice with a priority queue (alerts cut in, chatter waits). English and Italian (default Italian, switch in Setup). Landing callouts, warnings, mode changes, proximity.
- **Ship voice commands** (83) in English and Italian, with confirmations, "Titan" wake word, push-to-talk, editable `keybinds.json`.
- **G coach**, heart-rate and G-safe awareness; **landing attitude** from the D-BOX motion feed or HUD reading.
- **Flight logbook**, black box, ranks and medals, squad sharing.
- **AI brain**: ask T.I.T.A.N. questions with your own Anthropic API key.
- **Blueprints and Database** screens built from your own game files, with 3D viewer and "How to get it".
- **In-game overlay** (experimental): subtitles, alert toasts, landing cue.
- **Stream Deck** plugin and key layouts.
- **Setup screen**: first-run wizard with live health checks, Low power mode, Motion Setup for D-BOX rigs.
- **One-click updates** from this repository (Setup, Updates) and a **problem report** with scrubbed logs.
- Windows build with no Python needed and no console window.

Known limits: see the README. Tested on Windows by the author.
