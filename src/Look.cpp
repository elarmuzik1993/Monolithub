#include "Look.h"
#include <BinaryData.h>

namespace monolithub
{
static Look* current = nullptr;

Look& Look::get()
{
    jassert (current != nullptr);
    return *current;
}

Look::Look()
{
    current = this;
    auto face = [] (const void* data, int size) { return juce::Typeface::createSystemTypefaceFor (data, (size_t) size); };
    displayFace  = face (BinaryData::BebasNeue_ttf, BinaryData::BebasNeue_ttfSize);
    sansFaces[0] = face (BinaryData::InterRegular_ttf, BinaryData::InterRegular_ttfSize);
    sansFaces[1] = face (BinaryData::InterMedium_ttf, BinaryData::InterMedium_ttfSize);
    sansFaces[2] = face (BinaryData::InterBold_ttf, BinaryData::InterBold_ttfSize);

    using namespace colours;
    setColourScheme ({ bg, panel, panel2, line, text, red, bg, red, text });
    setColour (juce::ResizableWindow::backgroundColourId, bg);
    setColour (juce::DocumentWindow::backgroundColourId, bg);
    setColour (juce::TextButton::buttonColourId, bg);
    setColour (juce::TextButton::textColourOffId, silver);
    setColour (juce::TextButton::textColourOnId, text);
    setColour (juce::TextEditor::backgroundColourId, panel);
    setColour (juce::TextEditor::textColourId, text);
    setColour (juce::TextEditor::outlineColourId, line);
    setColour (juce::TextEditor::focusedOutlineColourId, red);
    setColour (juce::TextEditor::highlightColourId, redDim);
    setColour (juce::CaretComponent::caretColourId, red);
    setColour (juce::Label::textColourId, text);
    setColour (juce::ScrollBar::thumbColourId, red.withAlpha (0.6f));
    setColour (juce::AlertWindow::backgroundColourId, panel);
    setColour (juce::AlertWindow::textColourId, text);
    setColour (juce::AlertWindow::outlineColourId, red);
    setColour (juce::PopupMenu::backgroundColourId, panel);
    setColour (juce::PopupMenu::textColourId, text);
    setColour (juce::PopupMenu::highlightedBackgroundColourId, redDim);
    setColour (juce::PopupMenu::highlightedTextColourId, text);
    setColour (juce::TooltipWindow::backgroundColourId, panel2);
    setColour (juce::TooltipWindow::textColourId, silver);
    setColour (juce::TooltipWindow::outlineColourId, line);

    setDefaultSansSerifTypeface (sansFaces[0]);
}

Look::~Look()
{
    if (current == this)
        current = nullptr;
}

juce::Font Look::display (float h) const { return juce::Font (juce::FontOptions (displayFace).withHeight (h)); }
juce::Font Look::sans (float h, int w) const { return juce::Font (juce::FontOptions (sansFaces[juce::jlimit (0, 2, w)]).withHeight (h)); }

juce::Typeface::Ptr Look::getTypefaceForFont (const juce::Font& f)
{
    if (f.getTypefaceName() == juce::Font::getDefaultSansSerifFontName())
        return f.isBold() ? sansFaces[2] : sansFaces[0];
    return LookAndFeel_V4::getTypefaceForFont (f);
}

void styleButton (juce::Button& b, const char* kind)
{
    b.getProperties().set ("kind", juce::String (kind));
    b.setMouseCursor (juce::MouseCursor::PointingHandCursor);
    b.repaint();
}

void Look::drawButtonBackground (juce::Graphics& g, juce::Button& b, const juce::Colour&, bool over, bool down)
{
    using namespace colours;
    auto r = b.getLocalBounds().toFloat().reduced (0.5f);
    auto kind = b.getProperties()["kind"].toString();
    auto on = b.getToggleState();
    auto accent = kind == "danger" ? bad : kind == "ghost" ? silver : red;
    auto alpha = b.isEnabled() ? 1.0f : 0.35f;

    if (kind == "tab" || kind == "section")
    {
        if (over)
        {
            g.setColour (red.withAlpha (0.08f));
            g.fillRoundedRectangle (r, 4.0f);
        }
        return;
    }
    if (kind == "solid" || on)
    {
        // the site's buttons: the red, a shade brighter under the pointer, with its soft glow around them
        if (over && b.isEnabled())
        {
            g.setColour (red.withAlpha (0.22f));
            g.fillRoundedRectangle (r.expanded (3.0f), 7.0f);
        }
        g.setColour ((down ? red.darker (0.25f) : over ? redBright : red).withAlpha (alpha));
        g.fillRoundedRectangle (r, 4.0f);
        return;
    }
    g.setColour (accent.withAlpha ((over ? 0.12f : 0.0f) + (down ? 0.08f : 0.0f)));
    g.fillRoundedRectangle (r, 4.0f);
    g.setColour (accent.withAlpha (alpha * (over ? 1.0f : 0.5f)));
    g.drawRoundedRectangle (r, 4.0f, 1.0f);
}

void Look::drawToggleButton (juce::Graphics& g, juce::ToggleButton& b, bool over, bool)
{
    using namespace colours;
    auto box = juce::Rectangle<float> (1.5f, (float) b.getHeight() * 0.5f - 9.0f, 18.0f, 18.0f);
    auto on = b.getToggleState();
    if (on)
    {
        g.setColour (red);
        g.fillRoundedRectangle (box, 3.0f);
        juce::Path tick;   // the tick, in white on the red box
        tick.startNewSubPath (box.getX() + 4.0f, box.getCentreY() + 0.5f);
        tick.lineTo (box.getX() + 7.5f, box.getBottom() - 4.5f);
        tick.lineTo (box.getRight() - 4.0f, box.getY() + 5.0f);
        g.setColour (text);
        g.strokePath (tick, juce::PathStrokeType (2.2f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    }
    else
    {
        g.setColour (silver.withAlpha (over ? 0.12f : 0.0f));
        g.fillRoundedRectangle (box, 3.0f);
        g.setColour (over ? silver : silver.withAlpha (0.5f));
        g.drawRoundedRectangle (box, 3.0f, 1.0f);
    }
    g.setColour (over || on ? text : muted);
    g.setFont (sans (14.5f));
    g.drawFittedText (b.getButtonText(), b.getLocalBounds().withTrimmedLeft (30), juce::Justification::centredLeft, 1, 0.85f);
}

juce::Font Look::getTextButtonFont (juce::TextButton& b, int h)
{
    // Bebas Neue is a display face: it carries the letter-spacing the site's buttons have
    if (b.getProperties()["kind"].toString() == "section")
        return display (23.0f).withExtraKerningFactor (0.1f);
    return display (juce::jmin (19.0f, (float) h * 0.58f)).withExtraKerningFactor (0.09f);
}

void Look::drawButtonText (juce::Graphics& g, juce::TextButton& b, bool over, bool)
{
    using namespace colours;
    auto kind = b.getProperties()["kind"].toString();
    auto on = b.getToggleState();
    juce::Colour c = (kind == "solid" || (on && kind != "tab" && kind != "section")) ? text
                   : kind == "danger" ? bad
                                      : (over ? text : silver);
    if (kind == "tab" || kind == "section")
        c = on ? text : (over ? silver : muted);
    if (! b.isEnabled())
        c = c.withAlpha (0.4f);
    g.setColour (c);
    g.setFont (getTextButtonFont (b, b.getHeight()));
    g.drawFittedText (b.getButtonText(), b.getLocalBounds().reduced (8, 1), juce::Justification::centred, 1, 0.8f);
    if ((kind == "tab" || kind == "section") && on)
    {
        g.setColour (red);
        g.fillRect (b.getLocalBounds().removeFromBottom (kind == "section" ? 3 : 2).reduced (8, 0));
    }
}

void Look::drawScrollbar (juce::Graphics& g, juce::ScrollBar&, int x, int y, int w, int h, bool vertical, int thumbStart,
                          int thumbSize, bool over, bool down)
{
    auto thumb = (vertical ? juce::Rectangle<int> (x + 3, thumbStart, w - 6, thumbSize)
                           : juce::Rectangle<int> (thumbStart, y + 3, thumbSize, h - 6)).toFloat();
    g.setColour (colours::red.withAlpha (down ? 0.85f : over ? 0.65f : 0.4f));
    g.fillRoundedRectangle (thumb, 2.0f);
}

void Look::fillTextEditorBackground (juce::Graphics& g, int w, int h, juce::TextEditor&)
{
    g.setColour (colours::panel);
    g.fillRoundedRectangle (juce::Rectangle<int> (0, 0, w, h).toFloat(), 4.0f);
}

void Look::drawTextEditorOutline (juce::Graphics& g, int w, int h, juce::TextEditor& e)
{
    g.setColour (e.hasKeyboardFocus (true) ? colours::red : colours::line);
    g.drawRoundedRectangle (juce::Rectangle<int> (0, 0, w, h).toFloat().reduced (0.5f), 4.0f, 1.0f);
}

void Look::drawAlertBox (juce::Graphics& g, juce::AlertWindow& a, const juce::Rectangle<int>& textArea, juce::TextLayout& layout)
{
    g.fillAll (colours::panel);
    g.setColour (colours::red);
    g.drawRect (a.getLocalBounds(), 1);
    g.setColour (colours::text);
    layout.draw (g, textArea.toFloat());
}
} // namespace monolithub
