// MONOLITHUB updates itself: when the list says there is a newer MONOLITHUB, it downloads it, puts it in place of
// the running one and starts it (the old one quits). Without admin rights where possible:
//   Windows / Linux   the running program is renamed to <name>.old (allowed while it runs), the new one takes its name
//   Mac               the running MONOLITHUB.app is renamed to MONOLITHUB.app.old next to it, the new app takes its place
// The .old is deleted at the next start. Where MONOLITHUB may not write (e.g. an app in a folder without rights), it
// says so and the download is opened in the browser instead.
#pragma once
#include "Catalog.h"
#include "Installer.h"

namespace monolithub
{
// what is replaced: the running program (Windows, Linux) or the running .app (Mac)
juce::File runningApp();

// the leftovers of the last update (<name>.old): deleted
void cleanUpAfterUpdate();

// downloads the new MONOLITHUB into work and puts it in place of `app`; `installed` is then what to start
juce::Result updateSelf (const FileRef& file, const juce::File& work, const juce::File& app, const Progress& progress,
                         juce::File& installed);

// starts the new MONOLITHUB (with --updated, so it may start while this one is still quitting) and the same options
bool startUpdated (const juce::File& installed, const juce::StringArray& args);
} // namespace monolithub
