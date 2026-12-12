# T.I.T.A.N. – Star Citizen flight helper

**T**actical **I**ntelligence for **T**argeting **A**nd **N**avigation: a second-screen dashboard and spoken co-pilot for Star Citizen, driven by the game's telemetry stream (patch 4.10 and later). It shows your flight data, calls out landings and warnings in a cold, harsh voice (English or Italian), coaches you through G-forces, keeps a flight logbook, and can press ship keys for you by voice, text or Stream Deck.

> **Unofficial fan tool.** Not affiliated with, endorsed by or connected to Cloud Imperium Games or Roberts Space Industries. *Star Citizen*, *Roberts Space Industries* and all ship and game names are trademarks of their owners. This repository contains no game assets or game data. It reads data the game itself sends out and sends keyboard input only when you ask for a ship command.

## Download (Windows)

1. Go to **[Releases](../../releases/latest)** and download `TITAN-Flight-Helper-vX.Y.Z-windows.zip` (about 150 MB, built automatically by GitHub for every release).
2. **Unzip the whole folder** anywhere (Desktop is fine). Keep the `runtime` folder next to the `.exe` files. Do not run it from inside the zip.
3. Double-click **`TITAN Flight Helper.exe`** while Star Citizen runs with telemetry on. The dashboard opens in its own window. No Python needed.
4. Windows SmartScreen may warn about an unknown publisher: *More info, Run anyway*. The program is not code-signed.
5. First start downloads the two speech models (about 90 MB) and T.I.T.A.N.'s voice, then works offline.

`TITAN Demo (no game).exe` plays a recorded flight so you can try everything without the game.

## Updates

The app already points at this repository. When a new version is released, open **Setup (key 6) → Updates** and press **Update**. It downloads a small package, replaces the app files and restarts. Your settings, logbook and recordings stay in `%LOCALAPPDATA%\TITAN Flight Helper`. The previous version is kept and a **Go back** button restores it. If a release needs a full download (new runtime), the app tells you.

## Stream Deck plugin

Optional. Download **[`streamdeck/TITAN-streamdeck-v1.2.2.streamDeckPlugin`](streamdeck/TITAN-streamdeck-v1.2.2.streamDeckPlugin)** (use the *Download raw file* button), then double-click it with the Elgato Stream Deck app open. It installs the plugin and the TITAN profile (if the profile does not appear, also double-click [`streamdeck/TITAN-streamdeck-profile-v1.2.2.streamDeckProfile`](streamdeck/TITAN-streamdeck-profile-v1.2.2.streamDeckProfile)). The in-app updater does not touch the plugin, so grab a newer file from this folder when one is published.

## Setup in short

- Telemetry: turn on the game's telemetry stream (see the in-app Setup screen, key 6, which checks each part live).
- Second screen: press F11 in the T.I.T.A.N. window on the screen you want (1920 x 1080 layout). F10 toggles borderless.
- AI answers (optional): paste your own Anthropic API key in Setup. It stays on your PC.
- Voice commands and the "Titan" wake word: allow the microphone; Italian and English supported.
- Motion rigs: **`TITAN Motion Setup.exe`** is a one-time setup for the D-BOX motion feed (asks for administrator). It downloads D-BOX's own connector from d-box.com; nothing from D-BOX is shipped here.
- Blueprints / Database screens: build the catalog from your own `Data.p4k` (Setup → Blueprints). StarBreaker is downloaded when you do this.
- Slow PC: Setup → **Low power**.
- Problems: Setup → **Problem report** builds a zip with scrubbed logs you can attach to an issue.

## Known limits

- Tested on Windows by the author on a real PC. Different setups can still behave differently, so please report problems (Setup → Problem report).
- Telemetry has no pitch/roll angles; the attitude graph needs screen reading or the D-BOX motion feed.
- The in-game overlay is experimental (a grey square may show on some setups).
- Blueprints data comes from your own game files; coverage depends on the game version.
- The voices are English and Italian only.

## Licence

T.I.T.A.N. is released under the **GNU General Public License v3.0 or later** (see `LICENSE`), because the bundled Piper voice engine is GPL-3.0. Third-party components and their licences are listed in `THIRD-PARTY-NOTICES.md`. The source of the app is the plain Python and JavaScript in `runtime/app` inside the zip and in each update package; The Windows launcher source is in `source/windows-launcher/`.
