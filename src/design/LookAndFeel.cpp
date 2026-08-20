#include "LookAndFeel.h"

namespace valoric::design {

ValoricLookAndFeel::ValoricLookAndFeel() {
    // Apply the token set as the default colour scheme
    auto& c = tokens.color;
    setColour(juce::ResizableWindow::backgroundColourId, c.bg);
    setColour(juce::DocumentWindow::textColourId, c.text);
    setColour(juce::TextButton::buttonColourId, c.surface2);
    setColour(juce::TextButton::buttonOnColourId, c.accent);
    setColour(juce::TextButton::textColourOffId, c.text);
    setColour(juce::TextButton::textColourOnId, juce::Colours::white);
    setColour(juce::Label::textColourId, c.text);
    setColour(juce::Label::backgroundColourId, juce::Colours::transparentBlack);
    setColour(juce::TextEditor::backgroundColourId, c.surface);
    setColour(juce::TextEditor::textColourId, c.text);
    setColour(juce::TextEditor::highlightColourId, c.accent.withAlpha(0.3f));
    setColour(juce::TextEditor::outlineColourId, c.border);
    setColour(juce::TextEditor::focusedOutlineColourId, c.accent);
    setColour(juce::CaretComponent::caretColourId, c.accent);
    setColour(juce::ComboBox::backgroundColourId, c.surface2);
    setColour(juce::ComboBox::textColourId, c.text);
    setColour(juce::ComboBox::outlineColourId, c.border);
    setColour(juce::ComboBox::buttonColourId, c.accent);
    setColour(juce::ComboBox::arrowColourId, c.text);
    setColour(juce::PopupMenu::backgroundColourId, c.surface);
    setColour(juce::PopupMenu::textColourId, c.text);
    setColour(juce::PopupMenu::highlightedBackgroundColourId, c.accent);
    setColour(juce::PopupMenu::highlightedTextColourId, juce::Colours::white);
    setColour(juce::Slider::thumbColourId, c.accent);
    setColour(juce::Slider::trackColourId, c.border);
    setColour(juce::Slider::backgroundColourId, c.surface2);
    setColour(juce::GroupComponent::outlineColourId, c.border);
    setColour(juce::GroupComponent::textColourId, c.textDim);
    setColour(juce::ProgressBar::foregroundColourId, c.accent);
    setColour(juce::ProgressBar::backgroundColourId, c.surface2);
    setColour(juce::ScrollBar::thumbColourId, c.borderStrong);
    setColour(juce::ScrollBar::trackColourId, c.surface);

    // Use system monospace font
    juce::Font mono("Monospace", tokens.type.body, juce::Font::plain);
}

void ValoricLookAndFeel::drawButtonBackground(
    juce::Graphics& g, juce::Button& button,
    const juce::Colour& /*backgroundColour*/,
    bool /*isHighlighted*/, bool isButtonDown) {
    auto& c = tokens.color;
    auto bounds = button.getLocalBounds().toFloat().reduced(0.5f);

    if (button.getToggleState()) {
        g.setColour(isButtonDown ? c.accentPressed : c.accent);
    } else {
        g.setColour(isButtonDown ? c.borderStrong : c.surface2);
    }

    g.fillRoundedRectangle(bounds, tokens.radius.control);
}

juce::Font ValoricLookAndFeel::getTextButtonFont(juce::TextButton&, int) {
    return juce::Font(tokens.type.label).withTypefaceStyle("Medium");
}

juce::Font ValoricLookAndFeel::getLabelFont(juce::Label&) {
    return juce::Font(tokens.type.body);
}

void ValoricLookAndFeel::drawTextEditorOutline(
    juce::Graphics& g, int width, int height, juce::TextEditor& te) {
    auto& c = tokens.color;
    if (te.hasKeyboardFocus(true)) {
        g.setColour(c.accent);
        g.drawRect(0, 0, width, height, 1);
    } else {
        g.setColour(c.border);
        g.drawRect(0, 0, width, height, 1);
    }
}

void ValoricLookAndFeel::fillTextEditorBackground(
    juce::Graphics& g, int width, int height, juce::TextEditor&) {
    g.fillAll(tokens.color.surface);
}

void ValoricLookAndFeel::drawComboBox(
    juce::Graphics& g, int width, int height, bool isButtonDown,
    int buttonX, int buttonY, int buttonW, int buttonH,
    juce::ComboBox& /*cb*/) {
    auto& c = tokens.color;
    g.setColour(c.surface2);
    g.fillRoundedRectangle(0, 0, width, height, tokens.radius.control);
    g.setColour(isButtonDown ? c.accentPressed : c.border);
    g.drawRoundedRectangle(0.5f, 0.5f, width - 1.0f, height - 1.0f,
                          tokens.radius.control, 1.0f);
    // arrow
    g.setColour(c.text);
    auto arrowH = 4.0f;
    auto arrowW = 6.0f;
    auto cx = buttonX + buttonW / 2.0f;
    auto cy = buttonY + buttonH / 2.0f;
    juce::Path arrow;
    arrow.addTriangle(cx - arrowW / 2, cy - arrowH / 2,
                      cx + arrowW / 2, cy - arrowH / 2,
                      cx, cy + arrowH / 2);
    g.fillPath(arrow);
}

juce::Font ValoricLookAndFeel::getComboBoxFont(juce::ComboBox&) {
    return juce::Font(tokens.type.body);
}

void ValoricLookAndFeel::drawPopupMenuItem(
    juce::Graphics& g, const juce::Rectangle<int>& area,
    bool /*isSeparator*/, bool isActive, bool isHighlighted,
    bool /*isTicked*/, bool /*hasSubMenu*/,
    const juce::String& text,
    const juce::String& /*shortcutKeyText*/,
    const juce::Drawable* /*icon*/,
    const juce::Colour* const textColour) {
    auto& c = tokens.color;
    if (isHighlighted && isActive) {
        g.setColour(c.accent);
        g.fillRect(area);
    }
    g.setColour(textColour != nullptr ? *textColour
               : (isActive ? c.text : c.textFaint));
    g.setFont(juce::Font(tokens.type.body));
    g.drawText(text, area.reduced(4, 0), juce::Justification::centredLeft);
}

void ValoricLookAndFeel::drawPopupMenuBackground(
    juce::Graphics& g, int width, int height) {
    auto& c = tokens.color;
    g.fillAll(c.surface);
    g.setColour(c.border);
    g.drawRect(0, 0, width, height, 1);
}

void ValoricLookAndFeel::drawLinearSlider(
    juce::Graphics& g, int x, int y, int width, int height,
    float sliderPos, float /*minSliderPos*/, float /*maxSliderPos*/,
    const juce::Slider::SliderStyle /*style*/, juce::Slider& /*slider*/) {
    auto& c = tokens.color;
    auto trackY = y + height * 0.5f;
    auto trackH = 3.0f;
    g.setColour(c.surface2);
    g.fillRoundedRectangle(x, trackY - trackH / 2, width, trackH, 1.5f);
    g.setColour(c.accent);
    g.fillRoundedRectangle(x, trackY - trackH / 2, sliderPos - x, trackH, 1.5f);
    g.setColour(juce::Colours::white);
    g.fillEllipse(sliderPos - 5, trackY - 5, 10, 10);
}

void ValoricLookAndFeel::drawGroupComponentOutline(
    juce::Graphics& g, int w, int h, const juce::String& text,
    const juce::Justification& /*pos*/, juce::GroupComponent&) {
    auto& c = tokens.color;
    g.setColour(c.border);
    g.drawRoundedRectangle(0.5f, 8.0f, w - 1.0f, h - 8.5f,
                          tokens.radius.panel, 1.0f);
    if (text.isNotEmpty()) {
        g.setColour(c.textDim);
        g.setFont(juce::Font(tokens.type.caption));
        g.drawText(text, 12, 0, w - 24, 16, juce::Justification::centredLeft);
    }
}

void ValoricLookAndFeel::drawProgressBar(
    juce::Graphics& g, juce::ProgressBar& /*progressBar*/,
    int width, int height, double progress,
    const juce::String& /*textToShow*/) {
    auto& c = tokens.color;
    g.setColour(c.surface2);
    g.fillRoundedRectangle(0, 0, width, height, tokens.radius.control);
    g.setColour(c.accent);
    g.fillRoundedRectangle(0, 0, static_cast<int>(width * progress), height,
                          tokens.radius.control);
}

} // namespace valoric::design
