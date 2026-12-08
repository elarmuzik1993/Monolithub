# State

## Now
- MONOLITHUB 1.0.0: the Monolit Beatz plugin hub, a JUCE 8 desktop app for Windows, macOS and Linux.
  One window lists the plugins and installs, updates and removes them in the folders a DAW scans.
- The list is `hub.json` in this repo, read from
  `https://raw.githubusercontent.com/elarmuzik1993/Monolithub/main/hub.json`. `catalog.json` holds what a
  human writes; `tools/hub_catalog.py` fills in version, date, notes, assets and download counts from the
  GitHub releases; `hub-catalog.yml` runs it every morning and commits the result.
- One plugin in the catalogue: Sledge Distortion (`elarmuzik1993/Distortion`, v2.5.0, 185 downloads),
  Windows/macOS/Linux, section FX. Sections SYNTHS, DRUMS and TOOLS stay hidden until something is in them.
- The look is the site's: `rgb(204, 0, 0)` on near-black, the M mark from the wordmark (recoloured once,
  into `res/`), Bebas Neue for headings, names, status and buttons, Inter for text. Both fonts are subset
  to Latin and carried in the app (~290 KB).
- Verified 2026-12-08 on Linux (cloud): 175 installer checks pass, and the app really installed a
  release-shaped zip into a made-up home, then updated it 2.4.0 → 2.5.0 and replaced the bundle.

## Next
1. **Owner, first release:** tag `v1.0.0` and push the tag. `build.yml` builds Windows, macOS and Linux and
   puts the three downloads into the release. The Mac job only runs on a tag, a release or a PR labelled
   `mac`. Then re-run `hub-catalog.yml`, so `hub.json`'s `hub` block carries the version and files and older
   copies can update themselves.
2. **Owner, on a real machine:** install, update and remove Sledge Distortion once per system. Only Linux has
   been exercised here, and only against a made-up archive — the real macOS `ditto` path, the Windows
   Program Files question (UAC) and pkexec have never run.
3. **The website:** nothing links to MONOLITHUB yet. A line on `/distortion` ("get it, and every update, in
   MONOLITHUB") is the cheapest way to make the hub worth having.
4. **Later:** move `hub.json` to `https://www.monolitbeatz.com/hub.json` (one constant in `Catalog.h`, plus
   serving the file) if raw.githubusercontent ever rate-limits or caches badly.
5. **Later:** code signing. The app is unsigned, so Windows SmartScreen and macOS Gatekeeper both complain
   once; the README says how to get past it.

## Decisions
- The catalogue lives in this repository, not on the website: the hub works without a website change, and the
  website keeps serving plugin builds its own way (signed R2 links, which the hub cannot use anyway).
- The downloads come from the GitHub releases, which are public and GPL-licensed. The site's free-download
  form stays the front door for people; the hub is the DAW-side path.
- VST3 and CLAP go into a `MONOLIT BEATZ` subfolder. Every DAW scans it, and the plugin folder stays tidy.
  AU and LV2 do not: macOS and many LV2 hosts only look right in their own folder.
- Sections exist even with one plugin, and FX is first because that is where the plugins are: the first
  section always shows, so the row is never empty.
- MPL-2.0, keeping P0RT4L's licence. MONOLITHUB is a rebuild of
  [P0RT4L](https://github.com/swtdr34mz-afk/P0RT4L) by swtdr34mz for this brand: the hub idea, the handling
  of the plugin folders and the catalogue's shape come from there. README.md credits it.
- Bebas Neue has one weight and no lowercase, so every string drawn in it is written in capitals in the
  source. Paths, descriptions and dialogs use Inter, which keeps their case.

## Known issues
- No CI run yet: `build.yml` has never been executed, so Windows and macOS are unbuilt and untested.
- `hub.json`'s `hub` block is empty (`version: ""`, no files) until MONOLITHUB has its first release, so the
  self-update is inert and no "a new MONOLITHUB is out" banner can appear. That is correct, not a bug.
- `tools/make_assets.py` takes the wordmark's path as an argument; it lives in the website repository
  (`images/logo.png`), so the assets cannot be regenerated from this repo alone. `res/` is committed.
- The window is fixed at 1180×860 for `--shot`, so the README picture has empty space under a one-plugin list.
