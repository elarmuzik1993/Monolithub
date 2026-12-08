// The list of plugins: hub.json, written by tools/hub_catalog.py from catalog.json and the newest GitHub releases.
// Read once at the start and again with REFRESH.
#pragma once
#include <juce_core/juce_core.h>
#include <map>
#include <vector>

namespace monolithub
{
// the one download of a plugin for one system
struct FileRef
{
    juce::String name, url;
    bool isEmpty() const { return url.isEmpty(); }
};

// one release's notes (what is new in it)
struct ReleaseNote
{
    juce::String version, date, notes;
};

struct PluginInfo
{
    juce::String id;            // the repo name, e.g. Distortion (also the key in installed.json)
    juce::StringArray was;      // the names it had before (a renamed plugin: what is installed under them is its own)
    juce::String name;          // as on the website, e.g. Sledge Distortion
    juce::String description;
    juce::String image;         // URL of the panel picture
    juce::String version;       // the newest release, without the v ("2.5.0"); empty: no release yet
    juce::String date;
    juce::String notes;         // the newest release's notes
    std::vector<ReleaseNote> releases;   // the last releases' notes, newest first (at least the newest)

    // the notes of the releases newer than `installed` (all of them when it is empty), newest first
    std::vector<ReleaseNote> notesSince (const juce::String& installed) const;
    juce::String page;          // the GitHub page
    int downloads = 0;          // all downloads of all its releases
    juce::String category = "fx";    // "fx", "synth" or "drum" - the sections FX, SYNTHS, DRUMS
    juce::String kind = "plugin";    // "plugin", "app" (a program of its own) or "web" (runs in the browser)
    juce::String subtitle;      // (the tools) one line under the name
    juce::String openUrl;       // (web) the page to open
    bool isTool() const { return kind != "plugin"; }
    bool isWeb() const { return kind == "web"; }
    juce::StringArray tags;
    std::map<juce::String, FileRef> files;   // "windows" / "mac" / "linux"

    FileRef fileFor (const juce::String& system) const;
};

struct Catalog
{
    juce::String hubVersion, hubPage;
    FileRef hubFile;
    std::vector<PluginInfo> plugins;   // the plugins first, then the tools (kind app / web)

    // The list lives in this repository, so the hub works without a change to the website. Moving it to
    // https://www.monolitbeatz.com/hub.json later is this one line (and the file served from there).
    static constexpr const char* defaultUrl = "https://raw.githubusercontent.com/elarmuzik1993/Monolithub/main/hub.json";

    // reads hub.json's text; false (and why) when it is not a list MONOLITHUB can read
    bool parse (const juce::String& json, juce::String& error);
    const PluginInfo* find (const juce::String& id) const;
};

// "windows", "mac" or "linux": the key of this computer's files in hub.json
juce::String thisSystem();

// 1 when a is newer than b, -1 when older, 0 the same ("1.10.0" > "1.9.2"; a leading v is ignored)
int compareVersions (const juce::String& a, const juce::String& b);

// a whole download (a web address or file://) into memory - for hub.json and the pictures
bool fetch (const juce::String& url, juce::MemoryBlock& into, juce::String& error, int timeoutMs = 20000);
} // namespace monolithub
