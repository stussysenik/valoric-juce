#pragma once
#include <juce_gui_basics/juce_gui_basics.h>

namespace valoric::design {

/**
 * Design tokens — closed set. Every pixel resolves from a named token;
 * no literal invented at render time.
 *
 * Reference: ~/Desktop/valoric/DESIGN.md
 * These mirror the TypeScript seam's token contract exactly.
 */

struct ColorToken {
    juce::Colour bg{0xFF0E0E10};
    juce::Colour surface{0xFF17171C};
    juce::Colour surface2{0xFF1F1F26};
    juce::Colour border{0xFF2C2C35};
    juce::Colour borderStrong{0xFF3A3A45};
    juce::Colour text{0xFFEDEDF0};
    juce::Colour textDim{0xFF9A9AA6};
    juce::Colour textFaint{0xFF63636E};
    juce::Colour accent{0xFF5C7CFF};
    juce::Colour accentHover{0xFF7192FF};
    juce::Colour accentPressed{0xFF4665E0};
    juce::Colour danger{0xFFFF5C5C};
    juce::Colour ok{0xFF4ADE80};
};

struct TypeToken {
    float display{28.0f};
    float title{20.0f};
    float heading{15.0f};
    float body{13.0f};
    float label{12.0f};
    float caption{11.0f};
};

struct SpaceToken {
    float s2{2.0f};
    float s4{4.0f};
    float s8{8.0f};
    float s12{12.0f};
    float s16{16.0f};
    float s24{24.0f};
    float s32{32.0f};
    float s48{48.0f};
    float s64{64.0f};
};

struct RadiusToken {
    float control{2.0f};
    float card{4.0f};
    float panel{6.0f};
    float dialog{8.0f};
    float pill{999.0f};
};

struct MotionToken {
    int instant{0};
    int fast{90};
    int base_{150};
    int slow{240};
    int deliberate{360};
};

/** The complete design token set. Single source of truth. */
struct Tokens {
    ColorToken color;
    TypeToken type;
    SpaceToken space;
    RadiusToken radius;
    MotionToken motion;
};

const Tokens& getTokens();

} // namespace valoric::design
