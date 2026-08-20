#include "Toolbar.h"
#include "../design/Tokens.h"

namespace valoric::ui {

Toolbar::Toolbar() {
    addAndMakeVisible(insertBtn);
    addAndMakeVisible(resetBtn);
    addAndMakeVisible(playBtn);
    addAndMakeVisible(zoomOutBtn);
    addAndMakeVisible(zoomInBtn);
    addAndMakeVisible(fitBtn);
    addAndMakeVisible(golemBtn);
    addAndMakeVisible(publishBtn);

    insertBtn.onClick = [this]() { if (onInsert) onInsert(); };
    resetBtn.onClick = [this]() { if (onReset) onReset(); };
    playBtn.onClick = [this]() { if (onPlay) onPlay(); };
    zoomOutBtn.onClick = [this]() { if (onZoomOut) onZoomOut(); };
    zoomInBtn.onClick = [this]() { if (onZoomIn) onZoomIn(); };
    fitBtn.onClick = [this]() { if (onFit) onFit(); };
    golemBtn.onClick = [this]() { if (onGolem) onGolem(); };
    publishBtn.onClick = [this]() { if (onPublish) onPublish(); };
}

void Toolbar::paint(juce::Graphics& g) {
    using namespace valoric::design;
    const auto& t = getTokens();
    g.fillAll(t.color.surface);
    g.setColour(t.color.border);
    g.drawHorizontalLine(getHeight() - 1, 0, static_cast<float>(getWidth()));
}

void Toolbar::resized() {
    using namespace valoric::design;
    const auto& t = getTokens();
    auto area = getLocalBounds().reduced(static_cast<int>(t.space.s8), 0);

    // left cluster
    insertBtn.setBounds(area.removeFromLeft(70));
    area.removeFromLeft(static_cast<int>(t.space.s4));
    resetBtn.setBounds(area.removeFromLeft(70));
    area.removeFromLeft(static_cast<int>(t.space.s4));
    playBtn.setBounds(area.removeFromLeft(70));

    // center cluster
    auto centerW = 120;
    auto centerX = (getWidth() - centerW) / 2;
    zoomOutBtn.setBounds(centerX, 0, 30, getHeight());
    zoomInBtn.setBounds(centerX + 30, 0, 30, getHeight());
    fitBtn.setBounds(centerX + 60, 0, 60, getHeight());

    // right cluster
    auto rightW = 70;
    golemBtn.setBounds(getWidth() - rightW - static_cast<int>(t.space.s8), 0, rightW, getHeight());
    publishBtn.setBounds(getWidth() - rightW * 2 - static_cast<int>(t.space.s16), 0, rightW, getHeight());
}

} // namespace valoric::ui
