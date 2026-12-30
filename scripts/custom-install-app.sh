#!/usr/bin/env bash
# Build (unless --no-build), verify persistent signing, install to /Applications/Switchblade.app,
# register with LaunchServices, and launch (unless --no-launch).
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
cd "$ROOT"

DO_BUILD=1
DO_LAUNCH=1

while [ $# -gt 0 ]; do
  case "$1" in
    --no-build)  DO_BUILD=0; shift ;;
    --no-launch) DO_LAUNCH=0; shift ;;
    -h|--help)
      echo "usage: scripts/custom-install-app.sh [--no-build] [--no-launch]"
      echo "  Builds .build/Switchblade.app (unless --no-build), verifies it is not ad-hoc signed,"
      echo "  replaces /Applications/Switchblade.app via ditto, refreshes LaunchServices, and launches it."
      exit 0
      ;;
    *)
      echo "custom-install-app.sh: unknown option: $1" >&2
      exit 2
      ;;
  esac
done

if [ "$DO_BUILD" = "1" ]; then
  "$ROOT/scripts/build.sh"
fi

SRC_APP="$ROOT/.build/Switchblade.app"
DST_APP="/Applications/Switchblade.app"

if [ ! -d "$SRC_APP" ]; then
  echo "custom-install-app.sh: missing $SRC_APP; run ./scripts/build.sh first." >&2
  exit 1
fi

CODESIGN_INFO="$(codesign -dv "$SRC_APP" 2>&1 || true)"
if grep -Fq "Signature=adhoc" <<< "$CODESIGN_INFO"; then
  echo "custom-install-app.sh: refusing to install ad-hoc signed $SRC_APP (breaks macOS TCC grants)." >&2
  echo "Run ./scripts/bootstrap.sh once to create the persistent local signing certificate, then rebuild." >&2
  exit 1
fi

if ! grep -Fq "Identifier=" <<< "$CODESIGN_INFO"; then
  echo "custom-install-app.sh: $SRC_APP does not appear to be code-signed." >&2
  echo "Run ./scripts/bootstrap.sh once and rebuild with ./scripts/build.sh." >&2
  exit 1
fi

pkill -x switchblade 2>/dev/null || true
sleep 0.3

rm -rf "$DST_APP"
ditto "$SRC_APP" "$DST_APP"

/System/Library/Frameworks/CoreServices.framework/Frameworks/LaunchServices.framework/Support/lsregister -f "$DST_APP" >/dev/null 2>&1 || true

echo "installed $DST_APP"
if [ "$DO_LAUNCH" = "1" ]; then
  open -a "$DST_APP"
  echo "launched $DST_APP"
fi
