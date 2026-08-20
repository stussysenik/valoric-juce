#include "Inspector.h"
#include "../design/Tokens.h"

namespace valoric::ui {

Inspector::Inspector() {
    addAndMakeVisible(title);
    addAndMakeVisible(nodeIdLabel);
    addAndMakeVisible(kindLabel);
    addAndMakeVisible(valueEditor);

    title.setFont(juce::Font(valoric::design::getTokens().type.label)
                    .withStyle(juce::Font::bold));
    title.setColour(juce::Label::textColourId,
                     valoric::design::getTokens().color.textDim);

    valueEditor.setMultiLine(false);
    valueEditor.setTextToShowWhenEmpty("value...",
                                        valoric::design::getTokens().color.textFaint);
}

void Inspector::paint(juce::Graphics& g) {
    using namespace valoric::design;
    const auto& t = getTokens();
    g.fillAll(t.color.surface);
    g.setColour(t.color.border);
    g.drawVerticalLine(0, 0, static_cast<float>(getHeight()));
}

void Inspector::resized() {
    using namespace valoric::design;
    const auto& t = getTokens();
    auto area = getLocalBounds();
    title.setBounds(area.removeFromTop(32).reduced(static_cast<int>(t.space.s8),
                                                     static_cast<int>(t.space.s4)));

    if (hasSelection) {
        nodeIdLabel.setBounds(area.removeFromTop(24).reduced(static_cast<int>(t.space.s8), 0));
        area.removeFromTop(static_cast<int>(t.space.s4));
        kindLabel.setBounds(area.removeFromTop(24).reduced(static_cast<int>(t.space.s8), 0));
        area.removeFromTop(static_cast<int>(t.space.s4));
        valueEditor.setBounds(area.removeFromTop(28).reduced(static_cast<int>(t.space.s8), 0));
    }
}

void Inspector::setSelectedNode(const juce::String& nodeId, const juce::String& kind) {
    hasSelection = true;
    nodeIdLabel.setText("id: " + nodeId, juce::dontSendNotification);
    kindLabel.setText("kind: " + kind, juce::dontSendNotification);
    nodeIdLabel.setVisible(true);
    kindLabel.setVisible(true);
    valueEditor.setVisible(true);
    resized();
    repaint();
}

void Inspector::clearSelection() {
    hasSelection = false;
    nodeIdLabel.setVisible(false);
    kindLabel.setVisible(false);
    valueEditor.setVisible(false);
    repaint();
}

} // namespace valoric::ui
