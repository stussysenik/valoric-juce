#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
#include "../ir/Types.h"

namespace valoric::ui {

/**
 * Canvas — renders a Valoric IR document visually.
 * This is the "front door" (Doorway 1): the visual representation of the document.
 * Every node paints according to its kind; the layout mirrors the IR tree.
 *
 * Reference: DESIGN.md System C canvas.
 */
class Canvas : public juce::Component {
public:
    Canvas();

    void setDocument(const ir::IrApp& app);
    void paint(juce::Graphics& g) override;
    void resized() override;

    /** Convert a document point to canvas-local coordinates. */
    juce::Point<float> docToCanvas(juce::Point<float> docPt) const;
    juce::Point<float> canvasToDoc(juce::Point<float> canvasPt) const;

    void mouseDown(const juce::MouseEvent& event) override;
    void mouseDrag(const juce::MouseEvent& event) override;
    void mouseUp(const juce::MouseEvent& event) override;

private:
    ir::IrApp document;
    bool hasDoc{false};

    // View transform (pan/zoom)
    juce::Point<float> offset{0, 0};
    float scale{1.0f};
    juce::Point<float> dragStart{};
    bool isDragging{false};

    // Render helpers
    void paintNode(juce::Graphics& g, const ir::Node& node, juce::Rectangle<float> bounds);
    void paintStack(juce::Graphics& g, const ir::Node& node, juce::Rectangle<float> bounds);
    void paintText(juce::Graphics& g, const ir::Node& node, juce::Rectangle<float> bounds);
    void paintButton(juce::Graphics& g, const ir::Node& node, juce::Rectangle<float> bounds);
    void paintInput(juce::Graphics& g, const ir::Node& node, juce::Rectangle<float> bounds);
    void paintGrid(juce::Graphics& g, const ir::Node& node, juce::Rectangle<float> bounds);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(Canvas)
};

} // namespace valoric::ui
