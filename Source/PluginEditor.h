#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "PluginProcessor.h"
#include <array>
#include <memory>

class Plexi1836LookAndFeel : public juce::LookAndFeel_V4
{
public:
    static constexpr int kThumbRadius = 12;

    int getSliderThumbRadius (juce::Slider&) override { return kThumbRadius; }

    void drawRotarySlider (juce::Graphics& g,
                           int x, int y, int width, int height,
                           float sliderPosProportional,
                           float rotaryStartAngle,
                           float rotaryEndAngle,
                           juce::Slider& slider) override;

    void drawLinearSlider (juce::Graphics& g,
                           int x, int y, int width, int height,
                           float sliderPos,
                           float minSliderPos,
                           float maxSliderPos,
                           const juce::Slider::SliderStyle style,
                           juce::Slider& slider) override;
};

class Barlo1836TMBAudioProcessorEditor : public juce::AudioProcessorEditor,
                                         private juce::Timer
{
public:
    explicit Barlo1836TMBAudioProcessorEditor (Barlo1836TMBAudioProcessor&);
    ~Barlo1836TMBAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;
    void mouseDown (const juce::MouseEvent& e) override;

private:
    void timerCallback() override;
    void configureMarshallKnob (juce::Slider& knob, double defaultVal, const juce::String& suffix);
    void configureFader (juce::Slider& fader, juce::Colour capColour);
    void stylePillButton (juce::TextButton& btn, juce::Colour onBg, juce::Colour onText = juce::Colours::white);
    void syncButtonsFromParams();
    void resetGe7Flat();
    void resetShelfFlat();
    void drawMiniToggle (juce::Graphics& g,
                         juce::Rectangle<int> area,
                         const juce::String& topLabel,
                         const juce::String& bottomLabel,
                         bool isBottomSelected,
                         juce::Colour activeCol);

    Barlo1836TMBAudioProcessor& audioProcessor;
    Plexi1836LookAndFeel lnf;

    // 7 Classic Black & Gold Marshall Skirted Knobs
    juce::Slider normVolKnob;
    juce::Slider normToneKnob;
    juce::Slider tmbVolKnob;
    juce::Slider bassKnob;
    juce::Slider midKnob;
    juce::Slider trebKnob;
    juce::Slider outKnob;

    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> normVolAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> normToneAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> tmbVolAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> bassAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> midAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> trebAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> outAttach;

    // 3-Way Channel Patch Buttons (NORMAL / TMB / JUMPED)
    juce::TextButton chNormBtn   { "NORMAL" };
    juce::TextButton chTmbBtn    { "TMB" };
    juce::TextButton chJumpedBtn { "JUMPED (LTP)" };

    // 3-Way Cathode-Biased Power Stage Buttons (18W EL84 / 30W 5881 / 36W EL34)
    juce::TextButton pwrEL84Btn { "18W EL84 (RS OT)" };
    juce::TextButton pwr5881Btn { "30W 5881 (PLEXI)" };
    juce::TextButton pwrEL34Btn { "36W EL34 (PLEXI)" };

    // Top bar controls
    juce::TextButton os2xBtn   { "2x" };
    juce::TextButton os4xBtn   { "4x" };
    juce::TextButton os8xBtn   { "8x" };
    juce::TextButton autoHqBtn { "AUTO 8x MIXDOWN" };
    juce::TextButton powerBtn  { "ACTIVE" };

    // Split-routed EQ controls
    juce::TextButton ge7PreBtn  { "PRE" };
    juce::TextButton ge7PostBtn { "POST" };
    juce::TextButton ge7OffBtn  { "OFF" };
    juce::TextButton ge7FlatBtn { "FLAT" };

    juce::TextButton shelfPreBtn  { "PRE" };
    juce::TextButton shelfPostBtn { "POST" };
    juce::TextButton shelfOffBtn  { "OFF" };
    juce::TextButton shelfFlatBtn { "FLAT" };

    std::array<juce::Slider, Barlo1836TMBAudioProcessor::kNumBands> bandSliders;
    juce::Slider ge7LevelSlider;
    juce::Slider shelfLowSlider;
    juce::Slider shelfHighSlider;

    std::array<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>,
               Barlo1836TMBAudioProcessor::kNumBands> bandAttachments;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> ge7LevelAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> shelfLowAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> shelfHighAttach;

    // Tactile chrome mini-toggle hitboxes
    juce::Rectangle<int> inputToggleBounds;
    juce::Rectangle<int> v1ToggleBounds;
    juce::Rectangle<int> rectToggleBounds;

    // Cached UI state
    bool isHiInput   = true;
    int  channelMode = 1;
    bool isV1_5751   = false;
    int  powerMode   = 0;
    bool isSSRect    = false;
    bool isActive    = true;
    int  ge7Route    = Barlo1836TMBAudioProcessor::kRoutePre;
    int  shelfRoute  = Barlo1836TMBAudioProcessor::kRoutePost;
    int  osMode      = 0;
    bool autoHq      = true;
    float displaySag = 0.0f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (Barlo1836TMBAudioProcessorEditor)
};
