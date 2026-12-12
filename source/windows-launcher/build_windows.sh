#!/usr/bin/env bash
# Build the Windows folder "TITAN Flight Helper" from an app/ folder, on Linux or Mac.
# usage: build_windows.sh <app dir> <out dir> <version>
# Needs: python3 + pip, curl, unzip, zip, x86_64-w64-mingw32-gcc (apt install gcc-mingw-w64-x86-64).
# Downloads (cached in ~/.cache/titan-win): Python 3.13 for Windows (nuget) and the Windows wheels.
set -euo pipefail
APP=$(realpath "$1"); OUT=$(realpath -m "$2"); VER=$3
HERE=$(cd "$(dirname "$0")" && pwd); CACHE=${TITAN_WIN_CACHE:-$HOME/.cache/titan-win}
PYV=3.13.17
mkdir -p "$CACHE/wheels" "$OUT"
[ -f "$CACHE/python.nupkg" ] || curl -sL -o "$CACHE/python.nupkg" "https://api.nuget.org/v3-flatcontainer/python/$PYV/python.$PYV.nupkg"
pip download -q --dest "$CACHE/wheels" --platform win_amd64 --python-version 3.13 --implementation cp --only-binary=:all: \
  -r "$HERE/requirements-windows.txt" 2>&1 | tail -2
# native app window: pywebview + WebView2 loader (pip resolves its macOS/Linux extras badly, so --no-deps)
pip download -q --no-deps --dest "$CACHE/wheels" --platform win_amd64 --python-version 3.13 --implementation cp --only-binary=:all: \
  -r "$HERE/requirements-window.txt" 2>&1 | tail -2
[ -d "$CACHE/pt" ] || { pip download -q --no-deps --no-binary=:all: proxy_tools -d "$CACHE/pt" && (cd "$CACHE/pt" && tar xzf proxy_tools-*.tar.gz --strip-components=1 --wildcards '*/proxy_tools'); }
R="$OUT/TITAN Flight Helper"; rm -rf "$R"; mkdir -p "$R/runtime"
T=$(mktemp -d); unzip -q "$CACHE/python.nupkg" 'tools/*' -d "$T"; cp -r "$T/tools/." "$R/runtime/"; rm -rf "$T"
rm -rf "$R/runtime"/{include,libs} "$R/runtime/Lib"/{test,idlelib,turtledemo,tkinter,ensurepip,lib2to3} "$R/runtime/DLLs"/{_tkinter.pyd,tcl*,tk*} 2>/dev/null || true
SP="$R/runtime/Lib/site-packages"; mkdir -p "$SP"
for w in "$CACHE"/wheels/*.whl; do unzip -q -o "$w" -d "$SP"; done
# no vosk/srt build needed on Windows (vosk imports srt): ship the tiny pure-python srt
[ -d "$SP/srt.py" ] || pip download -q --no-deps --no-binary=:all: srt -d "$CACHE/srt" 2>/dev/null && (cd "$CACHE/srt" && tar xzf srt-*.tar.gz --strip-components=1 --wildcards '*/srt.py' 2>/dev/null && cp srt.py "$SP/" ) || true
cp -r "$CACHE/pt/proxy_tools" "$SP/" 2>/dev/null || cp "$CACHE/pt/proxy_tools.py" "$SP/" 2>/dev/null || true
find "$SP" -name '__pycache__' -prune -exec rm -rf {} + ; find "$SP" -type d \( -name tests -o -name test \) -prune -exec rm -rf {} + 2>/dev/null || true
rm -rf "$SP"/*.dist-info/RECORD 2>/dev/null || true
mkdir -p "$R/runtime/app"
rsync -a --exclude __pycache__ --exclude settings.json --exclude 'logbook*.db' --exclude recordings --exclude models --exclude voices --exclude certs --exclude schema-cache.json "$APP/" "$R/runtime/app/"
cp "$HERE/launch.py" "$HERE/paths.py" "$R/runtime/app/flighthelper/" 2>/dev/null || true
# live/demo: GUI programs (no black console window; output goes to logs\console.log). motion keeps its console.
for m in live demo; do
  x86_64-w64-mingw32-gcc -O2 -mwindows -DUNICODE -D_UNICODE -DMODE="\"$m\"" "$HERE/launcher.c" "$HERE/icon.o" -o "$HERE/launcher-$m.exe" -s
done
x86_64-w64-mingw32-gcc -O2 -DUNICODE -D_UNICODE -DMODE="\"motion\"" "$HERE/launcher.c" "$HERE/icon.o" -o "$HERE/launcher-motion.exe" -s
x86_64-w64-mingw32-gcc -O2 -DUNICODE -D_UNICODE -DSHOWCON -DMODE="\"live\"" "$HERE/launcher.c" "$HERE/icon.o" -o "$HERE/launcher-console.exe" -s
cp "$HERE/launcher-live.exe"   "$R/TITAN Flight Helper.exe"
cp "$HERE/launcher-demo.exe"   "$R/TITAN Demo (no game).exe"
cp "$HERE/launcher-motion.exe" "$R/TITAN Motion Setup.exe"
cp "$HERE/launcher-console.exe" "$R/TITAN Console (troubleshooting).exe"
cp "$HERE/README-windows.txt" "$R/READ ME FIRST.txt"
echo "$VER" > "$R/runtime/app/VERSION"
echo "${TITAN_RUNTIME_LEVEL:-1}" > "$R/runtime/RUNTIME"   # raise when requirements-windows*.txt change (see make_update_package.py)
(cd "$OUT" && rm -f "TITAN-Flight-Helper-v$VER-windows.zip" && zip -q -r -9 "TITAN-Flight-Helper-v$VER-windows.zip" "TITAN Flight Helper")
du -sh "$R" "$OUT/TITAN-Flight-Helper-v$VER-windows.zip"
