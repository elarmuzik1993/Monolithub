# Releasing MONOLITHUB

How a version of MONOLITHUB gets built, published and picked up by the copies already installed. Written for
whoever runs the next release, session or human. Every step says what it does, what proves it worked and what
to do when it doesn't.

The short version: prove the Mac build, tag, check the release has six files, refresh `hub.json`, smoke-test on
a real machine of each system.

## Before you start

- `bash scripts/verify.sh` passes on `main`. Nothing is done until it does.
- `main` is what you want to release: `git log origin/main -1` is the commit the tag will point at.
- `VERSION` holds the version without a `v` (`1.0.0`), `CHANGES.md` has a section for it and nothing left under
  `## Unreleased`.
- You can push a tag to `elarmuzik1993/Monolithub` and re-run its workflows.

## 1. Prove the Mac build first

The Mac job of `build.yml` does not run on a push: Mac runners are scarce, so it runs only on a tag, a release,
a manual run, or a pull request labelled `mac`. As of 1.0.0 it has **never run**, and `codesign`, `lipo`,
`ditto` and `packaging/macos/build_pkg.sh` have never been executed anywhere. A tag that fails there is a tag
you have to delete.

Run it on its own, from `main`, without tagging anything:

```bash
gh workflow run build.yml -R elarmuzik1993/Monolithub --ref main -f only_mac=true
```

Watch it, and fix what falls over before going on:

```bash
gh api "repos/elarmuzik1993/Monolithub/actions/runs?per_page=5" --jq '.workflow_runs[] | "\(.name) \(.event) \(.status) \(.conclusion) \(.html_url)"'
```

It must end `success` with `MONOLITHUB-<version>-macOS.zip` and `-macOS.pkg` under the run's artifacts. If
GitHub has no `macos-15-intel` free, run it again with `-f mac_runner=macos-15`. Skip this step only for a
release whose Mac job came back green on the previous one and whose diff touches no packaging.

## 2. Tag it

```bash
git switch main && git pull
git tag -a v1.0.0 -m "MONOLITHUB 1.0.0"
git push origin v1.0.0
```

The tag is the release. The push starts `build.yml`, which on all three systems configures, builds, runs the
installer tests, draws a picture of the window on Linux, packages, and attaches the files to the release
`v1.0.0`, creating it if it isn't there. The version in the file names comes from `VERSION`, not from the tag,
so the two must agree.

If the Mac job never got a runner, the `mac-fallback` job starts the Mac again on `macos-15` and puts its files
into the same release — that run finishes after the release already exists, which is expected.

## 3. Check the release

```bash
gh api repos/elarmuzik1993/Monolithub/releases/tags/v1.0.0 --jq '{tag: .tag_name, draft, assets: [.assets[].name]}'
```

Six files, the version in each name:

| File | From |
|---|---|
| `MONOLITHUB-1.0.0-Windows.zip` | the Windows job |
| `MONOLITHUB-1.0.0-macOS.zip` | the Mac job |
| `MONOLITHUB-1.0.0-macOS.pkg` | the Mac job |
| `MONOLITHUB-1.0.0-Linux.tar.gz` | the Linux job |

Write the release's text from `CHANGES.md`, and say the builds are unsigned, as README.md does. A release
missing its Mac files is a release nobody on a Mac can use: wait for `mac-fallback`, or run the manual Mac
build with `-f release_tag=v1.0.0` to add them afterwards.

## 4. Refresh `hub.json`

`hub.json`'s `hub` block carries the version and files of MONOLITHUB itself, and it is empty until a release
exists. Until it is refreshed, no installed copy knows a newer one is out — the self-update is inert.

```bash
gh workflow run hub-catalog.yml -R elarmuzik1993/Monolithub --ref main
```

`hub-catalog.yml` also runs by itself every morning at 06:41 UTC, so this only brings it forward. It reads the
releases, writes `hub.json` and commits it when something changed. Then confirm, on the file the app actually
reads:

```bash
curl -s https://raw.githubusercontent.com/elarmuzik1993/Monolithub/main/hub.json | python3 -I -c 'import json,sys; print(json.load(sys.stdin)["hub"])'
```

`version` must be the version you released and `files` must have `windows`, `mac` and `linux`. Nothing in
`hub.json` is ever written by hand: a wrong value is a bug in `tools/hub_catalog.py` or a missing asset in the
release, and `catalog.json`'s `hub.assets` is what matches a file to a system.

## 5. Smoke-test on a real machine

CI proves the app builds and that the installer handles made-up archives in a made-up home. It proves nothing
about the folders a real DAW scans. Once per system, with the release's own download:

1. Install Sledge Distortion. The DAW finds it where the card said it went.
2. Update it: install an older version by hand first, then let the hub update it. One copy afterwards, not two.
3. Remove it. Nothing of ours is left; nothing of anyone else's was touched.
4. FOLDERS shows the real paths, each one through `tilde()`.

Windows asks once for the right to write into Program Files (UAC); Linux asks through `pkexec` for a system
folder. Both are untested in a release build. On macOS the app is unsigned, so Gatekeeper will stop it first:
the README's steps get past it.

## 6. Hand the release off

Rewrite `.agents/STATE.md` as the repo stands after the release — the version that is out, what the smoke test
found, what is still untested — and commit it. Open `## Unreleased` in `CHANGES.md` for the next work.

## When a tag has to be taken back

A tag that built nothing usable, caught early, before anyone downloaded it:

```bash
gh api -X DELETE repos/elarmuzik1993/Monolithub/releases/<release_id>
git push --delete origin v1.0.0 && git tag -d v1.0.0
```

Then fix, and tag the same version again. Once a release has been out for a while, don't reuse its number:
raise `VERSION`, add a `CHANGES.md` section and release again. An installed hub decides whether to offer an
update by comparing versions, so a number that changed meaning is a number it gets wrong.
