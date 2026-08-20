#include "ui/MainWindow.h"

//==============================================================================
class ValoricApplication : public juce::JUCEApplication {
public:
    ValoricApplication() = default;

    const juce::String getApplicationName() override { return "Valoric"; }
    const juce::String getApplicationVersion() override { return "0.1.0"; }
    bool moreThanOneInstanceAllowed() override { return true; }

    void initialise(const juce::String& /*commandLine*/) override {
        mainWindow = std::make_unique<valoric::ui::MainWindow>();
    }

    void shutdown() override {
        mainWindow.reset();
    }

    void systemRequestedQuit() override {
        quit();
    }

    void anotherInstanceStarted(const juce::String& /*commandLine*/) override {}

private:
    std::unique_ptr<valoric::ui::MainWindow> mainWindow;
};

//==============================================================================
START_JUCE_APPLICATION(ValoricApplication)
