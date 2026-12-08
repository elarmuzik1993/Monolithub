// The look of monolitbeatz.com: near-black, the red rgb(204, 0, 0), silver text, Bebas Neue for the headings,
// names and buttons and Inter for everything you read (both carried in the app, so it looks the same everywhere).
// The colours are the site's :root variables, the fonts the two it loads from Google Fonts.
#pragma once
#include <juce_gui_basics/juce_gui_basics.h>

namespace monolithub
{
namespace colours
{
    const juce::Colour bg        { 0xff0a0a0a };   // --dark-bg
    const juce::Colour black     { 0xff000000 };   // --darker-bg
    const juce::Colour panel     { 0xff1a1a1a };   // --card-bg
    const juce::Colour panel2    { 0xff222222 };   // --card-hover-bg
    const juce::Colour line      { 0xff2e2e2e };
    const juce::Colour red       { 0xffcc0000 };   // --primary-color
    const juce::Colour redBright { 0xffe60000 };   // --primary-hover
    const juce::Colour redDim    { 0x33cc0000 };   // --primary-light
    const juce::Colour text      { 0xffffffff };   // --light-text
    const juce::Colour silver    { 0xffc0c0c0 };   // --secondary-color / --silver-text
    const juce::Colour muted     { 0xff999999 };   // --gray-text
    const juce::Colour tag       { 0xffc0c0c0 };
    const juce::Colour warn      { 0xffe09b2d };
    const juce::Colour bad       { 0xffff4d4d };
    const juce::Colour good      { 0xff4ecf7a };
}

class Look : public juce::LookAndFeel_V4
{
public:
    Look();
    ~Look() override;

    // Bebas Neue: capitals only, one weight - the site uses it the same way, at font-weight 400
    juce::Font display (float height) const;
    // Inter; weight: 0 regular, 1 medium, 2 bold
    juce::Font sans (float height, int weight = 0) const;

    static Look& get();

    juce::Typeface::Ptr getTypefaceForFont (const juce::Font&) override;
    void drawButtonBackground (juce::Graphics&, juce::Button&, const juce::Colour&, bool over, bool down) override;
    juce::Font getTextButtonFont (juce::TextButton&, int buttonHeight) override;
    void drawButtonText (juce::Graphics&, juce::TextButton&, bool over, bool down) override;
    void drawScrollbar (juce::Graphics&, juce::ScrollBar&, int x, int y, int w, int h, bool vertical, int thumbStart,
                        int thumbSize, bool over, bool down) override;
    void drawToggleButton (juce::Graphics&, juce::ToggleButton&, bool over, bool down) override;
    int getDefaultScrollbarWidth() override { return 10; }
    void fillTextEditorBackground (juce::Graphics&, int w, int h, juce::TextEditor&) override;
    void drawTextEditorOutline (juce::Graphics&, int w, int h, juce::TextEditor&) override;
    juce::Font getAlertWindowTitleFont() override { return display (22.0f); }
    juce::Font getAlertWindowMessageFont() override { return sans (15.0f); }
    juce::Font getAlertWindowFont() override { return sans (14.0f); }
    juce::Font getPopupMenuFont() override { return sans (15.0f); }
    void drawAlertBox (juce::Graphics&, juce::AlertWindow&, const juce::Rectangle<int>& textArea, juce::TextLayout&) override;

private:
    juce::Typeface::Ptr displayFace, sansFaces[3];
};

// a button: "solid" (filled red, white text - the main action), "ghost" (silver outline), "danger", "tab", "section"
void styleButton (juce::Button&, const char* kind);

// the setting "show the release notes after an update" (on unless switched off)
const char* const notesAfterUpdateKey = "notesAfterUpdate";
} // namespace monolithub
