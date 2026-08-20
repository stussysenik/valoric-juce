#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
#include "Tokens.h"

namespace valoric::design {

/**
 * Custom LookAndFeel_V4 — applies the design token set to every component.
 * Subclassing V4 gives us modern styling hooks; we override only what we
 * need to match the DESIGN.md contract.
 */
class ValoricLookAndFeel : public juce::LookAndFeel_V4 {
public:
    ValoricLookAndFeel();

    // --- Buttons ----------------------------------------------------------
    void drawButtonBackground(juce::Graphics& g, juce::Button& button,
                              const juce::Colour& backgroundColour,
                              bool isHighlighted,
                              bool isButtonDown) override;

    juce::Font getTextButtonFont(juce::TextButton& button,
                                 int buttonHeight) override;

    // --- Labels -----------------------------------------------------------
    juce::Font getLabelFont(juce::Label& label) override;

    // --- TextEditor -------------------------------------------------------
    void drawTextEditorOutline(juce::Graphics& g, int width, int height,
                               juce::TextEditor& te) override;

    void fillTextEditorBackground(juce::Graphics& g, int width, int height,
                                  juce::TextEditor& te) override;

    // --- ComboBox ---------------------------------------------------------
    void drawComboBox(juce::Graphics& g, int width, int height, bool isButtonDown,
                      int buttonX, int buttonY, int buttonW, int buttonH,
                      juce::ComboBox& cb) override;

    juce::Font getComboBoxFont(juce::ComboBox& cb) override;

    // --- PopupMenu ---------------------------------------------------------
    void drawPopupMenuItem(juce::Graphics& g, const juce::Rectangle<int>& area,
                           bool isSeparator, bool isActive, bool isHighlighted,
                           bool isTicked, bool hasSubMenu,
                           const juce::String& text,
                           const juce::String& shortcutKeyText,
                           const juce::Drawable* icon,
                           const juce::Colour* const textColour) override;

    void drawPopupMenuBackground(juce::Graphics& g, int width, int height) override;

    // --- Slider -----------------------------------------------------------
    void drawLinearSlider(juce::Graphics& g, int x, int y, int width, int height,
                          float sliderPos, float minSliderPos, float maxSliderPos,
                          const juce::Slider::SliderStyle style,
                          juce::Slider& slider) override;

    // --- GroupComponent ---------------------------------------------------
    void drawGroupComponentOutline(juce::Graphics& g, int w, int h,
                                   const juce::String& text,
                                   const juce::Justification& pos,
                                   juce::GroupComponent& group) override;

    // --- progress bar ---
    void drawProgressBar(juce::Graphics& g, juce::ProgressBar& progressBar,
                         int width, int height, double progress,
                         const juce::String& textToShow) override;

private:
    const Tokens& tokens{getTokens()};

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ValoricLookAndFeel)
};

} // namespace valoric::design
