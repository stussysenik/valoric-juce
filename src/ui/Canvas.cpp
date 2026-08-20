#include "Canvas.h"
#include "../design/Tokens.h"

namespace valoric::ui {

Canvas::Canvas() {
    setSize(800, 600);
}

void Canvas::setDocument(const ir::IrApp& app) {
    document = app;
    hasDoc = true;
    repaint();
}

void Canvas::paint(juce::Graphics& g) {
    using namespace valoric::design;
    const auto& t = getTokens();

    // Background
    g.fillAll(t.color.bg);

    // Grid dots
    g.setColour(t.color.border.withAlpha(0.3f));
    const float gridSize = 20.0f * scale;
    for (float x = std::fmod(offset.x, gridSize); x < getWidth(); x += gridSize) {
        for (float y = std::fmod(offset.y, gridSize); y < getHeight(); y += gridSize) {
            g.fillEllipse(x - 0.5f, y - 0.5f, 1.0f, 1.0f);
        }
    }

    if (!hasDoc) {
        g.setColour(t.color.textFaint);
        g.setFont(juce::Font(t.type.body));
        g.drawText("No document loaded — open a file or propose one",
                    getLocalBounds(), juce::Justification::centred);
        return;
    }

    // Apply view transform
    g.addTransform(juce::AffineTransform::translation(offset.x, offset.y)
                   .scaled(scale));

    // Paint the document root
    auto docBounds = juce::Rectangle<float>(20, 20,
                                             static_cast<float>(getWidth()) - 40,
                                             static_cast<float>(getHeight()) - 40);
    paintNode(g, document.root, docBounds);
}

void Canvas::resized() {
    repaint();
}

juce::Point<float> Canvas::docToCanvas(juce::Point<float> docPt) const {
    return docPt * scale + offset;
}

juce::Point<float> Canvas::canvasToDoc(juce::Point<float> canvasPt) const {
    return (canvasPt - offset) / scale;
}

void Canvas::mouseDown(const juce::MouseEvent& event) {
    dragStart = event.position;
    isDragging = true;
}

void Canvas::mouseDrag(const juce::MouseEvent& event) {
    if (isDragging) {
        offset += event.position - dragStart;
        dragStart = event.position;
        repaint();
    }
}

void Canvas::mouseUp(const juce::MouseEvent& /*event*/) {
    isDragging = false;
}

void Canvas::paintNode(juce::Graphics& g, const ir::Node& node,
                        juce::Rectangle<float> bounds) {
    if (node.kind == "stack") {
        paintStack(g, node, bounds);
    } else if (node.kind == "text") {
        paintText(g, node, bounds);
    } else if (node.kind == "button") {
        paintButton(g, node, bounds);
    } else if (node.kind == "input") {
        paintInput(g, node, bounds);
    } else if (node.kind == "grid") {
        paintGrid(g, node, bounds);
    }
}

void Canvas::paintStack(juce::Graphics& g, const ir::Node& node,
                         juce::Rectangle<float> bounds) {
    using namespace valoric::design;
    const auto& t = getTokens();

    // Draw container outline
    g.setColour(t.color.border);
    g.drawRoundedRectangle(bounds, t.radius.card, 1.0f);

    if (node.kids.empty()) return;

    float gap = t.space.s16;
    bool isH = node.dir == ir::Dir::h;

    // Calculate child sizes
    float totalGap = gap * (node.kids.size() - 1);
    float mainSize = (isH ? bounds.getWidth() : bounds.getHeight()) - totalGap;
    float childMain = mainSize / node.kids.size();
    float crossSize = isH ? bounds.getHeight() : bounds.getWidth();

    float cursor = isH ? bounds.getX() : bounds.getY();
    for (const auto& kid : node.kids) {
        juce::Rectangle<float> childBounds;
        if (isH) {
            childBounds = juce::Rectangle<float>(cursor, bounds.getY(),
                                                  childMain, crossSize);
        } else {
            childBounds = juce::Rectangle<float>(bounds.getX(), cursor,
                                                  crossSize, childMain);
        }
        paintNode(g, kid, childBounds.reduced(t.space.s8));
        cursor += childMain + gap;
    }
}

void Canvas::paintText(juce::Graphics& g, const ir::Node& node,
                        juce::Rectangle<float> bounds) {
    using namespace valoric::design;
    const auto& t = getTokens();
    g.setColour(t.color.text);
    g.setFont(juce::Font(t.type.heading).withStyle(juce::Font::bold));
    g.drawText(node.content, bounds, juce::Justification::centredLeft);
}

void Canvas::paintButton(juce::Graphics& g, const ir::Node& node,
                          juce::Rectangle<float> bounds) {
    using namespace valoric::design;
    const auto& t = getTokens();
    g.setColour(t.color.accent);
    g.fillRoundedRectangle(bounds, t.radius.pill);
    g.setColour(juce::Colours::white);
    g.setFont(juce::Font(t.type.body).withStyle(juce::Font::bold));
    g.drawText(node.label, bounds, juce::Justification::centred);
}

void Canvas::paintInput(juce::Graphics& g, const ir::Node& node,
                         juce::Rectangle<float> bounds) {
    using namespace valoric::design;
    const auto& t = getTokens();
    g.setColour(t.color.surface2);
    g.fillRoundedRectangle(bounds, t.radius.control);
    g.setColour(t.color.border);
    g.drawRoundedRectangle(bounds, t.radius.control, 1.0f);
    g.setColour(t.color.textFaint);
    g.setFont(juce::Font(t.type.body));
    g.drawText(node.placeholder.isEmpty() ? "Type here..." : node.placeholder,
               bounds.reduced(8, 0), juce::Justification::centredLeft);
}

void Canvas::paintGrid(juce::Graphics& g, const ir::Node& node,
                        juce::Rectangle<float> bounds) {
    using namespace valoric::design;
    const auto& t = getTokens();

    g.setColour(t.color.border);
    g.drawRoundedRectangle(bounds, t.radius.card, 1.0f);

    if (node.kids.empty()) return;

    float gap = t.space.s8;
    int cols = 2;
    if (node.cols == "3") cols = 3;
    else if (node.cols == "4") cols = 4;
    else if (node.cols == "6") cols = 6;

    int rows = (static_cast<int>(node.kids.size()) + cols - 1) / cols;
    float cellW = (bounds.getWidth() - gap * (cols + 1)) / cols;
    float cellH = (bounds.getHeight() - gap * (rows + 1)) / rows;

    int i = 0;
    for (const auto& kid : node.kids) {
        int row = i / cols;
        int col = i % cols;
        float x = bounds.getX() + gap + col * (cellW + gap);
        float y = bounds.getY() + gap + row * (cellH + gap);
        paintNode(g, kid, juce::Rectangle<float>(x, y, cellW, cellH));
        i++;
    }
}

} // namespace valoric::ui
