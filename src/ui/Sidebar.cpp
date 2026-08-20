#include "Sidebar.h"
#include "../design/Tokens.h"

namespace valoric::ui {

Sidebar::Sidebar() {
    addAndMakeVisible(title);
    addAndMakeVisible(tree);
    title.setFont(juce::Font(valoric::design::getTokens().type.label)
                    .withStyle(juce::Font::bold));
    title.setColour(juce::Label::textColourId,
                     valoric::design::getTokens().color.textDim);
}

void Sidebar::paint(juce::Graphics& g) {
    using namespace valoric::design;
    const auto& t = getTokens();
    g.fillAll(t.color.surface);
    g.setColour(t.color.border);
    g.drawVerticalLine(getWidth() - 1, 0, static_cast<float>(getHeight()));
}

void Sidebar::resized() {
    using namespace valoric::design;
    const auto& t = getTokens();
    auto area = getLocalBounds();
    title.setBounds(area.removeFromTop(32).reduced(static_cast<int>(t.space.s8),
                                                     static_cast<int>(t.space.s4)));
    tree.setBounds(area.reduced(static_cast<int>(t.space.s4), 0));
}

void Sidebar::setDocumentTree(const juce::String& content) {
    treeContent = content;
}

} // namespace valoric::ui
