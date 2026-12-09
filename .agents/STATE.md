# State

## Now
- MONOLITHUB 1.0.0: the Monolit Beatz plugin hub, a JUCE 8 desktop app for Windows, macOS and Linux. One
  window lists the plugins and installs, updates and removes them in the folders a DAW scans.
- **Nothing in the code is left for 1.0.0**: `VERSION` is `1.0.0`, `CHANGES.md` has its section, `build.yml`'s
  release path is wired, `verify.sh` passes. No tag or release exists yet; `docs/RELEASE.md` is the runbook.
- The list is `hub.json` here, read from `raw.githubusercontent.com/elarmuzik1993/Monolithub/main/hub.json`:
  `catalog.json` is what a human writes, `tools/hub_catalog.py` fills in version, date, notes, assets and
  counts from the GitHub releases, `hub-catalog.yml` runs it every morning and commits the result.
- One plugin: Sledge Distortion (`elarmuzik1993/Distortion`, v2.5.0, 185 downloads), all three systems, in FX.
- The look is the site's: `rgb(204, 0, 0)` on near-black, the M mark in `res/`, Bebas Neue for headings, names,
  status and buttons, Inter for text. Both fonts subset to Latin, ~290 KB.
- Verified 2026-12-09: 175 / 175 installer checks pass. SYNTHS, DRUMS and TOOLS stay hidden while empty.

## Next
1. **Decide on the combined-downloads work** (`git log --oneline origin/main..origin/feat/combined-downloads`
   says whether it is still out): the website's downloads in each card's total, a fix for a relative
   `--catalog` path read as a web address, a Windows UTF-8 fix in `verify.sh`. It waits on
   `monolitbeatz.com/api/downloads` but degrades to GitHub's count, so the tag can come before or after.
2. **Owner: prove the Mac build, then tag.** `docs/RELEASE.md` steps 1–4 — a Mac-only run of `build.yml`
   first (that job has never run), then `v1.0.0`, its six files, then `hub-catalog.yml`.
3. **Owner, on a real machine** (step 5): install, update and remove Sledge Distortion once per system. Only
   Linux has been exercised, and only against a made-up archive.
4. **The website:** nothing links to MONOLITHUB yet; a line on `/distortion` is the cheapest fix.
5. **Later:** code signing (unsigned today; the README has the SmartScreen and Gatekeeper steps). `hub.json`
   could move to `www.monolitbeatz.com/hub.json` — one constant in `Catalog.h`.

## Decisions
- The catalogue lives here, not on the website: the hub works without a website change, and the site keeps
  serving builds its own way (signed R2 links the hub cannot use, so the hub takes the public GitHub releases).
- VST3 and CLAP go into a `MONOLIT BEATZ` subfolder every DAW scans; AU and LV2 do not, as macOS and many LV2
  hosts only look in their own folder.
- Sections exist even with one plugin, FX first: the first section always shows, so the row is never empty.
- A release is a tag, nothing more: `build.yml` attaches the files, `hub-catalog.yml` tells installed copies.
- MPL-2.0, keeping the licence of [P0RT4L](https://github.com/swtdr34mz-afk/P0RT4L) by swtdr34mz, which this
  is a rebuild of; README.md credits it.
- Bebas Neue has one weight and no lowercase, so strings drawn in it are written in capitals in the source.

## Known issues
- macOS is unbuilt and untested: `build.yml`'s Mac job runs only on a tag, a release, a manual run or a
  `mac`-labelled pull request, and has never run. Prove it before tagging, not with the tag.
- A full `verify.sh` needs JUCE's X11 and freetype dev packages (`build.yml`'s `LINUX_DEPS`) installed in the
  container first; `--quick` needs none of them. `hub.json`'s empty `hub` block is correct until a release.
- `res/` can't be rebuilt here: `make_assets.py` needs the wordmark from the website repo; `res/` is committed.
