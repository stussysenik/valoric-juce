#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
#include "Toolbar.h"
#include "Sidebar.h"
#include "Canvas.h"
#include "Inspector.h"
#include "ChatPanel.h"

#include "../design/LookAndFeel.h"

namespace valoric::ui {

/**
 * MainComponent — the root UI container.
 * Composes the "Two Doorways" architecture:
 *   - Doorway 1 (Visual Canvas): center
 *   - Doorway 2 (Structural Devtools): left sidebar + right inspector
 *   - Golem seam: bottom chat panel
 *
 * Reference: DESIGN.md System C (Workspace).
 */
class MainComponent : public juce::Component {
public:
    MainComponent();
    ~MainComponent() override;

    void paint(juce::Graphics& g) override;
    void resized() override;

private:
    Toolbar toolbar;
    Sidebar sidebar;
    Canvas canvas;
    Inspector inspector;
    ChatPanel chatPanel;

    void wireEvents();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MainComponent)
};

/**
 * MainWindow — the Valoric workspace window.
 */
class MainWindow : public juce::DocumentWindow {
public:
    MainWindow();
    void closeButtonPressed() override;

private:
    std::unique_ptr<design::ValoricLookAndFeel> lookAndFeel;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MainWindow)
};

} // namespace valoric::ui
