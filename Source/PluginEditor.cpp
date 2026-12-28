#include "PluginEditor.h"

void Plexi1836LookAndFeel::drawRotarySlider (juce::Graphics& g,
                                             int x, int y, int width, int height,
                                             float sliderPosProportional,
                                             float rotaryStartAngle,
                                             float rotaryEndAngle,
                                             juce::Slider& slider)
{
    const bool isDimmed = ! slider.isEnabled();
    const float alpha = isDimmed ? 0.38f : 1.0f;

    const float boundsSize = static_cast<float> (std::min (width, height));
    const float cx = static_cast<float> (x) + static_cast<float> (width) * 0.5f;
    const float cy = static_cast<float> (y) + static_cast<float> (height) * 0.5f;
    const float radius = boundsSize * 0.34f;
    const float angle = rotaryStartAngle + sliderPosProportional * (rotaryEndAngle - rotaryStartAngle);

    // Classic Plexi dial tick marks around gold faceplate
    const int numTicks = 10;
    const float tickInner = radius + 4.5f;
    const float tickOuter = radius + 8.5f;
    for (int i = 0; i <= numTicks; ++i)
    {
        const float frac = static_cast<float> (i) / static_cast<float> (numTicks);
        const float a = rotaryStartAngle + frac * (rotaryEndAngle - rotaryStartAngle) - juce::MathConstants<float>::halfPi;
        const bool major = (i == 0 || i == numTicks || i == numTicks / 2);
        g.setColour ((major ? juce::Colour (0xff12100d) : juce::Colour (0xff524224)).withAlpha (alpha));
        g.drawLine (cx + std::cos (a) * tickInner,
                    cy + std::sin (a) * tickInner,
                    cx + std::cos (a) * (major ? tickOuter + 1.8f : tickOuter),
                    cy + std::sin (a) * (major ? tickOuter + 1.8f : tickOuter),
                    major ? 1.8f : 1.0f);
    }

    // Classic 1966 Marshall Black Skirted Knob with Brushed Gold Cap
    g.setColour (juce::Colours::black.withAlpha (0.42f * alpha));
    g.fillEllipse (cx - radius + 1.8f, cy - radius + 3.0f, radius * 2.0f, radius * 2.0f);

    juce::ColourGradient skirtGrad (juce::Colour (0xff3a3c42).withAlpha (alpha), cx - radius * 0.4f, cy - radius * 0.6f,
                                    juce::Colour (0xff101114).withAlpha (alpha), cx + radius * 0.5f, cy + radius * 0.7f, false);
    g.setGradientFill (skirtGrad);
    g.fillEllipse (cx - radius, cy - radius, radius * 2.0f, radius * 2.0f);
    g.setColour (juce::Colour (0xff565961).withAlpha (alpha));
    g.drawEllipse (cx - radius, cy - radius, radius * 2.0f, radius * 2.0f, 1.0f);

    // Gold top cap
    const float capR = radius * 0.68f;
    juce::ColourGradient goldCap (juce::Colour (0xfff2d27a).withAlpha (alpha), cx - capR * 0.5f, cy - capR * 0.6f,
                                  juce::Colour (0xffa87e2d).withAlpha (alpha), cx + capR * 0.5f, cy + capR * 0.7f, false);
    g.setGradientFill (goldCap);
    g.fillEllipse (cx - capR, cy - capR, capR * 2.0f, capR * 2.0f);
    g.setColour (juce::Colour (0xff6b4d16).withAlpha (alpha));
    g.drawEllipse (cx - capR, cy - capR, capR * 2.0f, capR * 2.0f, 0.9f);

    // Crisp black pointer notch across skirt & gold cap
    const float ptrAngle = angle - juce::MathConstants<float>::halfPi;
    const float cosA = std::cos (ptrAngle);
    const float sinA = std::sin (ptrAngle);
    g.setColour (juce::Colour (0xff101010).withAlpha (alpha));
    g.drawLine (cx + cosA * (capR * 0.18f), cy + sinA * (capR * 0.18f),
                cx + cosA * (radius * 0.94f), cy + sinA * (radius * 0.94f), 2.5f);
    g.setColour (juce::Colour (0xfffaf6eb).withAlpha (alpha));
    g.drawLine (cx + cosA * (capR * 0.72f), cy + sinA * (capR * 0.72f),
                cx + cosA * (radius * 0.94f), cy + sinA * (radius * 0.94f), 1.6f);
}

void Plexi1836LookAndFeel::drawLinearSlider (juce::Graphics& g,
                                             int x, int y, int width, int height,
                                             float sliderPos,
                                             float minSliderPos,
                                             float maxSliderPos,
                                             const juce::Slider::SliderStyle style,
                                             juce::Slider& slider)
{
    juce::ignoreUnused (minSliderPos, maxSliderPos, style);

    const bool isDimmed = ! slider.isEnabled();
    const float alpha = isDimmed ? 0.35f : 1.0f;

    const float cx = static_cast<float> (x) + static_cast<float> (width) * 0.5f;
    const float trackTop = static_cast<float> (y) - 3.0f;
    const float trackBottom = static_cast<float> (y + height) + 3.0f;

    g.setColour (juce::Colour (0xff0b0c0e).withAlpha (alpha));
    g.fillRoundedRectangle (cx - 3.0f, trackTop, 6.0f, trackBottom - trackTop, 2.5f);

    g.setColour (juce::Colour (0xff2e3238).withAlpha (alpha));
    g.drawRoundedRectangle (cx - 3.0f, trackTop, 6.0f, trackBottom - trackTop, 2.5f, 1.0f);

    const float midY = static_cast<float> (y) + static_cast<float> (height) * 0.5f;
    g.setColour (juce::Colour (0xffb8bec7).withAlpha (alpha));
    g.drawLine (cx - 12.0f, midY, cx - 5.0f, midY, 1.2f);
    g.drawLine (cx + 5.0f, midY, cx + 12.0f, midY, 1.2f);

    const float capW = 24.0f;
    const float capH = 16.0f;
    const float capX = cx - capW * 0.5f;
    const float capY = sliderPos - capH * 0.5f;

    g.setColour (juce::Colours::black.withAlpha (0.55f * alpha));
    g.fillRoundedRectangle (capX + 1.5f, capY + 2.5f, capW, capH, 2.5f);

    juce::ColourGradient capGrad (juce::Colour (0xff3c4046).withAlpha (alpha), capX, capY,
                                  juce::Colour (0xff17191c).withAlpha (alpha), capX, capY + capH, false);
    g.setGradientFill (capGrad);
    g.fillRoundedRectangle (capX, capY, capW, capH, 2.5f);

    g.setColour (juce::Colour (0xff5a6069).withAlpha (alpha));
    g.drawRoundedRectangle (capX, capY, capW, capH, 2.5f, 1.0f);

    const auto accentHex = slider.getProperties().getWithDefault ("capLineColour", juce::String ("fff4f1e6")).toString();
    g.setColour (juce::Colour::fromString (accentHex).withAlpha (alpha));
    g.fillRect (capX + 2.0f, sliderPos - 1.1f, capW - 4.0f, 2.2f);
}

Barlo1836TMBAudioProcessorEditor::Barlo1836TMBAudioProcessorEditor (Barlo1836TMBAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    setLookAndFeel (&lnf);
    setSize (740, 732);

    auto& apvts = audioProcessor.getAPVTS();

    configureMarshallKnob (normVolKnob,  6.0, "");
    configureMarshallKnob (normToneKnob, 7.0, "");
    configureMarshallKnob (tmbVolKnob,   6.0, "");
    configureMarshallKnob (bassKnob,     5.5, "");
    configureMarshallKnob (midKnob,      6.5, "");
    configureMarshallKnob (trebKnob,     6.5, "");
    configureMarshallKnob (outKnob,      0.0, " dB");

    for (auto* k : { &normVolKnob, &normToneKnob, &tmbVolKnob, &bassKnob, &midKnob, &trebKnob, &outKnob })
        addAndMakeVisible (*k);

    normVolAttach  = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "normVol",  normVolKnob);
    normToneAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "normTone", normToneKnob);
    tmbVolAttach   = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "tmbVol",   tmbVolKnob);
    bassAttach     = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "bass",     bassKnob);
    midAttach      = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "mid",      midKnob);
    trebAttach     = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "treb",     trebKnob);
    outAttach      = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "outDb",    outKnob);

    const juce::Colour goldOn  (0xffb57414);
    const juce::Colour blueOn  (0xff1b5e91);
    const juce::Colour redOn   (0xffa62626);
    const juce::Colour greenOn (0xff237a43);

    stylePillButton (chNormBtn,   goldOn);
    stylePillButton (chTmbBtn,    goldOn);
    stylePillButton (chJumpedBtn, redOn);

    auto setChannel = [this] (int idx)
    {
        if (auto* param = audioProcessor.getAPVTS().getParameter ("channelMode"))
            param->setValueNotifyingHost (param->convertTo0to1 (static_cast<float> (idx)));
        syncButtonsFromParams();
    };
    chNormBtn.onClick   = [setChannel]() { setChannel (0); };
    chTmbBtn.onClick    = [setChannel]() { setChannel (1); };
    chJumpedBtn.onClick = [setChannel]() { setChannel (2); };

    stylePillButton (pwrEL84Btn, goldOn);
    stylePillButton (pwr5881Btn, blueOn);
    stylePillButton (pwrEL34Btn, redOn);

    auto setPowerMode = [this] (int idx)
    {
        if (auto* param = audioProcessor.getAPVTS().getParameter ("powerMode"))
            param->setValueNotifyingHost (param->convertTo0to1 (static_cast<float> (idx)));
        syncButtonsFromParams();
    };
    pwrEL84Btn.onClick = [setPowerMode]() { setPowerMode (0); };
    pwr5881Btn.onClick = [setPowerMode]() { setPowerMode (1); };
    pwrEL34Btn.onClick = [setPowerMode]() { setPowerMode (2); };

    stylePillButton (os2xBtn, goldOn);
    stylePillButton (os4xBtn, goldOn);
    stylePillButton (os8xBtn, goldOn);
    stylePillButton (autoHqBtn, greenOn);
    stylePillButton (powerBtn, redOn);

    auto setOsMode = [this] (int idx)
    {
        if (auto* param = audioProcessor.getAPVTS().getParameter ("osMode"))
            param->setValueNotifyingHost (param->convertTo0to1 (static_cast<float> (idx)));
        syncButtonsFromParams();
    };
    os2xBtn.onClick = [setOsMode]() { setOsMode (0); };
    os4xBtn.onClick = [setOsMode]() { setOsMode (1); };
    os8xBtn.onClick = [setOsMode]() { setOsMode (2); };

    autoHqBtn.onClick = [this]()
    {
        if (auto* param = audioProcessor.getAPVTS().getParameter ("autoHqRender"))
        {
            const bool next = ! (audioProcessor.getAPVTS().getRawParameterValue ("autoHqRender")->load() > 0.5f);
            param->setValueNotifyingHost (next ? 1.0f : 0.0f);
        }
        syncButtonsFromParams();
    };

    powerBtn.onClick = [this]()
    {
        if (auto* param = audioProcessor.getAPVTS().getParameter ("active"))
        {
            const bool next = ! (audioProcessor.getAPVTS().getRawParameterValue ("active")->load() > 0.5f);
            param->setValueNotifyingHost (next ? 1.0f : 0.0f);
        }
        syncButtonsFromParams();
    };

    for (auto* b : { &chNormBtn, &chTmbBtn, &chJumpedBtn, &pwrEL84Btn, &pwr5881Btn, &pwrEL34Btn,
                     &os2xBtn, &os4xBtn, &os8xBtn, &autoHqBtn, &powerBtn })
        addAndMakeVisible (*b);

    stylePillButton (ge7PreBtn, greenOn);
    stylePillButton (ge7PostBtn, blueOn);
    stylePillButton (ge7OffBtn, juce::Colour (0xff565b63));
    stylePillButton (ge7FlatBtn, juce::Colour (0xff494e57));

    stylePillButton (shelfPreBtn, greenOn);
    stylePillButton (shelfPostBtn, blueOn);
    stylePillButton (shelfOffBtn, juce::Colour (0xff565b63));
    stylePillButton (shelfFlatBtn, juce::Colour (0xff494e57));

    auto setGe7Route = [this] (int r)
    {
        if (auto* param = audioProcessor.getAPVTS().getParameter ("ge7Route"))
            param->setValueNotifyingHost (param->convertTo0to1 (static_cast<float> (r)));
        syncButtonsFromParams();
    };
    ge7PreBtn.onClick  = [setGe7Route]() { setGe7Route (Barlo1836TMBAudioProcessor::kRoutePre); };
    ge7PostBtn.onClick = [setGe7Route]() { setGe7Route (Barlo1836TMBAudioProcessor::kRoutePost); };
    ge7OffBtn.onClick  = [setGe7Route]() { setGe7Route (Barlo1836TMBAudioProcessor::kRouteOff); };
    ge7FlatBtn.onClick = [this]() { resetGe7Flat(); };

    auto setShelfRoute = [this] (int r)
    {
        if (auto* param = audioProcessor.getAPVTS().getParameter ("shelfRoute"))
            param->setValueNotifyingHost (param->convertTo0to1 (static_cast<float> (r)));
        syncButtonsFromParams();
    };
    shelfPreBtn.onClick  = [setShelfRoute]() { setShelfRoute (Barlo1836TMBAudioProcessor::kRoutePre); };
    shelfPostBtn.onClick = [setShelfRoute]() { setShelfRoute (Barlo1836TMBAudioProcessor::kRoutePost); };
    shelfOffBtn.onClick  = [setShelfRoute]() { setShelfRoute (Barlo1836TMBAudioProcessor::kRouteOff); };
    shelfFlatBtn.onClick = [this]() { resetShelfFlat(); };

    for (auto* b : { &ge7PreBtn, &ge7PostBtn, &ge7OffBtn, &ge7FlatBtn,
                     &shelfPreBtn, &shelfPostBtn, &shelfOffBtn, &shelfFlatBtn })
        addAndMakeVisible (*b);

    const juce::Colour bandCapCol  (0xfff4f1e6);
    const juce::Colour levelCapCol (0xff56ccff);
    const juce::Colour shelfCapCol (0xffffb84d);

    for (int i = 0; i < Barlo1836TMBAudioProcessor::kNumBands; ++i)
    {
        auto& s = bandSliders[static_cast<size_t> (i)];
        configureFader (s, bandCapCol);
        addAndMakeVisible (s);
        bandAttachments[static_cast<size_t> (i)] =
            std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (
                apvts, Barlo1836TMBAudioProcessor::kBandParamIDs[static_cast<size_t> (i)], s);
    }

    configureFader (ge7LevelSlider, levelCapCol);
    addAndMakeVisible (ge7LevelSlider);
    ge7LevelAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "ge7Level", ge7LevelSlider);

    configureFader (shelfLowSlider, shelfCapCol);
    addAndMakeVisible (shelfLowSlider);
    shelfLowAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "shelfLow666", shelfLowSlider);

    configureFader (shelfHighSlider, shelfCapCol);
    addAndMakeVisible (shelfHighSlider);
    shelfHighAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "shelfHigh666", shelfHighSlider);

    syncButtonsFromParams();
    startTimerHz (30);
}

Barlo1836TMBAudioProcessorEditor::~Barlo1836TMBAudioProcessorEditor()
{
    stopTimer();
    setLookAndFeel (nullptr);
}

void Barlo1836TMBAudioProcessorEditor::configureMarshallKnob (juce::Slider& knob, double defaultVal, const juce::String& suffix)
{
    knob.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    knob.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
    knob.setDoubleClickReturnValue (true, defaultVal);
    knob.setPopupDisplayEnabled (true, true, this);
    if (suffix.isNotEmpty())
        knob.setTextValueSuffix (suffix);
    knob.setRotaryParameters (juce::MathConstants<float>::pi * 1.25f,
                              juce::MathConstants<float>::pi * 2.75f,
                              true);
}

void Barlo1836TMBAudioProcessorEditor::configureFader (juce::Slider& fader, juce::Colour capColour)
{
    fader.setSliderStyle (juce::Slider::LinearVertical);
    fader.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
    fader.setDoubleClickReturnValue (true, 0.0);
    fader.setPopupDisplayEnabled (true, true, this);
    fader.setTextValueSuffix (" dB");
    fader.setVelocityBasedMode (false);
    fader.getProperties().set ("capLineColour", capColour.toString());
}

void Barlo1836TMBAudioProcessorEditor::stylePillButton (juce::TextButton& btn, juce::Colour onBg, juce::Colour onText)
{
    btn.setClickingTogglesState (false);
    btn.setColour (juce::TextButton::buttonColourId, juce::Colour (0xff23262c));
    btn.setColour (juce::TextButton::buttonOnColourId, onBg);
    btn.setColour (juce::TextButton::textColourOffId, juce::Colour (0xffc0c4cc));
    btn.setColour (juce::TextButton::textColourOnId, onText);
}

void Barlo1836TMBAudioProcessorEditor::resetGe7Flat()
{
    auto& apvts = audioProcessor.getAPVTS();
    for (int i = 0; i < Barlo1836TMBAudioProcessor::kNumBands; ++i)
    {
        if (auto* p = apvts.getParameter (Barlo1836TMBAudioProcessor::kBandParamIDs[static_cast<size_t> (i)]))
            p->setValueNotifyingHost (p->convertTo0to1 (0.0f));
    }
    if (auto* lvl = apvts.getParameter ("ge7Level"))
        lvl->setValueNotifyingHost (lvl->convertTo0to1 (0.0f));
}

void Barlo1836TMBAudioProcessorEditor::resetShelfFlat()
{
    auto& apvts = audioProcessor.getAPVTS();
    if (auto* lo = apvts.getParameter ("shelfLow666"))
        lo->setValueNotifyingHost (lo->convertTo0to1 (0.0f));
    if (auto* hi = apvts.getParameter ("shelfHigh666"))
        hi->setValueNotifyingHost (hi->convertTo0to1 (0.0f));
}

void Barlo1836TMBAudioProcessorEditor::syncButtonsFromParams()
{
    auto& apvts = audioProcessor.getAPVTS();

    isHiInput   = (apvts.getRawParameterValue ("inputHi")->load() > 0.5f);
    channelMode = juce::jlimit (0, 2, static_cast<int> (std::round (apvts.getRawParameterValue ("channelMode")->load())));
    isV1_5751   = (apvts.getRawParameterValue ("v1_5751")->load() > 0.5f);
    powerMode   = juce::jlimit (0, 2, static_cast<int> (std::round (apvts.getRawParameterValue ("powerMode")->load())));
    isSSRect    = (apvts.getRawParameterValue ("rectSS")->load() > 0.5f);
    isActive    = (apvts.getRawParameterValue ("active")->load() > 0.5f);
    osMode      = juce::jlimit (0, 2, static_cast<int> (std::round (apvts.getRawParameterValue ("osMode")->load())));
    autoHq      = (apvts.getRawParameterValue ("autoHqRender")->load() > 0.5f);
    ge7Route    = juce::jlimit (0, 2, static_cast<int> (std::round (apvts.getRawParameterValue ("ge7Route")->load())));
    shelfRoute  = juce::jlimit (0, 2, static_cast<int> (std::round (apvts.getRawParameterValue ("shelfRoute")->load())));

    chNormBtn.setToggleState   (channelMode == 0, juce::dontSendNotification);
    chTmbBtn.setToggleState    (channelMode == 1, juce::dontSendNotification);
    chJumpedBtn.setToggleState (channelMode == 2, juce::dontSendNotification);

    // Visually dim inactive channel knobs while keeping both active in JUMPED mode
    const bool normActive = (channelMode == 0 || channelMode == 2);
    const bool tmbActive  = (channelMode == 1 || channelMode == 2);
    normVolKnob.setEnabled  (normActive);
    normToneKnob.setEnabled (normActive);
    tmbVolKnob.setEnabled   (tmbActive);
    bassKnob.setEnabled     (tmbActive);
    midKnob.setEnabled      (tmbActive);
    trebKnob.setEnabled     (tmbActive);

    pwrEL84Btn.setToggleState (powerMode == 0, juce::dontSendNotification);
    pwr5881Btn.setToggleState (powerMode == 1, juce::dontSendNotification);
    pwrEL34Btn.setToggleState (powerMode == 2, juce::dontSendNotification);

    os2xBtn.setToggleState (osMode == 0, juce::dontSendNotification);
    os4xBtn.setToggleState (osMode == 1, juce::dontSendNotification);
    os8xBtn.setToggleState (osMode == 2, juce::dontSendNotification);
    autoHqBtn.setToggleState (autoHq, juce::dontSendNotification);

    powerBtn.setToggleState (isActive, juce::dontSendNotification);
    powerBtn.setButtonText  (isActive ? "ACTIVE" : "BYPASS");

    ge7PreBtn.setToggleState  (ge7Route == Barlo1836TMBAudioProcessor::kRoutePre, juce::dontSendNotification);
    ge7PostBtn.setToggleState (ge7Route == Barlo1836TMBAudioProcessor::kRoutePost, juce::dontSendNotification);
    ge7OffBtn.setToggleState  (ge7Route == Barlo1836TMBAudioProcessor::kRouteOff, juce::dontSendNotification);

    shelfPreBtn.setToggleState  (shelfRoute == Barlo1836TMBAudioProcessor::kRoutePre, juce::dontSendNotification);
    shelfPostBtn.setToggleState (shelfRoute == Barlo1836TMBAudioProcessor::kRoutePost, juce::dontSendNotification);
    shelfOffBtn.setToggleState  (shelfRoute == Barlo1836TMBAudioProcessor::kRouteOff, juce::dontSendNotification);

    const bool ge7Enabled = (ge7Route != Barlo1836TMBAudioProcessor::kRouteOff);
    for (auto& s : bandSliders)
        s.setEnabled (ge7Enabled);
    ge7LevelSlider.setEnabled (ge7Enabled);

    const bool shelfEnabled = (shelfRoute != Barlo1836TMBAudioProcessor::kRouteOff);
    shelfLowSlider.setEnabled (shelfEnabled);
    shelfHighSlider.setEnabled (shelfEnabled);

    repaint();
}

void Barlo1836TMBAudioProcessorEditor::timerCallback()
{
    auto& apvts = audioProcessor.getAPVTS();

    const bool pHi   = (apvts.getRawParameterValue ("inputHi")->load() > 0.5f);
    const int  pCh   = juce::jlimit (0, 2, static_cast<int> (std::round (apvts.getRawParameterValue ("channelMode")->load())));
    const bool pV1   = (apvts.getRawParameterValue ("v1_5751")->load() > 0.5f);
    const int  pPwr  = juce::jlimit (0, 2, static_cast<int> (std::round (apvts.getRawParameterValue ("powerMode")->load())));
    const bool pRect = (apvts.getRawParameterValue ("rectSS")->load() > 0.5f);
    const bool pAct  = (apvts.getRawParameterValue ("active")->load() > 0.5f);
    const int  pOs   = juce::jlimit (0, 2, static_cast<int> (std::round (apvts.getRawParameterValue ("osMode")->load())));
    const bool pHq   = (apvts.getRawParameterValue ("autoHqRender")->load() > 0.5f);
    const int  pG7   = juce::jlimit (0, 2, static_cast<int> (std::round (apvts.getRawParameterValue ("ge7Route")->load())));
    const int  pSh   = juce::jlimit (0, 2, static_cast<int> (std::round (apvts.getRawParameterValue ("shelfRoute")->load())));

    bool needsRepaint = false;
    if (pHi != isHiInput || pCh != channelMode || pV1 != isV1_5751 || pPwr != powerMode ||
        pRect != isSSRect || pAct != isActive || pOs != osMode || pHq != autoHq ||
        pG7 != ge7Route || pSh != shelfRoute)
    {
        syncButtonsFromParams();
        needsRepaint = true;
    }

    const float rawSag = audioProcessor.getCurrentSagLevel();
    const float nextSag = (rawSag > displaySag) ? (displaySag + 0.45f * (rawSag - displaySag))
                                                : (displaySag * 0.86f);
    if (std::abs (nextSag - displaySag) > 0.004f)
    {
        displaySag = nextSag;
        needsRepaint = true;
    }

    if (needsRepaint)
        repaint();
}

void Barlo1836TMBAudioProcessorEditor::mouseDown (const juce::MouseEvent& e)
{
    auto& apvts = audioProcessor.getAPVTS();
    const auto pos = e.getPosition();

    auto flipBoolParam = [&] (const char* paramId)
    {
        if (auto* p = apvts.getParameter (paramId))
        {
            const bool next = ! (apvts.getRawParameterValue (paramId)->load() > 0.5f);
            p->setValueNotifyingHost (next ? 1.0f : 0.0f);
            syncButtonsFromParams();
        }
    };

    if (inputToggleBounds.contains (pos))      flipBoolParam ("inputHi");
    else if (v1ToggleBounds.contains (pos))    flipBoolParam ("v1_5751");
    else if (rectToggleBounds.contains (pos))  flipBoolParam ("rectSS");
}

void Barlo1836TMBAudioProcessorEditor::drawMiniToggle (juce::Graphics& g,
                                                       juce::Rectangle<int> area,
                                                       const juce::String& topLabel,
                                                       const juce::String& bottomLabel,
                                                       bool isBottomSelected,
                                                       juce::Colour activeCol)
{
    const auto f = area.toFloat();
    const float cx = f.getCentreX();
    const float cy = f.getCentreY();

    g.setFont (juce::Font (juce::FontOptions (10.5f, juce::Font::bold)));
    g.setColour (! isBottomSelected ? activeCol : juce::Colour (0xff6e5b34));
    g.drawText (topLabel, area.getX(), area.getY() + 1, area.getWidth(), 15, juce::Justification::centred);

    g.setColour (isBottomSelected ? activeCol : juce::Colour (0xff6e5b34));
    g.drawText (bottomLabel, area.getX(), area.getBottom() - 16, area.getWidth(), 15, juce::Justification::centred);

    g.setColour (juce::Colours::black.withAlpha (0.40f));
    g.fillEllipse (cx - 11.0f, cy - 9.5f, 22.0f, 22.0f);

    juce::ColourGradient nutGrad (juce::Colour (0xfff0f2f5), cx - 8.5f, cy - 8.5f,
                                  juce::Colour (0xff6f757d), cx + 8.5f, cy + 8.5f, false);
    g.setGradientFill (nutGrad);
    g.fillEllipse (cx - 10.5f, cy - 10.5f, 21.0f, 21.0f);

    g.setColour (juce::Colour (0xff1a1d22));
    g.fillEllipse (cx - 6.0f, cy - 6.0f, 12.0f, 12.0f);

    const float tipY = isBottomSelected ? (cy + 10.5f) : (cy - 10.5f);
    juce::ColourGradient batGrad (juce::Colour (0xfffafbfd), cx - 3.2f, cy,
                                  juce::Colour (0xff788088), cx + 3.2f, tipY, false);
    g.setGradientFill (batGrad);
    g.drawLine (cx, cy, cx, tipY, 4.8f);
    g.fillEllipse (cx - 3.6f, tipY - 3.6f, 7.2f, 7.2f);
}

void Barlo1836TMBAudioProcessorEditor::paint (juce::Graphics& g)
{
    const float w = static_cast<float> (getWidth());
    const float h = static_cast<float> (getHeight());

    // 1. Classic 1966 Marshall Black Levant Tolex Cabinet + Gold Piping
    juce::ColourGradient tolexGrad (juce::Colour (0xff26272b), 0.0f, 0.0f,
                                    juce::Colour (0xff101114), 0.0f, h, false);
    g.setGradientFill (tolexGrad);
    g.fillAll();

    g.setColour (juce::Colour (0xff070809));
    g.drawRoundedRectangle (5.0f, 5.0f, w - 10.0f, h - 10.0f, 12.0f, 4.0f);
    g.setColour (juce::Colour (0xffd4a94e).withAlpha (0.72f));
    g.drawRoundedRectangle (8.5f, 8.5f, w - 17.0f, h - 17.0f, 10.0f, 1.8f);

    // 2. Top Utility Header Bar
    const auto topBar = juce::Rectangle<float> (18.0f, 16.0f, w - 36.0f, 40.0f);
    g.setColour (juce::Colour (0xff141518).withAlpha (0.96f));
    g.fillRoundedRectangle (topBar, 7.0f);
    g.setColour (juce::Colour (0xffa88338));
    g.drawRoundedRectangle (topBar, 7.0f, 1.2f);

    g.setColour (juce::Colour (0xfff7e2ad));
    g.setFont (juce::Font (juce::FontOptions (16.5f, juce::Font::bold)));
    g.drawText ("DR. BARLO  18/36 TMB CUSTOM", 30, 16, 320, 40, juce::Justification::centredLeft);

    g.setColour (juce::Colour (0xffc2b08a));
    g.setFont (juce::Font (juce::FontOptions (10.5f, juce::Font::bold)));
    g.drawText ("OS:", 356, 16, 28, 40, juce::Justification::centredRight);

    // 3. Brushed Gold Marshall Plexi Faceplate (y = 66..328)
    const auto plate = juce::Rectangle<float> (18.0f, 66.0f, w - 36.0f, 262.0f);
    juce::ColourGradient plexiGrad (juce::Colour (0xffe8c670), 0.0f, plate.getY(),
                                    juce::Colour (0xffb89038), 0.0f, plate.getBottom(), false);
    g.setGradientFill (plexiGrad);
    g.fillRoundedRectangle (plate, 8.0f);
    g.setColour (juce::Colour (0xff6e5119));
    g.drawRoundedRectangle (plate, 8.0f, 1.8f);

    // Dark Circuit Badge Strip inside Gold Faceplate
    g.setColour (juce::Colour (0xff16171a));
    g.fillRoundedRectangle (plate.getX() + 10.0f, plate.getY() + 10.0f, plate.getWidth() - 20.0f, 24.0f, 4.0f);

    const juce::String chStr   = (channelMode == 0) ? "NORMAL" : ((channelMode == 1) ? "TMB" : "JUMPED (DIFF LTP)");
    const juce::String pwrStr  = (powerMode == 0) ? "18W EL84 + RS OT"
                               : ((powerMode == 1) ? "30W 5881 + PLEXI OT" : "36W EL34 + PLEXI OT");
    const juce::String tubeRectName = (powerMode == 0) ? "EZ81" : "GZ34";
    const juce::String rectStr = isSSRect ? "SS RECT" : (tubeRectName + " RECT");
    const juce::String badge   = chStr
                               + "  |  V1: " + (isV1_5751 ? "5751" : "12AX7")
                               + "  |  CATHODE BIAS: " + pwrStr
                               + "  |  " + rectStr
                               + "  |  NO CAB";

    g.setColour (juce::Colour (0xfff7dea0));
    g.setFont (juce::Font (juce::FontOptions (10.6f, juce::Font::bold)));
    g.drawText (badge, plate.getX() + 14.0f, plate.getY() + 10.0f,
                plate.getWidth() - 28.0f, 24.0f, juce::Justification::centred);

    // Left Indicator Column: Classic Red Marshall Pilot Jewel + 5-seg B+ SAG Meter
    const float jewelX = 60.0f;
    const float jewelY = 148.0f;
    if (isActive)
    {
        juce::ColourGradient glow (juce::Colour (0xffff2818).withAlpha (0.75f), jewelX, jewelY,
                                   juce::Colour (0xffff2818).withAlpha (0.0f), jewelX + 24.0f, jewelY, true);
        g.setGradientFill (glow);
        g.fillEllipse (jewelX - 24.0f, jewelY - 24.0f, 48.0f, 48.0f);
    }
    g.setColour (juce::Colour (0xff3c3e44));
    g.fillEllipse (jewelX - 12.0f, jewelY - 12.0f, 24.0f, 24.0f);
    g.setColour (juce::Colour (0xff1a1212));
    g.fillEllipse (jewelX - 9.5f, jewelY - 9.5f, 19.0f, 19.0f);
    g.setColour (isActive ? juce::Colour (0xffff301c) : juce::Colour (0xff521814));
    g.fillEllipse (jewelX - 8.0f, jewelY - 8.0f, 16.0f, 16.0f);
    if (isActive)
    {
        g.setColour (juce::Colours::white.withAlpha (0.88f));
        g.fillEllipse (jewelX - 3.2f, jewelY - 4.0f, 5.0f, 5.0f);
    }
    g.setColour (juce::Colour (0xff17130c));
    g.setFont (juce::Font (juce::FontOptions (9.5f, juce::Font::bold)));
    g.drawText ("PILOT", 32, 166, 56, 14, juce::Justification::centred);

    // 5-segment B+ SAG Meter
    const auto sagBox = juce::Rectangle<float> (35.0f, 232.0f, 50.0f, 64.0f);
    g.setColour (juce::Colour (0xff18191d));
    g.fillRoundedRectangle (sagBox, 5.0f);
    g.setColour (juce::Colour (0xff5c5340));
    g.drawRoundedRectangle (sagBox, 5.0f, 1.0f);
    g.setColour (juce::Colour (0xfff6e2b8));
    g.setFont (juce::Font (juce::FontOptions (9.5f, juce::Font::bold)));
    g.drawText ("B+ SAG", sagBox.getX(), sagBox.getY() + 4.0f, sagBox.getWidth(), 13.0f, juce::Justification::centred);

    const int numSegs = 5;
    for (int s = 0; s < numSegs; ++s)
    {
        const float sx = sagBox.getX() + 6.5f + static_cast<float> (s) * 7.8f;
        const float sy = sagBox.getY() + 23.0f;
        const float thresh = (static_cast<float> (s) + 0.5f) / static_cast<float> (numSegs);
        const bool lit = (displaySag >= thresh);
        const juce::Colour litCol = (s >= 3) ? juce::Colour (0xffff5e24) : juce::Colour (0xffffc642);
        g.setColour (lit ? litCol : juce::Colour (0xff2c3138));
        g.fillRoundedRectangle (sx, sy, 6.2f, 30.0f, 1.5f);
    }

    // Faceplate structural divider lines
    g.setColour (juce::Colour (0xff7d5f24));
    g.drawVerticalLine (102, plate.getY() + 42.0f, plate.getBottom() - 10.0f);
    g.drawVerticalLine (278, 108.0f, 212.0f);
    g.drawVerticalLine (614, 108.0f, 212.0f);
    g.drawHorizontalLine (218, 110.0f, plate.getRight() - 12.0f);

    // Channel group micro-headers above knobs
    g.setFont (juce::Font (juce::FontOptions (9.5f, juce::Font::bold)));
    g.setColour (juce::Colour (0xff2e220d));
    g.drawText ("NORMAL CH (180 DEG)", 114, 104, 158, 12, juce::Justification::centred);
    g.drawText ("TMB PLEXI CH (0 DEG)", 286, 104, 322, 12, juce::Justification::centred);
    g.drawText ("OUTPUT",              622, 104,  84, 12, juce::Justification::centred);

    // 7 Knob Labels
    g.setFont (juce::Font (juce::FontOptions (10.5f, juce::Font::bold)));
    const float normAlpha = (channelMode == 0 || channelMode == 2) ? 1.0f : 0.42f;
    const float tmbAlpha  = (channelMode == 1 || channelMode == 2) ? 1.0f : 0.42f;

    g.setColour (juce::Colour (0xff15120c).withAlpha (normAlpha));
    g.drawText ("NORM VOL",  normVolKnob.getX() - 4,  normVolKnob.getBottom() + 2,  normVolKnob.getWidth() + 8,  15, juce::Justification::centred);
    g.drawText ("NORM TONE", normToneKnob.getX() - 4, normToneKnob.getBottom() + 2, normToneKnob.getWidth() + 8, 15, juce::Justification::centred);

    g.setColour (juce::Colour (0xff15120c).withAlpha (tmbAlpha));
    g.drawText ("TMB VOL",   tmbVolKnob.getX() - 4,   tmbVolKnob.getBottom() + 2,   tmbVolKnob.getWidth() + 8,   15, juce::Justification::centred);
    g.drawText ("BASS",      bassKnob.getX() - 4,     bassKnob.getBottom() + 2,     bassKnob.getWidth() + 8,     15, juce::Justification::centred);
    g.drawText ("MIDDLE",    midKnob.getX() - 4,      midKnob.getBottom() + 2,      midKnob.getWidth() + 8,      15, juce::Justification::centred);
    g.drawText ("TREBLE",    trebKnob.getX() - 4,     trebKnob.getBottom() + 2,     trebKnob.getWidth() + 8,     15, juce::Justification::centred);

    g.setColour (juce::Colour (0xff15120c));
    g.drawText ("OUT LVL",   outKnob.getX() - 4,      outKnob.getBottom() + 2,      outKnob.getWidth() + 8,      15, juce::Justification::centred);

    // Bottom Strip Section Headers
    g.setFont (juce::Font (juce::FontOptions (10.0f, juce::Font::bold)));
    g.setColour (juce::Colour (0xff17130c));
    g.drawText ("CHANNEL PATCH",              114, 224, 144, 14, juce::Justification::centred);
    g.drawText ("POWER STAGE (CATHODE BIAS)", 534, 224, 174, 14, juce::Justification::centred);

    // 3 Hardware Chrome Mini-Toggles (HI/LO, 12AX7/5751, EZ81/GZ34 vs SS)
    const juce::Colour darkInk (0xff14110b);
    drawMiniToggle (g, inputToggleBounds, "HI IN",      "LO -6dB",  ! isHiInput, darkInk);
    drawMiniToggle (g, v1ToggleBounds,    "12AX7",      "5751",     isV1_5751,   isV1_5751 ? juce::Colour (0xff104875) : darkInk);
    drawMiniToggle (g, rectToggleBounds,  tubeRectName, "SS RECT",  isSSRect,    isSSRect  ? juce::Colour (0xff104875) : darkInk);

    // 4. Recessed Charcoal Split-Routed EQ Bay (7-Band GE-7 + 666 Hz Split Shelf, y = 338..680)
    const auto eqPanel = juce::Rectangle<float> (18.0f, 338.0f, w - 36.0f, 342.0f);
    g.setColour (juce::Colour (0xff1a1c20));
    g.fillRoundedRectangle (eqPanel, 8.0f);
    g.setColour (juce::Colour (0xff484c54));
    g.drawRoundedRectangle (eqPanel, 8.0f, 1.5f);

    g.setFont (juce::Font (juce::FontOptions (11.5f, juce::Font::bold)));
    g.setColour (ge7Route == Barlo1836TMBAudioProcessor::kRouteOff ? juce::Colour (0xff656a73) : juce::Colour (0xfff4f1e6));
    g.drawText ("7-BAND GYRATOR GE-7", 30, 350, 175, 22, juce::Justification::centredLeft);

    const int eqDivX = 524;
    g.setColour (juce::Colour (0xff4c515c));
    g.drawVerticalLine (eqDivX, eqPanel.getY() + 12.0f, eqPanel.getBottom() - 12.0f);

    g.setColour (shelfRoute == Barlo1836TMBAudioProcessor::kRouteOff ? juce::Colour (0xff656a73) : juce::Colour (0xffffb84d));
    g.drawText ("666 Hz SHELF", eqDivX + 12, 350, 108, 22, juce::Justification::centredLeft);

    g.setColour (juce::Colour (0xff2e3239));
    g.drawHorizontalLine (408, eqPanel.getX() + 12.0f, eqPanel.getRight() - 12.0f);

    const float gridTop    = static_cast<float> (bandSliders[0].getY() + Plexi1836LookAndFeel::kThumbRadius);
    const float gridBottom = static_cast<float> (bandSliders[0].getBottom() - Plexi1836LookAndFeel::kThumbRadius);
    const float scaleLeft  = 58.0f;
    const float scaleRight = eqPanel.getRight() - 14.0f;

    const std::array<int, 7> dbMarks = { 15, 10, 5, 0, -5, -10, -15 };
    g.setFont (juce::Font (juce::FontOptions (10.5f, juce::Font::bold)));

    for (size_t i = 0; i < dbMarks.size(); ++i)
    {
        const float frac = static_cast<float> (i) / static_cast<float> (dbMarks.size() - 1);
        const float yPos = gridTop + frac * (gridBottom - gridTop);
        const bool isZero = (dbMarks[i] == 0);

        g.setColour (isZero ? juce::Colour (0xff838995) : juce::Colour (0xff2f333b));
        g.drawHorizontalLine (static_cast<int> (std::round (yPos)), scaleLeft, scaleRight);

        g.setColour (isZero ? juce::Colour (0xfff4f1e6) : juce::Colour (0xff9da3ae));
        const juce::String txt = (dbMarks[i] > 0 ? "+" : "") + juce::String (dbMarks[i]);
        g.drawText (txt, 22, static_cast<int> (std::round (yPos)) - 7, 30, 14, juce::Justification::centredRight);
    }

    const int ge7LvlDivX = bandSliders[6].getRight() + 9;
    g.setColour (juce::Colour (0xff3a3e47));
    g.drawVerticalLine (ge7LvlDivX, 420.0f, 658.0f);

    const int labelY = bandSliders[0].getBottom() + 10;
    g.setFont (juce::Font (juce::FontOptions (12.0f, juce::Font::bold)));

    const float ge7LblAlpha = (ge7Route == Barlo1836TMBAudioProcessor::kRouteOff) ? 0.35f : 1.0f;
    g.setColour (juce::Colour (0xfff4f1e6).withAlpha (ge7LblAlpha));
    for (int i = 0; i < Barlo1836TMBAudioProcessor::kNumBands; ++i)
    {
        const auto& s = bandSliders[static_cast<size_t> (i)];
        g.drawText (Barlo1836TMBAudioProcessor::kBandLabels[static_cast<size_t> (i)],
                    s.getX() - 4, labelY, s.getWidth() + 8, 20, juce::Justification::centred);
    }
    g.setColour (juce::Colour (0xff56ccff).withAlpha (ge7LblAlpha));
    g.drawText ("LVL", ge7LevelSlider.getX() - 4, labelY, ge7LevelSlider.getWidth() + 8, 20, juce::Justification::centred);

    const float shLblAlpha = (shelfRoute == Barlo1836TMBAudioProcessor::kRouteOff) ? 0.35f : 1.0f;
    g.setColour (juce::Colour (0xffffb84d).withAlpha (shLblAlpha));
    g.drawText ("<666", shelfLowSlider.getX() - 4, labelY, shelfLowSlider.getWidth() + 8, 20, juce::Justification::centred);
    g.drawText ("666>", shelfHighSlider.getX() - 4, labelY, shelfHighSlider.getWidth() + 8, 20, juce::Justification::centred);

    // 5. Dynamic Live Signal Flow Footer Bar
    const auto flowBar = juce::Rectangle<float> (18.0f, 690.0f, w - 36.0f, 26.0f);
    g.setColour (juce::Colour (0xff141518).withAlpha (0.96f));
    g.fillRoundedRectangle (flowBar, 6.0f);
    g.setColour (juce::Colour (0xffa88338));
    g.drawRoundedRectangle (flowBar, 6.0f, 1.0f);

    juce::String flowStr = "SIGNAL FLOW:  IN";
    if (ge7Route == Barlo1836TMBAudioProcessor::kRoutePre)    flowStr += " -> [GE-7 PRE]";
    if (shelfRoute == Barlo1836TMBAudioProcessor::kRoutePre)  flowStr += " -> [666 PRE]";
    flowStr += " -> [" + chStr + " -> " + pwrStr + "]";
    if (ge7Route == Barlo1836TMBAudioProcessor::kRoutePost)   flowStr += " -> [GE-7 POST]";
    if (shelfRoute == Barlo1836TMBAudioProcessor::kRoutePost) flowStr += " -> [666 POST]";
    flowStr += " -> OUT (TO CAB)";

    g.setColour (isActive ? juce::Colour (0xfff7e2ad) : juce::Colour (0xff8a7d6c));
    g.setFont (juce::Font (juce::FontOptions (10.3f, juce::Font::bold)));
    g.drawText (isActive ? flowStr : "TRUE BYPASS  (CLICK ACTIVE TO ENGAGE)",
                flowBar.toNearestInt(), juce::Justification::centred);
}

void Barlo1836TMBAudioProcessorEditor::resized()
{
    os2xBtn.setBounds   (390, 24, 34, 24);
    os4xBtn.setBounds   (426, 24, 34, 24);
    os8xBtn.setBounds   (462, 24, 34, 24);
    autoHqBtn.setBounds (504, 24, 128, 24);
    powerBtn.setBounds  (640, 24, 66, 24);

    // 7 Marshall Knobs cleanly grouped: Normal (2) | TMB (4) | Output (1)
    const int knobSize = 72;
    const int knobY = 118;
    normVolKnob.setBounds  (118, knobY, knobSize, knobSize);
    normToneKnob.setBounds (198, knobY, knobSize, knobSize);

    tmbVolKnob.setBounds   (288, knobY, knobSize, knobSize);
    bassKnob.setBounds     (370, knobY, knobSize, knobSize);
    midKnob.setBounds      (452, knobY, knobSize, knobSize);
    trebKnob.setBounds     (534, knobY, knobSize, knobSize);

    outKnob.setBounds      (628, knobY, knobSize, knobSize);

    // Left Bottom: 3-Way Channel Patch Buttons (NORMAL / TMB / JUMPED)
    chNormBtn.setBounds   (116, 242, 140, 20);
    chTmbBtn.setBounds    (116, 266, 140, 20);
    chJumpedBtn.setBounds (116, 290, 140, 20);

    // Center Bottom: 3 Chrome Mini-Toggles (HI/LO, 12AX7/5751, EZ81/GZ34 vs SS)
    const int togY = 232;
    const int togH = 78;
    inputToggleBounds = juce::Rectangle<int> (270, togY, 82, togH);
    v1ToggleBounds    = juce::Rectangle<int> (356, togY, 82, togH);
    rectToggleBounds  = juce::Rectangle<int> (442, togY, 84, togH);

    // Right Bottom: 3-Way Cathode-Biased Power Stage Buttons
    pwrEL84Btn.setBounds (538, 242, 166, 20);
    pwr5881Btn.setBounds (538, 266, 166, 20);
    pwrEL34Btn.setBounds (538, 290, 166, 20);

    // EQ Header & Routing Bars
    ge7FlatBtn.setBounds   (456, 350, 54, 22);
    ge7PreBtn.setBounds    (64,  376, 56, 22);
    ge7PostBtn.setBounds   (124, 376, 60, 22);
    ge7OffBtn.setBounds    (188, 376, 52, 22);

    shelfFlatBtn.setBounds (656, 350, 52, 22);
    shelfPreBtn.setBounds  (536, 376, 52, 22);
    shelfPostBtn.setBounds (592, 376, 60, 22);
    shelfOffBtn.setBounds  (656, 376, 52, 22);

    // EQ Faders (204 px height, 12 px thumb radius = exact 180 px travel)
    const int faderY = 426;
    const int faderH = 204;
    const int bandW  = 52;
    const int startX = 64;

    for (int i = 0; i < Barlo1836TMBAudioProcessor::kNumBands; ++i)
        bandSliders[static_cast<size_t> (i)].setBounds (startX + i * bandW, faderY, bandW, faderH);

    ge7LevelSlider.setBounds (startX + Barlo1836TMBAudioProcessor::kNumBands * bandW + 22, faderY, 54, faderH);

    shelfLowSlider.setBounds  (552, faderY, 62, faderH);
    shelfHighSlider.setBounds (628, faderY, 62, faderH);
}
