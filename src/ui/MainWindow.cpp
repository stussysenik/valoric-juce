#include "MainWindow.h"
#include "../design/LookAndFeel.h"
#include "../ir/Types.h"

namespace valoric::ui {

// --- MainComponent ----------------------------------------------------------

MainComponent::MainComponent() {
    addAndMakeVisible(toolbar);
    addAndMakeVisible(sidebar);
    addAndMakeVisible(canvas);
    addAndMakeVisible(inspector);
    addAndMakeVisible(chatPanel);

    setSize(1440, 900);
    wireEvents();

    // Load a sample document on startup
    canvas.setDocument(ir::makeSampleCounter());
}

MainComponent::~MainComponent() = default;

void MainComponent::paint(juce::Graphics& g) {
    using namespace valoric::design;
    g.fillAll(getTokens().color.bg);
}

void MainComponent::resized() {
    using namespace valoric::design;
    const auto& t = getTokens();
    auto bounds = getLocalBounds();

    toolbar.setBounds(bounds.removeFromTop(48));
    auto bottomPanel = bounds.removeFromBottom(200);
    auto rightPanel = bounds.removeFromRight(240);
    auto leftPanel = bounds.removeFromLeft(200);

    sidebar.setBounds(leftPanel);
    canvas.setBounds(bounds);
    inspector.setBounds(rightPanel);
    chatPanel.setBounds(bottomPanel);
}

void MainComponent::wireEvents() {
    chatPanel.onSend = [](const juce::String& msg) {
        // Golem AI proposal seam — NOT PROVEN without a provisioned key
        juce::Logger::writeToLog("Golem request: " + msg);
    };

    toolbar.onGolem = [this]() {
        // TODO: toggle chat panel
    };

    toolbar.onPublish = []() {
        // Build/export pipeline — generates full-stack app with audio
        juce::Logger::writeToLog("Publish: build full-stack app with audio");
    };
}

// --- MainWindow -------------------------------------------------------------

MainWindow::MainWindow()
    : juce::DocumentWindow("Valoric",
                            juce::Colours::black,
                            juce::DocumentWindow::allButtons) {
    // Apply the design system
    lookAndFeel = std::make_unique<design::ValoricLookAndFeel>();
    juce::Desktop::getInstance().setDefaultLookAndFeel(lookAndFeel.get());

    // Create and own the main component
    auto mainComp = std::make_unique<MainComponent>();
    setContentNonOwned(mainComp.release(), true);

    setUsingNativeTitleBar(true);
    setVisible(true);
    setResizable(true, true);
    setResizeLimits(1024, 700, 3840, 2160);
    centreWithSize(1440, 900);
}

void MainWindow::closeButtonPressed() {
    juce::JUCEApplication::getInstance()->systemRequestedQuit();
}

} // namespace valoric::ui
