#pragma once
#include <juce_gui_basics/juce_gui_basics.h>

namespace valoric::ui {

/**
 * Toolbar — top bar with primary verbs, view switcher, zoom, alignment.
 * Reference: DESIGN.md System C (Workspace) toolbar clusters.
 */
class Toolbar : public juce::Component {
public:
    Toolbar();

    void paint(juce::Graphics& g) override;
    void resized() override;

    // --- Button callbacks ---
    std::function<void()> onInsert;
    std::function<void()> onReset;
    std::function<void()> onPlay;
    std::function<void()> onZoomIn;
    std::function<void()> onZoomOut;
    std::function<void()> onFit;
    std::function<void()> onGolem;
    std::function<void()> onPublish;

private:
    juce::TextButton insertBtn{"Insert"};
    juce::TextButton resetBtn{"Reset"};
    juce::TextButton playBtn{"Play"};
    juce::TextButton zoomOutBtn{"-"};
    juce::TextButton zoomInBtn{"+"};
    juce::TextButton fitBtn{"Fit"};
    juce::TextButton golemBtn{"Golem"};
    juce::TextButton publishBtn{"Publish"};

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(Toolbar)
};

} // namespace valoric::ui
