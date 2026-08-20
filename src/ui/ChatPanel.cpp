#include "ChatPanel.h"
#include "../design/Tokens.h"

namespace valoric::ui {

ChatPanel::ChatPanel() {
    addAndMakeVisible(history);
    addAndMakeVisible(input);
    addAndMakeVisible(sendBtn);

    history.setMultiLine(true);
    history.setReadOnly(true);
    history.setScrollbarsShown(true);
    history.setTextToShowWhenEmpty("Chat with Golem...\nDescribe the app you want to build.",
                                   valoric::design::getTokens().color.textFaint);

    input.setMultiLine(false);
    input.setTextToShowWhenEmpty("Describe your app...",
                                  valoric::design::getTokens().color.textFaint);

    sendBtn.onClick = [this]() {
        if (onSend && !input.getText().isEmpty()) {
            addMessage("user", input.getText());
            onSend(input.getText());
            input.clear();
        }
    };
}

void ChatPanel::paint(juce::Graphics& g) {
    using namespace valoric::design;
    const auto& t = getTokens();
    g.fillAll(t.color.surface);
    g.setColour(t.color.border);
    g.drawHorizontalLine(0, 0, static_cast<float>(getWidth()));
}

void ChatPanel::resized() {
    using namespace valoric::design;
    const auto& t = getTokens();
    auto area = getLocalBounds().reduced(static_cast<int>(t.space.s8));

    sendBtn.setBounds(area.removeFromBottom(32).removeFromRight(70));
    area.removeFromBottom(static_cast<int>(t.space.s4));
    input.setBounds(area.removeFromBottom(32));
    area.removeFromBottom(static_cast<int>(t.space.s8));
    history.setBounds(area);
}

void ChatPanel::addMessage(const juce::String& role, const juce::String& content) {
    auto prefix = role == "user" ? "You: " : (role == "golem" ? "Golem: " : "System: ");
    history.insertTextAtCaret(prefix + content + "\n\n");
}

} // namespace valoric::ui
