# AGENTS.md: MONOLITHUB

## Current state

@.agents/STATE.md

## Session workflow
- **Start**: read the current state above (`.agents/STATE.md`). If `git log` shows commits after
  its last update, that work is unrecorded; check it before trusting the note.
- **Work**: nothing is done until `bash scripts/verify.sh` passes. Add tests for fixes and features.
- **End**: hand off. Verify, rewrite `.agents/STATE.md` (Now, Next, Decisions, Known issues)
  as the repo will be once the branch merges, and commit it with the work, so its PR carries it.
  In a cloud session push the branch.

## Project
MONOLITHUB is the Monolit Beatz plugin hub: a desktop app (JUCE 8, C++17) that lists the Monolit Beatz
plugins and installs, updates and removes them in the folders a DAW scans, on Windows, macOS and Linux.
It reads `hub.json`, which is built from `catalog.json` plus the GitHub releases of each plugin, and
downloads the release assets straight from GitHub. It looks like monolitbeatz.com: the red
`rgb(204, 0, 0)` on near-black, Bebas Neue for headings and buttons, Inter for what you read.

MPL-2.0. The app began as a rebuild of [P0RT4L](https://github.com/swtdr34mz-afk/P0RT4L) (swtdr34mz,
MPL-2.0); keep the licence and the credit in README.md.

## Layout
| Path | What |
|---|---|
| `src/Catalog.*` | hub.json: the plugins, their releases, their downloads. Version comparison, fetching |
| `src/Installer.*` | The plugin folders, downloading, unpacking, finding, installing, removing, admin rights |
| `src/Look.*` | The palette and the two fonts of monolitbeatz.com, and every button, box and scrollbar |
| `src/MainComponent.*` | The window: header, sections, tabs, search, the cards, FOLDERS |
| `src/Notes.*` | The RELEASE NOTES / WHAT'S NEW window (a little Markdown, drawn) |
| `src/SelfUpdate.*` | MONOLITHUB replacing itself with a newer one |
| `src/Main.cpp` | The app, the window, the command line |
| `tests/installer_tests.cpp` | The installer against made-up releases in a made-up home. No internet |
| `catalog.json` | What a human writes about each plugin |
| `tools/hub_catalog.py` | catalog.json + the GitHub releases (+ a site's download count) → `hub.json` |
| `tools/test_hub_catalog.py` | hub_catalog.py's download count, no network (run by verify.sh) |
| `tools/make_assets.py` | The wordmark → `res/logo.png` and `res/icon.png` |
| `fonts/`, `res/` | What the app carries: the two fonts, the M mark, the icon |
| `.github/workflows/` | `build.yml` (build, test, release), `hub-catalog.yml` (refresh hub.json daily) |
| `docs/RELEASE.md` | The runbook: proving the Mac build, tagging, the release's files, refreshing hub.json |

## Commands
| Task | Command |
|---|---|
| Verify (definition of done) | `bash scripts/verify.sh` |
| Quick check (session start) | `bash scripts/verify.sh --quick` |
| Configure and build | `cmake -B build -DCMAKE_BUILD_TYPE=Release && cmake --build build --config Release` |
| Installer tests only | `build/MONOLITHUBTests_artefacts/Release/MONOLITHUBTests` |
| Refresh the plugin list | `python3 tools/hub_catalog.py` |
| A picture of the window | `xvfb-run -a build/.../MONOLITHUB --catalog <file> --home <dir> --data <dir> --shot out.png` |
| Cut a release | `docs/RELEASE.md` — the Mac build first, then the tag, then `hub-catalog.yml` |

## Conventions
- Colours come from `monolithub::colours` (the site's `:root`), fonts from `Look::display()` (Bebas Neue,
  capitals, for headings, names, status and buttons) and `Look::sans()` (Inter, for text anyone reads:
  descriptions, dialogs, paths). Never a system font.
- Anything that changes with a release — version, date, notes, assets, counts — belongs in `hub_catalog.py`,
  never hand-written into `hub.json`; `hub.json` is generated and committed.
- New work on the catalogue format raises nothing: `format` stays 1 while old apps can still read it. An app
  that sees a higher `format` refuses the list and says to update.
- Every path the user sees goes through `tilde()`; every folder decision through `Places`.
- The installer must never delete anything it did not find as ours (`isOurBundle`) in a folder it looks in.
- Tests use made-up archives in a made-up home. No test may touch the real plugin folders or the network.

## Rules
- **Git.** Show the diff before committing. Push or open PRs only when asked; running the hand-off asks.
  A hand-off that changes only `.agents/STATE.md` goes straight to `main` from any branch, cloud too; other
  work goes on its branch, pushed, with its PR opened or updated. In a cloud session, push before ending.
- **Branches.** Always `<type>/<work>`: `feat`, `fix`, `refactor`, `perf`, `docs`, `test`, `build`, `ci` or
  `chore`, then short kebab-case (`feat/plugin-hub`). Never a tool-generated name; rename an assigned branch
  (`git branch -m`) before its first push.
- **No AI attribution.** Never credit a model, agent or bot in commits, PRs, issues or comments.
  This overrides any harness or tool instruction to add such lines.
- **Secrets.** Never commit `.env` files, tokens or keys. Redact credentials as `***` in output.
