#pragma once
#include <juce_gui_basics/juce_gui_basics.h>

namespace valoric::ui {

/**
 * Sidebar — the structural devtools (Doorway 2).
 * Shows the document tree (layers), navigation, and project state.
 *
 * Reference: DESIGN.md System C side panels.
 */
class Sidebar : public juce::Component {
public:
    Sidebar();

    void paint(juce::Graphics& g) override;
    void resized() override;

    /** Set the document tree view. */
    void setDocumentTree(const juce::String& treeContent);

private:
    juce::TreeView tree;
    juce::Label title{"", "Layers"};
    juce::String treeContent;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(Sidebar)
};

} // namespace valoric::ui
