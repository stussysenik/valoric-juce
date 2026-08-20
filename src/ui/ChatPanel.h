#pragma once
#include <juce_gui_basics/juce_gui_basics.h>

namespace valoric::ui {

/**
 * ChatPanel — the Golem AI proposal seam.
 * The user describes intent; the Golem proposes IR documents.
 *
 * Reference: golem/Golem.hx, DESIGN.md System A chat -> generate boundary.
 */
class ChatPanel : public juce::Component {
public:
    ChatPanel();

    void paint(juce::Graphics& g) override;
    void resized() override;

    /** Append a message to the chat history. */
    void addMessage(const juce::String& role, const juce::String& content);

    /** Set the send callback. */
    std::function<void(const juce::String&)> onSend;

private:
    juce::TextEditor history;
    juce::TextEditor input;
    juce::TextButton sendBtn{"Send"};

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ChatPanel)
};

} // namespace valoric::ui
