#!/usr/bin/env bash
# The one verification command for this repo, the same one CI's build workflow runs.
#
#   bash scripts/verify.sh           full run: static checks, configure, build MONOLITHUBTests, run it
#   bash scripts/verify.sh --quick   SessionStart subset: static checks only, no network, silent when clean
#
# Exit 0 when everything passes, non-zero otherwise.
# BUILD_TYPE (default Release) and BUILD_DIR (default build) override the CMake settings.
# The first full run fetches JUCE 8 from GitHub, which takes a few minutes; later runs reuse it.

set -u
cd "$(dirname "$0")/.." || exit 1

BUILD_TYPE="${BUILD_TYPE:-Release}"
BUILD_DIR="${BUILD_DIR:-build}"
QUICK=0
[ "${1:-}" = "--quick" ] && QUICK=1
FAILED=0

pass() { [ "$QUICK" = 1 ] || echo "  ok    $1"; }
fail() { echo "  FAIL  $1"; FAILED=1; }

# Static checks: a few seconds, no network.

bad=""
for f in scripts/*.sh packaging/macos/*.sh; do
  [ -f "$f" ] || continue
  bash -n "$f" 2>/dev/null || bad="$bad $f"
done
[ -z "$bad" ] && pass "shell syntax" || fail "shell syntax:$bad"

py=""
for c in python3 python; do
  if command -v "$c" >/dev/null 2>&1 && "$c" -c "" >/dev/null 2>&1; then py="$c"; break; fi
done
if [ -n "$py" ]; then
  bad=""
  for f in tools/*.py; do
    [ -f "$f" ] || continue
    "$py" -I -m py_compile "$f" 2>/dev/null || bad="$bad $f"
  done
  [ -z "$bad" ] && pass "python syntax" || fail "python syntax:$bad"
  find tools -name __pycache__ -type d -prune -exec rm -rf {} + 2>/dev/null

  # hub.json is what every copy of the app reads: a broken one breaks the hub for everyone
  "$py" -I -c "
import json, sys
hub = json.load(open('hub.json', encoding='utf-8'))
cat = json.load(open('catalog.json', encoding='utf-8'))
assert hub.get('format') == 1, 'hub.json: format must be 1'
ids = {p['id'] for p in hub['plugins']} | {t['id'] for t in hub['tools']}
for item in cat['plugins'] + cat['tools']:
    assert item['id'] in ids, item['id'] + ' is in catalog.json but not in hub.json - run tools/hub_catalog.py'
    assert item.get('category', 'fx') in ('fx', 'synth', 'drum'), item['id'] + ': unknown category'
for p in hub['plugins']:
    assert p.get('name'), p['id'] + ': no name'
    for system, f in p.get('files', {}).items():
        assert system in ('windows', 'mac', 'linux'), p['id'] + ': unknown system ' + system
        assert f.get('url'), p['id'] + '/' + system + ': no url'
" 2>/tmp/verify-hub.$$ && pass "catalog.json and hub.json" || fail "catalog: $(cat /tmp/verify-hub.$$)"
  rm -f /tmp/verify-hub.$$

  if out=$("$py" -I tools/test_hub_catalog.py 2>&1); then
    pass "hub_catalog.py tests"
  else
    echo "$out" >&2
    fail "hub_catalog.py tests"
  fi
  find tools -name __pycache__ -type d -prune -exec rm -rf {} + 2>/dev/null
else
  echo "  SKIP  python checks (no python3)" >&2
fi

# The version is read by CMake, the workflow and the release file names.
grep -Eq '^[0-9]+\.[0-9]+\.[0-9]+$' VERSION \
  && pass "VERSION ($(tr -d ' \r\n' < VERSION))" || fail "VERSION must hold one x.y.z line"

# The app carries these; a missing one fails the build with a BinaryData error that says nothing useful.
bad=""
for f in fonts/BebasNeue.ttf fonts/Inter-Regular.ttf fonts/Inter-Medium.ttf fonts/Inter-Bold.ttf \
         res/logo.png res/icon.png LICENSE; do
  [ -s "$f" ] || bad="$bad $f"
done
[ -z "$bad" ] && pass "bundled files" || fail "missing or empty:$bad"

if [ "$QUICK" = 1 ]; then exit "$FAILED"; fi
[ "$FAILED" = 0 ] || exit 1

# Full run: the same build and test CI does.

echo "  ..    configure and build (the first run fetches JUCE)"
if cmake -B "$BUILD_DIR" -DCMAKE_BUILD_TYPE="$BUILD_TYPE" >/tmp/verify-build.$$ 2>&1 \
   && cmake --build "$BUILD_DIR" --config "$BUILD_TYPE" --target MONOLITHUBTests --parallel 4 >>/tmp/verify-build.$$ 2>&1; then
  pass "build MONOLITHUBTests"
else
  tail -30 /tmp/verify-build.$$ >&2
  fail "build MONOLITHUBTests"
fi
rm -f /tmp/verify-build.$$

tests=$(find "$BUILD_DIR" -type f \( -name MONOLITHUBTests -o -name MONOLITHUBTests.exe \) 2>/dev/null | head -1)
if [ -n "$tests" ]; then
  if out=$("$tests" 2>&1); then
    pass "installer tests: $(echo "$out" | tail -1)"
  else
    echo "$out" >&2
    fail "installer tests"
  fi
else
  fail "MONOLITHUBTests was not built"
fi

[ "$FAILED" = 0 ] && echo "verify: everything passed" || echo "verify: something failed"
exit "$FAILED"
