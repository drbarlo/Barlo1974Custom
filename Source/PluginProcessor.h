#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>
#include "Marshall1836DSP.h"
#include <array>
#include <atomic>
#include <memory>

class Barlo1836TMBAudioProcessor : public juce::AudioProcessor
{
public:
    static constexpr int kNumBands  = M1836GyratorGE7Block::kNumBands;
    static constexpr int kRouteOff  = 0;
    static constexpr int kRoutePre  = 1;
    static constexpr int kRoutePost = 2;

    Barlo1836TMBAudioProcessor();
    ~Barlo1836TMBAudioProcessor() override = default;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;

    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return JucePlugin_Name; }

    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.02; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    juce::AudioProcessorValueTreeState& getAPVTS() { return apvts; }
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

    float getCurrentSagLevel() const noexcept { return sagMeterAtomic.load (std::memory_order_relaxed); }

    static const std::array<const char*, kNumBands> kBandParamIDs;
    static const std::array<const char*, kNumBands> kBandLabels;

private:
    void resetSmoothersForRate (double osRate);

    juce::AudioProcessorValueTreeState apvts;

    std::atomic<float>* normVolParam   = nullptr;
    std::atomic<float>* normToneParam  = nullptr;
    std::atomic<float>* tmbVolParam    = nullptr;
    std::atomic<float>* bassParam      = nullptr;
    std::atomic<float>* midParam       = nullptr;
    std::atomic<float>* trebParam      = nullptr;
    std::atomic<float>* outDbParam     = nullptr;

    std::atomic<float>* inputHiParam   = nullptr; // 1 = HI, 0 = LO -6dB
    std::atomic<float>* channelParam   = nullptr; // 0 = NORMAL, 1 = TMB, 2 = JUMPED
    std::atomic<float>* v1_5751Param   = nullptr; // 1 = 5751, 0 = 12AX7
    std::atomic<float>* powerModeParam = nullptr; // 0 = 18W EL84, 1 = 30W 5881, 2 = 36W EL34
    std::atomic<float>* rectSSParam    = nullptr; // 0 = TUBE (EZ81/GZ34), 1 = SS
    std::atomic<float>* activeParam    = nullptr;

    std::atomic<float>* osModeParam    = nullptr;
    std::atomic<float>* autoHqParam    = nullptr;

    std::atomic<float>* ge7RouteParam   = nullptr;
    std::atomic<float>* shelfRouteParam = nullptr;
    std::array<std::atomic<float>*, kNumBands> bandParams {};
    std::atomic<float>* ge7LevelParam   = nullptr;
    std::atomic<float>* shelfLowParam   = nullptr;
    std::atomic<float>* shelfHighParam  = nullptr;

    juce::SmoothedValue<float> smoothNormVol;
    juce::SmoothedValue<float> smoothNormTone;
    juce::SmoothedValue<float> smoothTmbVol;
    juce::SmoothedValue<float> smoothBass;
    juce::SmoothedValue<float> smoothMid;
    juce::SmoothedValue<float> smoothTreb;
    juce::SmoothedValue<float> smoothOutGain;

    std::array<juce::SmoothedValue<float>, kNumBands> smoothBandDb;
    juce::SmoothedValue<float> smoothGe7LevelGain;
    juce::SmoothedValue<float> smoothShelfLowDb;
    juce::SmoothedValue<float> smoothShelfHighDb;
    juce::SmoothedValue<float> smoothBypassMix;

    std::array<std::unique_ptr<juce::dsp::Oversampling<float>>, 3> oversamplers;
    std::array<std::array<M1836ChannelEngine, 2>, 3> engines;
    std::array<double, 3> osRates { 88200.0, 176400.0, 352800.0 };

    int activeOsIndex  = 0;
    int lastGe7Route   = kRoutePre;
    int lastShelfRoute = kRoutePost;

    juce::AudioBuffer<float> dryBuffer;
    std::atomic<float> sagMeterAtomic { 0.0f };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (Barlo1836TMBAudioProcessor)
};
