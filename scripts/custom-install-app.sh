#!/usr/bin/env bash
# Compute fork version from the official upstream Git tag, build (unless --no-build),
# verify persistent signing, install to /Applications/Switchblade.app, refresh LaunchServices,
# and launch (unless --no-launch). Always restores src/build_info.blood so git stays clean.
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
cd "$ROOT"

DO_BUILD=1
DO_LAUNCH=1
PRINT_VERSION=0

while [ $# -gt 0 ]; do
  case "$1" in
    --no-build)      DO_BUILD=0; shift ;;
    --no-launch)     DO_LAUNCH=0; shift ;;
    --print-version) PRINT_VERSION=1; shift ;;
    -h|--help)
      echo "usage: scripts/custom-install-app.sh [--print-version] [--no-build] [--no-launch]"
      echo "  Computes <upstream-tag>-custom.<commits>+<sha> from the merged upstream Git tag,"
      echo "  builds .build/Switchblade.app with SWITCHBLADE_VERSION (restoring src/build_info.blood),"
      echo "  verifies persistent signing, replaces /Applications/Switchblade.app via ditto,"
      echo "  refreshes LaunchServices, and launches it."
      exit 0
      ;;
    *)
      echo "custom-install-app.sh: unknown option: $1" >&2
      exit 2
      ;;
  esac
done

compute_custom_version() {
  if [ -n "${SWITCHBLADE_VERSION:-}" ]; then
    printf '%s\n' "$SWITCHBLADE_VERSION"
    return 0
  fi

  local base_commit=""
  if git rev-parse --verify upstream/dev >/dev/null 2>&1; then
    base_commit="$(git merge-base HEAD upstream/dev 2>/dev/null || true)"
  fi
  if [ -z "$base_commit" ] && git rev-parse --verify upstream/production >/dev/null 2>&1; then
    base_commit="$(git merge-base HEAD upstream/production 2>/dev/null || true)"
  fi
  if [ -z "$base_commit" ]; then
    base_commit="$(git rev-parse HEAD)"
  fi

  local base_sha
  base_sha="$(git rev-parse --short=7 "$base_commit")"

  local exact_tag=""
  exact_tag="$(git describe --tags --exact-match --match 'v[0-9]*' "$base_commit" 2>/dev/null || true)"

  local base_ver=""
  local upstream_meta=""
  if [ -n "$exact_tag" ]; then
    base_ver="${exact_tag#v}"
    upstream_meta="$base_sha"
  else
    local near_tag=""
    near_tag="$(git describe --tags --abbrev=0 --match 'v[0-9]*' "$base_commit" 2>/dev/null || true)"
    if [ -n "$near_tag" ]; then
      base_ver="${near_tag#v}"
    elif [ -f "$ROOT/VERSION" ]; then
      base_ver="$(tr -d '[:space:]' < "$ROOT/VERSION")"
    else
      base_ver="0.1.0"
    fi
    upstream_meta="dev.$base_sha"
  fi

  local custom_rev
  custom_rev="$(git rev-list --count "${base_commit}..HEAD" --no-merges)"
  printf '%s-custom.%s+%s\n' "$base_ver" "$custom_rev" "$upstream_meta"
}

CUSTOM_VER="$(compute_custom_version)"

if [ "$PRINT_VERSION" = "1" ]; then
  printf '%s\n' "$CUSTOM_VER"
  exit 0
fi

if [ "$DO_BUILD" = "1" ]; then
  restore_build_info() {
    git checkout -- "$ROOT/src/build_info.blood" >/dev/null 2>&1 || true
  }
  trap restore_build_info EXIT
  echo "custom-install-app.sh: building version $CUSTOM_VER (channel=local)"
  SWITCHBLADE_VERSION="$CUSTOM_VER" SWITCHBLADE_BUILD_CHANNEL="local" "$ROOT/scripts/build.sh"
  restore_build_info
  trap - EXIT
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

echo "installed $DST_APP ($CUSTOM_VER)"
if [ "$DO_LAUNCH" = "1" ]; then
  open -a "$DST_APP"
  echo "launched $DST_APP"
fi
