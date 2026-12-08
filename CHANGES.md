# MONOLITHUB – changes

The newest first. Work in progress goes under "## Unreleased"; a release moves that section under its version,
raises `VERSION` and is tagged `v<version>`.

## Unreleased

## 1.0.0

The first MONOLITHUB: one window for every Monolit Beatz plugin.

- The list of plugins with picture, text, newest version and download count, read from `hub.json` and so from
  the GitHub releases. Sections FX, SYNTHS, DRUMS and TOOLS; tabs ALL, INSTALLED and UPDATES; a search and a
  sort by newest, most downloaded or A – Z.
- **INSTALL**, **UPDATE**, **REMOVE** and **UPDATE ALL**, into the folders every DAW looks into — VST3 and CLAP
  in a `MONOLIT BEATZ` folder of their own, AU and LV2 where their hosts expect them. Windows asks once for the
  right to write into Program Files.
- Plugins installed by hand, or with a plugin's own installer, are found by their bundle and their version read
  out of it, so an update replaces them instead of leaving the DAW with two copies. What the plugin's own
  Windows installer put into the user's VST3 folder is moved over once.
- Copies in the folders for all users are removed with the administrator's permission (Windows UAC, the Mac's
  password window, pkexec on Linux), and installing there can be chosen under **FOLDERS**.
- **RELEASE NOTES** for every plugin in the window, and after an update what is new since your version.
- Updates itself when a newer MONOLITHUB is out; works offline with the list from last time.
- The look of monolitbeatz.com: the red `rgb(204, 0, 0)` on near-black, the M mark, Bebas Neue and Inter.
