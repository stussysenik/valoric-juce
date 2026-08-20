#pragma once
#include <juce_gui_basics/juce_gui_basics.h>

namespace valoric::ui {

/**
 * Inspector — property panel for editing selected node/cell properties.
 * The structural devtools (Doorway 2) complement the visual canvas.
 *
 * Reference: DESIGN.md System C inspector panel.
 */
class Inspector : public juce::Component {
public:
    Inspector();

    void paint(juce::Graphics& g) override;
    void resized() override;

    /** Show properties for the selected node. */
    void setSelectedNode(const juce::String& nodeId, const juce::String& kind);

    /** Clear the selection. */
    void clearSelection();

private:
    juce::Label title{"", "Inspector"};
    juce::Label nodeIdLabel{"", ""};
    juce::Label kindLabel{"", ""};
    juce::TextEditor valueEditor;

    bool hasSelection{false};

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(Inspector)
};

} // namespace valoric::ui
