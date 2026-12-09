# State

## Now
- MONOLITHUB 1.0.0: the Monolit Beatz plugin hub, a JUCE 8 desktop app for Windows, macOS and Linux. One
  window lists the plugins and installs, updates and removes them in the folders a DAW scans.
- **Nothing in the code is left for 1.0.0.** `VERSION` is `1.0.0`, `CHANGES.md` has its section, `build.yml`'s
  release path is wired, and `verify.sh` passes. The release is waiting on the owner: the steps, in order,
  with what proves each one, are `docs/RELEASE.md`. Start there.
- Not released yet: the repository has **no tag and no release**, so `hub.json`'s `hub` block is empty and the
  self-update is inert.
- The list is `hub.json` here, read from `raw.githubusercontent.com/elarmuzik1993/Monolithub/main/hub.json`.
  `catalog.json` holds what a human writes; `tools/hub_catalog.py` fills in version, date, notes, assets and
  download counts from the GitHub releases; `hub-catalog.yml` runs it every morning and commits the result.
- One plugin in it: Sledge Distortion (`elarmuzik1993/Distortion`, v2.5.0, 185 downloads), all three systems,
  section FX. SYNTHS, DRUMS and TOOLS stay hidden until something is in them.
- The look is the site's: `rgb(204, 0, 0)` on near-black, the M mark from the wordmark (recoloured once, into
  `res/`), Bebas Neue for headings, names, status and buttons, Inter for text. Both subset to Latin, ~290 KB.
- Verified 2026-12-09: 175 installer checks pass, the built app installed a release-shaped zip into a made-up
  home and then updated it 2.4.0 → 2.5.0, and `build.yml` came back green on Windows and Linux.

## Next
1. **Decide on PR #2** (`feat/combined-downloads`, open, mergeable, website downloads added to the hub's
   total). It also carries an app fix — `--catalog hub.json`, a relative path, was read as a web address — and
   a `verify.sh` UTF-8 fix for Windows. It waits on `monolitbeatz.com/api/downloads` serving `download_count`;
   without it the script keeps the GitHub count, so it is safe to merge either way. Merge before the tag to
   ship the path fix in 1.0.0, or after to tag exactly what was tested. Then re-verify on `main`.
2. **Owner: prove the Mac build, then tag.** `docs/RELEASE.md` steps 1–4: a manual Mac-only run of `build.yml`
   first (the Mac job has never run anywhere), then `v1.0.0`, then check the release carries six files, then
   `hub-catalog.yml` so `hub.json` names the version and older copies can update themselves.
3. **Owner, on a real machine:** install, update and remove Sledge Distortion once per system
   (`docs/RELEASE.md` step 5). Only Linux has been exercised, and only against a made-up archive — macOS
   `ditto`, the Windows Program Files question (UAC) and `pkexec` have never run.
4. **The website:** nothing links to MONOLITHUB yet. A line on `/distortion` is the cheapest way to make the
   hub worth having.
5. **Later:** code signing (unsigned today; the README says how to get past SmartScreen and Gatekeeper), and
   `hub.json` could move to `www.monolitbeatz.com/hub.json` — one constant in `Catalog.h`.

## Decisions
- The catalogue lives here, not on the website: the hub works without a website change, and the site keeps
  serving builds its own way (signed R2 links, which the hub cannot use).
- Downloads come from the GitHub releases, which are public and GPL-licensed. The site's download form stays
  the front door for people; the hub is the DAW-side path.
- VST3 and CLAP go into a `MONOLIT BEATZ` subfolder — every DAW scans it and the plugin folder stays tidy. AU
  and LV2 do not: macOS and many LV2 hosts only look right in their own folder.
- Sections exist even with one plugin, FX first: the first section always shows, so the row is never empty.
- A release is a tag, nothing more: `build.yml` builds and attaches the files, `hub-catalog.yml` publishes the
  version to every installed copy. The runbook is `docs/RELEASE.md`, kept in step with those two workflows.
- MPL-2.0, keeping P0RT4L's licence. MONOLITHUB is a rebuild of
  [P0RT4L](https://github.com/swtdr34mz-afk/P0RT4L) by swtdr34mz for this brand; README.md credits it.
- Bebas Neue has one weight and no lowercase, so strings drawn in it are written in capitals in the source.

## Known issues
- macOS is unbuilt and untested: `build.yml`'s Mac job runs only on a tag, a release, a manual run or a
  `mac`-labelled PR, and it has not run once. Prove it before tagging, not with the tag.
- `hub.json`'s `hub` block is empty until MONOLITHUB has a release, so the self-update is inert and no "a new
  MONOLITHUB is out" banner can appear. Correct, not a bug.
- `res/` can't be rebuilt here: `make_assets.py` needs the wordmark from the website repo; `res/` is committed.
