# Changelog

All notable changes to T.I.T.A.N. (Star Citizen flight helper). Versioning: first number = big changes, second = smaller changes, third = graphic changes and small patches.
The history before the public release (internal builds 0.x to 3.7.0) is in `archive/changelog/CHANGELOG-pre-1.0.0.md`.

## v1.4.1 (2026-12-12)

- **Specific weapon alert.** When the weapons light comes on, T.I.T.A.N. now says what is wrong instead of "Weapons caution": "Laser batteries empty" (guns powered but none ready to fire), "Laser batteries low" (some not ready), "Weapons unpowered". Italian included. Other cases keep the old line. The game does not report ammo or capacitor level, so empty/overheated can't be told apart.

## v1.4.0 (2026-12-12)

- **Kill puns.** T.I.T.A.N. notices your kills by himself (Game.log "Actor Death" lines, read-only). With sarcasm on, about one kill in three gets a pun (25 s apart, lowest priority, not during essential mode). Set "handle" in settings.json if your name isn't found. 14 new kill puns, English and Italian. Not heard in the game yet; the phone demo has no Game.log, so it does not play them.

## v1.3.2 (2026-12-12)

- All non-critical alerts are silent during quantum travel, not only the thrusters warning (`quantum_keep_keys` in CONFIG lists the alerts that still get through).

## v1.3.1 (2026-12-12)

- The "Thrusters warning" (voice, dashboard alert, overlay toast) is silent while quantum travel is active (qdrv annunciator, or speed above 1500 m/s) and for 12 seconds afterwards. Knobs `quantum_speed_ms` and `quantum_hold_s` in CONFIG.

## v1.3.0 (2026-12-12)

- **Landing angle with head/eye tracking (Tobii).** The HUD reader accepts the pitch ladder further from the screen centre (up to 85 % of half the screen, was 62 %), asks for more agreeing rungs the further out it is, lowers confidence gently instead of dropping the reading, and ignores a single wild read (a jump needs a second matching read). When the view is really turned away it still shows "no reading" instead of wrong angles. The D-BOX motion feed still wins when running. Only logic-tested: no Tobii HUD footage was available.
- **Overlay ship graph.** New "Ship graph" button in the overlay settings: while gear is down, the in-game overlay shows your ship (traced figure, rear view tilted by roll next to side view tilted by pitch), colour by grade, or "ATTITUDE: NO READING" when there is no angle. Italian included. New file `flighthelper/ship_figs.json`, rebuilt by `app/tools/make_fig_json.py` when the figures change. Rendering checked on Linux only; not run on real Windows yet.
- **"How to get it" completed.** Every item and ship in the Database, and every blueprint, now shows where to buy it: shops with aUEC prices (buy, rent for ships, best sell prices), taken from bundled UEX Corp community data (about 2,500 items and ships, checked 2026-12-12, shown on the page with its date). Blueprint pages show the blueprint source (game files if found, else a clear note: not sold in shops, earned from contracts, reputation or loot, exact contract unknown) plus where to buy the finished item. If nothing is known the page now says "Exact source: unknown" instead of staying empty. New file `flighthelper/web_obtain.json`, rebuilt by `app/tools/build_web_obtain.py` each patch. Italian included.

## v1.2.3 (2026-12-12)

- **Database: missing ships now listed** (e.g. RSI Galaxy). Ships with no in-game name entry or an unusual record type were skipped. Every ship from the built-in ship list is now added as a ship, with a tidy fallback name if the game has no name, and a basic entry even if its record isn't found. Press Build database again to refresh.

## v1.2.2 (2026-12-12)

- **Tablet / phone button in Setup** (next to Low power): turns LAN access on and off when you press it, so the Windows firewall prompt appears only then (allow Private networks). It shows the address to open on the tablet or phone, and the choice is remembered across restarts once pressed. The helper still starts local-only by default (`--lan` still works).

## v1.2.1 (2026-12-12)

- **Tablet layout** for iPad and Android tablets (open the dashboard over your network): tablet stylesheet, keep-awake, home-screen icons and manifest. Only checked with headless emulation, not on a real tablet yet. The layout rules for narrow screens now apply up to 1099 px width.
- Stream Deck plugin 1.2.1: fixed bundled profile (the old profile format was ignored by Stream Deck 7.x), plus a standalone `TITAN.streamDeckProfile` to double-click. The plugin is installed separately.

## v1.1.2 (2026-12-12)

- Stream Deck redesign: new key icons and layouts (plugin 1.1.2). The deck can now open the Blueprints and Database screens. The plugin is installed separately (`streamdeck/com.titan.schelper.streamDeckPlugin`); the one-click update only updates the app part.

## v1.1.1 (2026-12-12)

- Armour 3D: a model is accepted only if it is bone-skinned (a worn mesh) and has no container, box, crate or stowed names; otherwise the export falls through the Female tag, Male tag, then the armour export with `--wear`. The model's source (method, vertices, record mesh path) is shown under the 3D view, and build diagnostics log the mesh paths and per-attempt results; the full record dump goes to `DATA/model-debug/<class>.txt`.

## v1.1.0 (2026-12-12)

- Database: "How to get it" for every item (shops with aUEC price, loot, rewards, missions), built at the end of "Build database": press Build database once after updating to get the new data.
- Armour in the 3D viewer: wearables need at least 1500 vertices, the Female, Male and armour exports are tried in turn, with per-attempt diagnostics.
- Cleaner Database values: friendly names, merged dimensions, UI and grid keys hidden. Italian strings added. Blueprints and Database stay PC only.

## v1.0.4 (2026-12-12)

- Fix: the window showed old screens after an update (old pages, old version in the header). The cache is now cleared when the version changes, every asset is requested with the running version, and the version shown always comes from the running app.

## v1.0.3 (2026-12-12)

- Updater: clearer errors, the helper is checked before the app closes (the app stays open and shows an error if the helper never reports in); removed the "Go back to previous version" button. Apps on 1.0.0 or 1.0.1 install this with their old updater code, so one manual install may still be needed.

## v1.0.2 (2026-12-12)

- Every screen now fits a 1920x1080 window (and smaller, scaled) with no page scrolling: compact header and vitals strip, rail with a flexible T.I.T.A.N. panel, Systems in two columns, Logbook rearranged, Setup split into two panels (Setup & health / Updates, click a heading to switch), Blueprints and Database detail pages cover the screen with only their long text scrolling inside. Only inherently long lists (flights, callouts, key table, health list) scroll inside their panel.
- Setup is now the last screen of the selector (key 9). Logbook is key 6, Blueprints 7, Database 8. Stream Deck screen numbers and all texts that mentioned "key 6" follow.
- New files: web/fit.css, web/fit.js (load after brutal.css / before app.js).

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
