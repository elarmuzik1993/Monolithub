<div align="center">

<img src="docs/images/window.png" alt="The MONOLITHUB window: the plugin list with Sledge Distortion" width="880">

# MONOLITHUB

**One window for every Monolit Beatz plugin.** It shows what is out, what you have, and what has an update
waiting — and installs, updates or removes each one with a single click.

by **[Monolit Beatz](https://monolitbeatz.com)**

![Platforms](https://img.shields.io/badge/platforms-Windows%20%7C%20macOS%20%7C%20Linux-343a40)
![Formats](https://img.shields.io/badge/installs-VST3%20%7C%20AU%20%7C%20LV2-cc0000)
[![License: MPL 2.0](https://img.shields.io/badge/License-MPL%202.0-cc0000.svg)](LICENSE)

</div>

---

## Download

[Releases](https://github.com/elarmuzik1993/Monolithub/releases/latest): `MONOLITHUB-<version>-Windows.zip`,
`MONOLITHUB-<version>-macOS.zip` (or the `.pkg` installer), `MONOLITHUB-<version>-Linux.tar.gz`.

## What it does

- Lists every Monolit Beatz plugin with its picture, its text and its newest version, straight from the
  [GitHub releases](https://github.com/elarmuzik1993/Distortion/releases).
- Shows for each one: **not installed**, **installed** (with the version) or an **update** waiting.
- **INSTALL**, **UPDATE**, **REMOVE**, and **UPDATE ALL** for everything at once.
- Installs into the folders every DAW looks into — on Windows the shared one, so you do not have to point your
  DAW anywhere:

  | | VST3 | AU | LV2 |
  |---|---|---|---|
  | Windows | `C:\Program Files\Common Files\VST3\MONOLIT BEATZ` | | |
  | macOS | `~/Library/Audio/Plug-Ins/VST3/MONOLIT BEATZ` | `~/Library/Audio/Plug-Ins/Components` | |
  | Linux | `~/.vst3/MONOLIT BEATZ` | | `~/.lv2` |

  Other folders can be chosen under **FOLDERS**. Windows asks once for the right to write into Program Files.
  Most DAWs scan these folders by themselves; if yours does not, add the folder in its plugin settings. A
  standalone app inside a download is not installed: the hub is for the DAW.
- Finds plugins you installed by hand, or with a plugin's own installer, and reads their version out of the
  bundle — so the hub takes over from there instead of leaving your DAW with two copies.
- **REMOVE** also finds copies in the system-wide folders (`C:\Program Files\Common Files\VST3`,
  `/Library/Audio/Plug-Ins/…`). Those need an administrator's permission: Windows asks (UAC), macOS asks for the
  password, Linux asks through pkexec.
- Sort by **newest**, **most downloaded** or **A – Z**; tabs for all, installed and updates; a search.
- **RELEASE NOTES** for every plugin, in the window; after an update it shows what is new since your version.
- Updates itself when a new MONOLITHUB is out. Works offline with the list from last time.

## Starting it the first time

MONOLITHUB is not code-signed yet, so your system asks once:

**Windows:** unpack the zip and double-click `MONOLITHUB.exe`. If "Windows protected your PC" comes up, click
**More info**, then **Run anyway**. Only the first time.

**macOS:** open the zip and drag `MONOLITHUB.app` into Applications. The first time, start it with
**right-click → Open** and click **Open** again in the window. If that is not offered (newer macOS): System
Settings → Privacy & Security → scroll down to MONOLITHUB and click **Open Anyway**. The `.pkg` installer takes
the same step.

**Linux:** unpack the `.tar.gz` and run `MONOLITHUB`. For an entry in the menu, copy `monolithub.desktop` into
`~/.local/share/applications/` and `monolithub.png` into `~/.local/share/icons/`.

## How it works

The list is [`hub.json`](hub.json) in this repository. `catalog.json` holds what a human writes — the name, the
text, the picture, the section — and `tools/hub_catalog.py` fills in the version, the date, the release notes,
the downloads and the download counts from each plugin's GitHub releases. A plugin with a `site_downloads`
address in `catalog.json` (Sledge Distortion: monolitbeatz.com's `/api/downloads`) also gets the website's own
download count added, so the hub shows one total; if the site doesn't answer, the last total stays. The workflow
[`hub-catalog.yml`](.github/workflows/hub-catalog.yml) runs it every morning and commits the result, so a plugin's
release reaches every hub within a day without anyone editing a file here. The downloads come straight from the
GitHub releases.

What the hub installed is noted in `installed.json` in its settings folder (Windows `%APPDATA%\MONOLITHUB`,
macOS `~/Library/Application Support/MONOLITHUB`, Linux `~/.config/MONOLITHUB`), together with the window's size
and the last list it saw.

Adding a plugin: put it in `catalog.json`, run `python3 tools/hub_catalog.py`, commit `hub.json`.

## Building

```
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
bash scripts/verify.sh        # the static checks, the build and the installer tests
```

JUCE 8 comes from GitHub (or `-DMONOLITHUB_JUCE_DIR=/path/to/JUCE`). On Linux: `libx11-dev libxext-dev
libxrandr-dev libxinerama-dev libxcursor-dev libxcomposite-dev libxrender-dev libfreetype-dev
libfontconfig1-dev libcurl4-openssl-dev`.

For testing, the app takes `--catalog <url or file>` (a file absolute or relative to where it starts), `--home <folder>` (a made-up home for the plugin folders),
`--data <folder>`, `--install ID,ID` and `--shot picture.png` (a picture of the window, then it quits).

Releasing: raise `VERSION`, write the notes in `CHANGES.md`, tag `v<version>` and push the tag. The build
workflow puts the three downloads into the release, and the next `hub.json` refresh offers the update to
everyone's hub.

## Licence

MPL-2.0 — see [LICENSE](LICENSE).

MONOLITHUB began as a rebuild of **[P0RT4L](https://github.com/swtdr34mz-afk/P0RT4L)** by swtdr34mz, which is
MPL-2.0 as well: the plugin-hub idea, the installer's handling of the plugin folders and the shape of the
catalogue come from there. Thank you.

The look is Monolit Beatz': the palette and the two fonts of [monolitbeatz.com](https://monolitbeatz.com) —
[Bebas Neue](https://fonts.google.com/specimen/Bebas+Neue) and [Inter](https://fonts.google.com/specimen/Inter),
both under the SIL Open Font License (see `fonts/`).
