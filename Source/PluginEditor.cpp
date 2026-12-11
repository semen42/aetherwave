#include «PluginEditor.h»

AetherLookAndFeel::AetherLookAndFeel()
{
    setColour (juce::ComboBox::backgroundColourId, juce::Colour (0xff1a1436));
    setColour (juce::ComboBox::outlineColourId,    juce::Colour (0xff4d3fa0));
    setColour (juce::ComboBox::textColourId,       juce::Colour (0xffd9d2ff));
    setColour (juce::ComboBox::arrowColourId,      juce::Colour (0xff7f6bff));
    setColour (juce::PopupMenu::backgroundColourId, juce::Colour (0xff140f2a));
    setColour (juce::PopupMenu::textColourId,       juce::Colour (0xffd9d2ff));
    setColour (juce::PopupMenu::highlightedBackgroundColourId, juce::Colour (0xff3b2c7a));
    setColour (juce::Label::textColourId, juce::Colour (0xffb9b0e6));
}

void AetherLookAndFeel::drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height,
                                          float sliderPos, float rotaryStartAngle,
                                          float rotaryEndAngle, juce::Slider&)
{
    auto bounds = juce::Rectangle<int> (x, y, width, height).toFloat().reduced (4.0f);
    auto radius = juce::jmin (bounds.getWidth(), bounds.getHeight()) * 0.5f;
    auto centre = bounds.getCentre();
    auto angle  = rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);

    juce::ColourGradient halo (juce::Colour (0xff6a4dff).withAlpha (0.22f), centre.x, centre.y,
                               juce::Colour (0xff6a4dff).withAlpha (0.0f),  centre.x + radius * 1.45f, centre.y, true);
    g.setGradientFill (halo);
    g.fillEllipse (juce::Rectangle<float> (radius * 2.9f, radius * 2.9f).withCentre (centre));

    juce::Path track;
    track.addCentredArc (centre.x, centre.y, radius * 0.86f, radius * 0.86f, 0.0f,
                         rotaryStartAngle, rotaryEndAngle, true);
    g.setColour (juce::Colour (0xff2a2350));
    g.strokePath (track, juce::PathStrokeType (3.5f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    juce::Path value;
    value.addCentredArc (centre.x, centre.y, radius * 0.86f, radius * 0.86f, 0.0f,
                         rotaryStartAngle, angle, true);
    juce::ColourGradient grad (juce::Colour (0xff3ef0ff), centre.x - radius, centre.y - radius,
                               juce::Colour (0xffff5ecb), centre.x + radius, centre.y + radius, false);
    g.setGradientFill (grad);
    g.strokePath (value, juce::PathStrokeType (3.5f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    const float bodyR = radius * 0.62f;
    juce::ColourGradient body (juce::Colour (0xff3c3468), centre.x, centre.y - bodyR,
                               juce::Colour (0xff120f24), centre.x, centre.y + bodyR, false);
    g.setGradientFill (body);
    g.fillEllipse (juce::Rectangle<float> (bodyR * 2.0f, bodyR * 2.0f).withCentre (centre));

    g.setColour (juce::Colour (0xff7a6fc0).withAlpha (0.8f));
    g.drawEllipse (juce::Rectangle<float> (bodyR * 2.0f, bodyR * 2.0f).withCentre (centre), 1.0f);

    juce::Path pointer;
    pointer.addRoundedRectangle (-1.1f, -bodyR * 0.92f, 2.2f, bodyR * 0.6f, 1.1f);
    g.setColour (juce::Colour (0xfff2eeff));
    g.fillPath (pointer, juce::AffineTransform::rotation (angle).translated (centre.x, centre.y));
}

void AetherLookAndFeel::drawComboBox (juce::Graphics& g, int width, int height, bool,
                                      int, int, int, int, juce::ComboBox& box)
{
    auto b = juce::Rectangle<int> (0, 0, width, height).toFloat().reduced (0.5f);

    juce::ColourGradient bg (juce::Colour (0xff221a44), 0.0f, 0.0f,
                             juce::Colour (0xff140f2a), 0.0f, (float) height, false);
    g.setGradientFill (bg);
    g.fillRoundedRectangle (b, 5.0f);

    g.setColour (box.isMouseOver() ? juce::Colour (0xff8f7bff) : juce::Colour (0xff4d3fa0));
    g.drawRoundedRectangle (b, 5.0f, 1.0f);

    juce::Path arrow;
    const float cx = (float) width - 14.0f;
    const float cy = (float) height * 0.5f;
    arrow.startNewSubPath (cx - 4.0f, cy - 2.0f);
    arrow.lineTo (cx, cy + 3.0f);
    arrow.lineTo (cx + 4.0f, cy - 2.0f);
    g.setColour (juce::Colour (0xff8f7bff));
[11.12.2026 15:27] чифирыч: g.strokePath (arrow, juce::PathStrokeType (1.6f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
}

juce::Font AetherLookAndFeel::getComboBoxFont (juce::ComboBox&)
{
    return juce::Font (12.0f);
}

juce::Font AetherLookAndFeel::getLabelFont (juce::Label&)
{
    return juce::Font (10.5f);
}

AetherweaveEditor::AetherweaveEditor (AetherweaveProcessor& p)
    : AudioProcessorEditor (&p), proc (p)
{
    setLookAndFeel (&lnf);

    cWave1 = &addChoice («osc1Wave»);
    cWave2 = &addChoice («osc2Wave»);

    kLvl1 = &addKnob («osc1Level»,  «LEVEL»);
    kDet1 = &addKnob («osc1Detune», «DETUNE»);

    kLvl2 = &addKnob («osc2Level»,  «LEVEL»);
    kDet2 = &addKnob («osc2Detune», «DETUNE»);
    kOct2 = &addKnob («osc2Octave», «OCTAVE»);

    kCutoff = &addKnob («cutoff»,    «CUTOFF»);
    kReso   = &addKnob («resonance», «RESO»);

    kAtt = &addKnob («attack»,  «ATTACK»);
    kDec = &addKnob («decay»,   «DECAY»);
    kSus = &addKnob («sustain», «SUSTAIN»);
    kRel = &addKnob («release», «RELEASE»);

    kChRate  = &addKnob («chorusRate»,  «RATE»);
    kChDepth = &addKnob («chorusDepth», «DEPTH»);
    kChMix   = &addKnob («chorusMix»,   «MIX»);

    kRevSize = &addKnob («reverbSize», «SIZE»);
    kRevMix  = &addKnob («reverbMix»,  «MIX»);

    kMaster = &addKnob («master», «OUT»);

    setSize (720, 430);
}

AetherweaveEditor::Knob& AetherweaveEditor::addKnob (const juce::String& id, const juce::String& caption)
{
    auto k = std::make_unique<Knob>();

    k->slider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    k->slider.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
    k->slider.setRotaryParameters (juce::MathConstants<float>::pi * 1.25f,
                                   juce::MathConstants<float>::pi * 2.75f, true);
    k->slider.setMouseDragSensitivity (180);
    addAndMakeVisible (k->slider);

    k->label.setText (caption, juce::dontSendNotification);
    k->label.setJustificationType (juce::Justification::centred);
    k->label.setFont (juce::Font (10.5f, juce::Font::bold));
    k->label.setColour (juce::Label::textColourId, juce::Colour (0xff9a8fe0));
    addAndMakeVisible (k->label);

    k->attachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (proc.apvts, id, k->slider);

    knobs.push_back (std::move (k));
    return *knobs.back();
}

AetherweaveEditor::Choice& AetherweaveEditor::addChoice (const juce::String& id)
{
    auto c = std::make_unique<Choice>();
    addAndMakeVisible (c->box);
    c->attachment = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment> (proc.apvts, id, c->box);
    choices.push_back (std::move (c));
    return *choices.back();
}

void AetherweaveEditor::paint (juce::Graphics& g)
{
    auto b = getLocalBounds().toFloat();

    juce::ColourGradient bg (juce::Colour (0xff0a0718), b.getCentreX(), b.getY(),
                             juce::Colour (0xff1d1038), b.getCentreX(), b.getBottom(), false);
    g.setGradientFill (bg);
    g.fillRect (b);

    juce::Random rnd (20240117);

    for (int i = 0; i < 5; ++i)
    {
        const float x = rnd.nextFloat() * b.getWidth();
        const float y = rnd.nextFloat() * b.getHeight();
        const float r = 100.0f + rnd.nextFloat() * 170.0f;
        const juce::Colour c = (i % 2 == 0) ? juce::Colour (0xff4a1f8a) : juce::Colour (0xff11486e);
        juce::ColourGradient neb (c.withAlpha (0.40f), x, y, c.withAlpha (0.0f), x + r, y, true);
        g.setGradientFill (neb);
        g.fillEllipse (x - r, y - r, r * 2.0f, r * 2.0f);
    }

    for (int i = 0; i < 280; ++i)
    {
        const float x = rnd.nextFloat() * b.getWidth();
        const float y = rnd.nextFloat() * b.getHeight();
        const float s = 0.5f + rnd.nextFloat() * 1.7f;
        g.setColour (juce::Colours::white.withAlpha (0.12f + rnd.nextFloat() * 0.7f));
        g.fillEllipse (x, y, s, s);
    }

    g.setColour (juce::Colour (0xff6a4dff).withAlpha (0.35f));
    g.drawRoundedRectangle (b.reduced (5.0f), 10.0f, 1.2f);

    g.setColour (juce::Colour (0xfff0ecff));
    g.
[11.12.2026 15:27] чифирыч: setFont (juce::Font (24.0f, juce::Font::bold));
    g.drawText («A E T H E R W E A V E», 0, 10, getWidth(), 28, juce::Justification::centred, false);

    g.setColour (juce::Colour (0xff8f7bff).withAlpha (0.8f));
    g.setFont (juce::Font (9.5f));
    g.drawText («cosmic polysynth», 0, 34, getWidth(), 14, juce::Justification::centred, false);

    auto section = [&g] (const juce::String& text, int x, int y)
    {
        g.setColour (juce::Colour (0xff7f6bff));
        g.setFont (juce::Font (9.5f, juce::Font::bold));
        g.drawText (text, x, y, 300, 12, juce::Justification::left, false);
        g.setColour (juce::Colour (0xff3b2f70));
        g.fillRect (x, y + 14, 620, 1);
    };

    section («OSCILLATORS»,            40, 58);
    section («FILTER  ·  ENVELOPE»,    40, 196);
    section («CHORUS  ·  REVERB»,      40, 302);
}

void AetherweaveEditor::resized()
{
    auto place = [] (Knob* k, int x, int y)
    {
        if (k == nullptr) return;
        k->slider.setBounds (x, y, 76, 62);
        k->label.setBounds  (x, y + 62, 76, 16);
    };

    if (cWave1) cWave1->box.setBounds (40, 76, 170, 24);
    if (cWave2) cWave2->box.setBounds (250, 76, 170, 24);

    place (kLvl1, 40, 108);  place (kDet1, 140, 108);
    place (kLvl2, 250, 108); place (kDet2, 350, 108); place (kOct2, 450, 108);

    place (kCutoff, 40, 214); place (kReso, 140, 214);
    place (kAtt, 260, 214);   place (kDec, 360, 214);
    place (kSus, 460, 214);   place (kRel, 560, 214);

    place (kChRate, 40, 320);  place (kChDepth, 140, 320); place (kChMix, 240, 320);
    place (kRevSize, 370, 320); place (kRevMix, 470, 320);
    place (kMaster, 580, 320);
}
