T.I.T.A.N. FLIGHT HELPER, Windows

1. Unzip this whole folder anywhere (Desktop is fine). Keep "runtime" next to the .exe files.
2. Double-click "TITAN Flight Helper.exe" while Star Citizen runs (telemetry on).
   The dashboard opens in its own window (not a browser tab).
   F11 = fullscreen on the screen it is on, F10 = borderless on/off; the window position is
   remembered and closing the window stops the helper. Phone, tablet and Stream Deck still
   connect to http://127.0.0.1:8780 (start with --browser to use your normal browser instead).
   No Python or pip needed. The first start downloads the two speech models (about 90 MB)
   and T.I.T.A.N.'s voice; after that it works offline.
3. "TITAN Demo (no game).exe" plays a recorded flight, to try everything without the game.
4. "TITAN Motion Setup.exe": one-time setup of the D-BOX motion feed (asks for administrator).

NO BLACK WINDOW
T.I.T.A.N. runs without a black console window. Its output is saved in
  %LOCALAPPDATA%\TITAN Flight Helper\logs   (console.log and titan.log; both go into the problem report).
If it stops with an error, a message box shows the last lines. To watch the console live while
troubleshooting, double-click "TITAN Console (troubleshooting).exe" (or add --console to a shortcut).
"TITAN Motion Setup.exe" always keeps its window (it needs it for the administrator prompt).

Your settings, API key, logbook and recordings live in
  %LOCALAPPDATA%\TITAN Flight Helper
so you can delete or replace this folder for a new version without losing them.
Settings and logbook of an older zip version are copied there the first start.

Slow PC? Setup screen (key 9), "Low power" button. Or add --low-power after the .exe name
in a shortcut.
Windows SmartScreen may warn about an unknown publisher: More info, Run anyway.

If a window tells you to run "python -m flighthelper.motion_setup ...": do not, there is no system Python needed.
Double-click "TITAN Motion Setup.exe" instead (same thing, uses the bundled runtime).

APP WINDOW
T.I.T.A.N. opens in its own window (not a browser tab), with its own taskbar icon.
F11 = fullscreen on the screen it is on (use this on your second screen). F10 = no title bar on/off.
It remembers position and size. Closing the window stops the helper.
If the window cannot open, it tries Edge/Chrome app mode, then your normal browser.
Add --browser to the shortcut to always use the normal browser. The old address
http://127.0.0.1:8780 still works for a phone or Stream Deck.
