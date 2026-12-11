#pragma once
#include <JuceHeader.h>
#include «PluginProcessor.h»

class AetherLookAndFeel : public juce::LookAndFeel_V4
{
public:
    AetherLookAndFeel();

    void drawRotarySlider (juce::Graphics&, int x, int y, int width, int height,
                           float sliderPosProportional, float rotaryStartAngle,
                           float rotaryEndAngle, juce::Slider&) override;

    void drawComboBox (juce::Graphics&, int width, int height, bool isButtonDown,
                       int buttonX, int buttonY, int buttonW, int buttonH,
                       juce::ComboBox&) override;

    juce::Font getComboBoxFont (juce::ComboBox&) override;
    juce::Font getLabelFont (juce::Label&) override;
};

class AetherweaveEditor : public juce::AudioProcessorEditor
{
public:
    explicit AetherweaveEditor (AetherweaveProcessor&);
    ~AetherweaveEditor() override = default;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    struct Knob
    {
        juce::Slider slider;
        juce::Label  label;
        std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> attachment;
    };

    struct Choice
    {
        juce::ComboBox box;
        std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> attachment;
    };

    Knob&   addKnob   (const juce::String& paramID, const juce::String& caption);
    Choice& addChoice (const juce::String& paramID);

    AetherweaveProcessor& proc;
    AetherLookAndFeel     lnf;

    std::vector<std::unique_ptr<Knob>>   knobs;
    std::vector<std::unique_ptr<Choice>> choices;

    Knob *kLvl1 = nullptr, *kDet1 = nullptr;
    Knob *kLvl2 = nullptr, *kDet2 = nullptr, *kOct2 = nullptr;
    Knob *kCutoff = nullptr, *kReso = nullptr;
    Knob *kAtt = nullptr, *kDec = nullptr, *kSus = nullptr, *kRel = nullptr;
    Knob *kChRate = nullptr, *kChDepth = nullptr, *kChMix = nullptr;
    Knob *kRevSize = nullptr, *kRevMix = nullptr;
    Knob *kMaster = nullptr;

    Choice *cWave1 = nullptr, *cWave2 = nullptr;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (AetherweaveEditor)
};
