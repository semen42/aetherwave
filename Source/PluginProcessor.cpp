[11.12.2026 15:13] чифирыч: include «PluginProcessor.h»
#include «PluginEditor.h»

AetherweaveProcessor::AetherweaveProcessor()
    : AudioProcessor (BusesProperties().withOutput («Output», juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, «PARAMS», createParameterLayout())
{
    for (int i = 0; i < 16; ++i)
        synth.addVoice (new AetherVoice (params));

    synth.addSound (new AetherSound());
    synth.setNoteStealingEnabled (true);

    params.osc1Wave   = apvts.getRawParameterValue («osc1Wave»);
    params.osc1Level  = apvts.getRawParameterValue («osc1Level»);
    params.osc1Detune = apvts.getRawParameterValue («osc1Detune»);
    params.osc2Wave   = apvts.getRawParameterValue («osc2Wave»);
    params.osc2Level  = apvts.getRawParameterValue («osc2Level»);
    params.osc2Detune = apvts.getRawParameterValue («osc2Detune»);
    params.osc2Octave = apvts.getRawParameterValue («osc2Octave»);
    params.attack     = apvts.getRawParameterValue («attack»);
    params.decay      = apvts.getRawParameterValue («decay»);
    params.sustain    = apvts.getRawParameterValue («sustain»);
    params.release    = apvts.getRawParameterValue («release»);

    pCutoff      = apvts.getRawParameterValue («cutoff»);
    pResonance   = apvts.getRawParameterValue («resonance»);
    pChorusRate  = apvts.getRawParameterValue («chorusRate»);
    pChorusDepth = apvts.getRawParameterValue («chorusDepth»);
    pChorusMix   = apvts.getRawParameterValue («chorusMix»);
    pReverbSize  = apvts.getRawParameterValue («reverbSize»);
    pReverbMix   = apvts.getRawParameterValue («reverbMix»);
    pMaster      = apvts.getRawParameterValue («master»);
}

juce::AudioProcessorValueTreeState::ParameterLayout
AetherweaveProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> p;

    const juce::StringArray waves { «Sine», «Saw», «Square», «Triangle» };

    p.push_back (std::make_unique<juce::AudioParameterChoice>  («osc1Wave»,   «Osc 1 Wave»,   waves, 1));
    p.push_back (std::make_unique<juce::AudioParameterFloat>   («osc1Level»,  «Osc 1 Level»,  juce::NormalisableRange<float> (0.0f, 1.0f), 0.55f));
    p.push_back (std::make_unique<juce::AudioParameterFloat>   («osc1Detune», «Osc 1 Detune», juce::NormalisableRange<float> (-50.0f, 50.0f), -7.0f));

    p.push_back (std::make_unique<juce::AudioParameterChoice>  («osc2Wave»,   «Osc 2 Wave»,   waves, 0));
    p.push_back (std::make_unique<juce::AudioParameterFloat>   («osc2Level»,  «Osc 2 Level»,  juce::NormalisableRange<float> (0.0f, 1.0f), 0.45f));
    p.push_back (std::make_unique<juce::AudioParameterFloat>   («osc2Detune», «Osc 2 Detune», juce::NormalisableRange<float> (-50.0f, 50.0f), 7.0f));
    p.push_back (std::make_unique<juce::AudioParameterInt>     («osc2Octave», «Osc 2 Octave», -1, 2, 1));

    p.push_back (std::make_unique<juce::AudioParameterFloat>   («cutoff»,     «Cutoff»,     juce::NormalisableRange<float> (60.0f, 18000.0f, 1.0f, 0.25f), 2600.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat>   («resonance»,  «Resonance»,  juce::NormalisableRange<float> (0.5f, 12.0f, 0.01f, 0.5f), 1.4f));

    p.push_back (std::make_unique<juce::AudioParameterFloat>   («attack»,     «Attack»,  juce::NormalisableRange<float> (0.001f, 4.0f, 0.001f, 0.4f), 0.35f));
    p.push_back (std::make_unique<juce::AudioParameterFloat>   («decay»,      «Decay»,   juce::NormalisableRange<float> (0.01f, 4.0f, 0.001f, 0.4f), 0.9f));
    p.push_back (std::make_unique<juce::AudioParameterFloat>   («sustain»,    «Sustain», juce::NormalisableRange<float> (0.0f, 1.0f), 0.65f));
    p.push_back (std::make_unique<juce::AudioParameterFloat>   («release»,    «Release», juce::NormalisableRange<float> (0.01f, 8.0f, 0.001f, 0.4f), 2.4f));

    p.push_back (std::make_unique<juce::AudioParameterFloat>   («chorusRate», «Chorus Rate»,  juce::NormalisableRange<float> (0.05f, 5.0f, 0.01f, 0.5f), 0.35f));
    p.push_back (std::make_unique<juce::AudioParameterFloat>   («chorusDepth»,»Chorus Depth», juce::NormalisableRange<float> (0.0f, 1.0f), 0.45f));
    p.
[11.12.2026 15:13] чифирыч: push_back (std::make_unique<juce::AudioParameterFloat>   («chorusMix»,  «Chorus Mix»,   juce::NormalisableRange<float> (0.0f, 1.0f), 0.5f));

    p.push_back (std::make_unique<juce::AudioParameterFloat>   («reverbSize», «Reverb Size»,  juce::NormalisableRange<float> (0.0f, 1.0f), 0.78f));
    p.push_back (std::make_unique<juce::AudioParameterFloat>   («reverbMix»,  «Reverb Mix»,   juce::NormalisableRange<float> (0.0f, 1.0f), 0.4f));

    p.push_back (std::make_unique<juce::AudioParameterFloat>   («master»,     «Master»,       juce::NormalisableRange<float> (0.0f, 1.5f), 0.75f));

    return { p.begin(), p.end() };
}

void AetherweaveProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    synth.setCurrentPlaybackSampleRate (sampleRate);

    const int numCh = juce::jmax (1, getTotalNumOutputChannels());
    synthBuffer.setSize (numCh, samplesPerBlock, false, false, true);

    juce::dsp::ProcessSpec spec { sampleRate, (juce::uint32) samplesPerBlock, (juce::uint32) numCh };

    filter.prepare (spec);
    filter.reset();
    filter.setType (juce::dsp::StateVariableTPTFilterType::lowpass);

    chorus.prepare (spec);
    chorus.reset();

    reverb.prepare (spec);
    reverb.reset();
}

void AetherweaveProcessor::releaseResources()
{
    synth.allNotesOff (0, false);
}

bool AetherweaveProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto& out = layouts.getMainOutputChannelSet();
    return out == juce::AudioChannelSet::stereo() || out == juce::AudioChannelSet::mono();
}

void AetherweaveProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi)
{
    juce::ScopedNoDenormals noDenormals;

    const int numSamples = buffer.getNumSamples();
    const int numCh      = buffer.getNumChannels();

    if (numSamples == 0 || numCh == 0)
        return;

    if (synthBuffer.getNumChannels() != numCh || synthBuffer.getNumSamples() < numSamples)
        synthBuffer.setSize (numCh, numSamples, false, false, true);

    synthBuffer.clear();
    synth.renderNextBlock (synthBuffer, midi, 0, numSamples);

    juce::dsp::AudioBlock<float> block (synthBuffer.getArrayOfWritePointers(), (size_t) numCh, 0, (size_t) numSamples);
    juce::dsp::ProcessContextReplacing<float> ctx (block);

    filter.setCutoffFrequency (juce::jlimit (60.0f, 18000.0f, pCutoff->load()));
    filter.setResonance (juce::jmax (0.5f, pResonance->load()));
    filter.process (ctx);

    chorus.setRate (pChorusRate->load());
    chorus.setDepth (pChorusDepth->load());
    chorus.setMix (pChorusMix->load());
    chorus.setCentreDelay (12.0f);
    chorus.setFeedback (0.15f);
    chorus.process (ctx);

    juce::dsp::Reverb::Parameters rp;
    rp.roomSize  = pReverbSize->load();
    rp.damping   = 0.45f;
    rp.wetLevel  = pReverbMix->load();
    rp.dryLevel  = 1.0f - pReverbMix->load() * 0.35f;
    rp.width     = 1.0f;
    rp.freezeMode = 0.0f;
    reverb.setParameters (rp);
    reverb.process (ctx);

    for (int ch = 0; ch < numCh; ++ch)
        buffer.copyFrom (ch, 0, synthBuffer, ch, 0, numSamples);

    buffer.applyGain (pMaster->load());
}

juce::AudioProcessorEditor* AetherweaveProcessor::createEditor()
{
    return new AetherweaveEditor (*this);
}

void AetherweaveProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, destData);
}

void AetherweaveProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xml (getXmlFromBinary (data, sizeInBytes));
    if (xml != nullptr && xml->hasTagName (apvts.state.getType()))
        apvts.replaceState (juce::ValueTree::fromXml (*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new AetherweaveProcessor();
}
