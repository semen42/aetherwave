#pragma once
#include <JuceHeader.h>

struct AetherParams
{
    std::atomic<float>* osc1Wave   = nullptr;
    std::atomic<float>* osc1Level  = nullptr;
    std::atomic<float>* osc1Detune = nullptr;
    std::atomic<float>* osc2Wave   = nullptr;
    std::atomic<float>* osc2Level  = nullptr;
    std::atomic<float>* osc2Detune = nullptr;
    std::atomic<float>* osc2Octave = nullptr;
    std::atomic<float>* attack     = nullptr;
    std::atomic<float>* decay      = nullptr;
    std::atomic<float>* sustain    = nullptr;
    std::atomic<float>* release    = nullptr;
};

class AetherOsc
{
public:
    void prepare (double sr) { sampleRate = sr; phase = 0.0f; }
    void reset()             { phase = 0.0f; }

    void setFrequency (float f)
    {
        freq = f;
        increment = (float) (f / sampleRate);
    }

    float processSample (int wave)
    {
        float v = 0.0f;

        switch (wave)
        {
            case 0: v = std::sin (phase * juce::MathConstants<float>::twoPi); break;
            case 1: v = saw (phase, increment);   break;
            case 2: v = square (phase, increment); break;
            case 3: v = triangle (phase);         break;
            default: break;
        }

        phase += increment;
        if (phase >= 1.0f) phase -= 1.0f;
        return v;
    }

private:
    static float polyBlep (float t, float dt)
    {
        if (dt <= 0.0f) return 0.0f;
        if (t < dt)       { t /= dt; return t + t - t * t - 1.0f; }
        if (t > 1.0f - dt){ t = (t - 1.0f) / dt; return t * t + t + t + 1.0f; }
        return 0.0f;
    }

    static float saw (float t, float dt)    { return 2.0f * t - 1.0f - polyBlep (t, dt); }
    static float triangle (float t)         { return 4.0f * std::abs (t - 0.5f) - 1.0f; }

    static float square (float t, float dt)
    {
        float v = t < 0.5f ? 1.0f : -1.0f;
        v += polyBlep (t, dt);
        v -= polyBlep (std::fmod (t + 0.5f, 1.0f), dt);
        return v;
    }

    double sampleRate = 44100.0;
    float  phase      = 0.0f;
    float  increment  = 0.0f;
    float  freq       = 440.0f;
};

class AetherSound : public juce::SynthesiserSound
{
public:
    bool appliesToNote (int) override    { return true; }
    bool appliesToChannel (int) override { return true; }
};

class AetherVoice : public juce::SynthesiserVoice
{
public:
    explicit AetherVoice (AetherParams& p) : params (p) {}

    bool canPlaySound (juce::SynthesiserSound* sound) override
    {
        return dynamic_cast<AetherSound*> (sound) != nullptr;
    }

    void setCurrentPlaybackSampleRate (double newRate) override
    {
        juce::SynthesiserVoice::setCurrentPlaybackSampleRate (newRate);
        if (newRate > 0.0)
        {
            adsr.setSampleRate (newRate);
            osc1.prepare (newRate);
            osc2.prepare (newRate);
        }
    }

    void startNote (int midiNoteNumber, float velocity,
                    juce::SynthesiserSound*, int) override
    {
        baseFreq = (float) juce::MidiMessage::getMidiNoteInHertz (midiNoteNumber);
        level    = juce::jlimit (0.0f, 1.0f, velocity * 1.2f);

        osc1.reset();
        osc2.reset();
        adsr.reset();
        adsr.noteOn();
        updateFromParams();
    }

    void stopNote (float, bool allowTailOff) override
    {
        if (allowTailOff)
        {
            adsr.noteOff();
        }
        else
        {
            adsr.reset();
            clearCurrentNote();
        }
    }

    void pitchWheelMoved (int) override {}
    void controllerMoved (int, int) override {}

    void renderNextBlock (juce::AudioBuffer<float>& out, int startSample, int numSamples) override
    {
        if (! isVoiceActive())
            return;

        updateFromParams();

        for (int i = 0; i < numSamples; ++i)
        {
            float s = osc1.processSample (wave1) * lvl1
                    + osc2.processSample (wave2) * lvl2;

            s *= 0.35f;
            s *= adsr.getNextSample() * level;

            for (int ch = 0; ch < out.getNumChannels(); ++ch)
                out.
[11.12.2026 15:06] чифирыч: addSample (ch, startSample + i, s);
        }

        if (! adsr.isActive())
            clearCurrentNote();
    }

private:
    void updateFromParams()
    {
        adsr.setParameters ({ params.attack->load(),
                              params.decay->load(),
                              params.sustain->load(),
                              params.release->load() });

        wave1 = juce::jlimit (0, 3, (int) params.osc1Wave->load());
        wave2 = juce::jlimit (0, 3, (int) params.osc2Wave->load());
        lvl1  = params.osc1Level->load();
        lvl2  = params.osc2Level->load();

        const float d1 = params.osc1Detune->load();
        const float d2 = params.osc2Detune->load();
        const int   o2 = (int) params.osc2Octave->load();

        osc1.setFrequency (baseFreq * std::pow (2.0f, d1 / 1200.0f));
        osc2.setFrequency (baseFreq * std::pow (2.0f, d2 / 1200.0f + (float) o2));
    }

    AetherParams& params;
    AetherOsc osc1, osc2;
    juce::ADSR adsr;

    float baseFreq = 440.0f;
    float level    = 0.0f;
    float lvl1     = 0.5f;
    float lvl2     = 0.5f;
    int   wave1    = 0;
    int   wave2    = 0;
};
