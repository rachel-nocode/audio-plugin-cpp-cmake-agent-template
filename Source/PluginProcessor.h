#pragma once

#include <JuceHeader.h>

class DreamSpaceAudioProcessor  : public juce::AudioProcessor
{
public:
    DreamSpaceAudioProcessor();
    ~DreamSpaceAudioProcessor() override;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;

    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    const juce::String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram (int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int index, const juce::String& newName) override;

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    // APVTS for parameter management
    juce::AudioProcessorValueTreeState apvts;

private:
    juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

    // 1. DSP Helper Structs
    struct DelayLine
    {
        void prepare(double sampleRate)
        {
            currentSampleRate = sampleRate;
            int bufferSize = static_cast<int>(sampleRate * 2.0); // 2 seconds buffer
            buffer.setSize(2, bufferSize);
            buffer.clear();
            writeIndex = 0;
        }

        void clear()
        {
            buffer.clear();
            writeIndex = 0;
        }

        void writeSample(int channel, float sample)
        {
            auto* channelData = buffer.getWritePointer(channel);
            if (buffer.getNumSamples() > 0)
                channelData[writeIndex] = sample;
        }

        float readDelay(int channel, float delayTimeMs)
        {
            int bufferLength = buffer.getNumSamples();
            if (bufferLength <= 0) return 0.0f;

            float delaySamples = (delayTimeMs / 1000.0f) * static_cast<float>(currentSampleRate);
            float readPosition = static_cast<float>(writeIndex) - delaySamples;
            
            if (readPosition < 0.0f)
                readPosition += static_cast<float>(bufferLength);

            int index1 = static_cast<int>(readPosition);
            if (index1 >= bufferLength) index1 = bufferLength - 1;
            if (index1 < 0) index1 = 0;

            int index2 = index1 + 1;
            if (index2 >= bufferLength)
                index2 -= bufferLength;

            float fraction = readPosition - static_cast<float>(static_cast<int>(readPosition));

            auto* channelData = buffer.getReadPointer(channel);
            float s1 = channelData[index1];
            float s2 = channelData[index2];

            return s1 + fraction * (s2 - s1);
        }

        void advance()
        {
            int bufferLength = buffer.getNumSamples();
            if (bufferLength > 0)
                writeIndex = (writeIndex + 1) % bufferLength;
        }

        juce::AudioBuffer<float> buffer;
        int writeIndex = 0;
        double currentSampleRate = 44100.0;
    };

    struct OnePoleLPF
    {
        float g = 0.0f; // filter coefficient
        float state = 0.0f;

        void setCutoff(float cutoffHz, double sampleRate)
        {
            float fc = juce::jlimit(10.0f, static_cast<float>(sampleRate) * 0.49f, cutoffHz);
            g = std::exp(-2.0f * juce::MathConstants<float>::pi * fc / static_cast<float>(sampleRate));
        }

        float process(float sample)
        {
            state = sample * (1.0f - g) + state * g;
            return state;
        }

        void reset()
        {
            state = 0.0f;
        }
    };

    // 2. DSP Member Instances
    DelayLine delayLine;
    OnePoleLPF toneFilterL;
    OnePoleLPF toneFilterR;
    juce::dsp::Reverb reverb;

    // Temporary wet buffer for block processing the reverb
    juce::AudioBuffer<float> wetBuffer;

    // 3. Smoothed values for real-time safety
    juce::LinearSmoothedValue<float> smoothedVibe { 50.0f };
    juce::LinearSmoothedValue<float> smoothedReverbSize { 60.0f };
    juce::LinearSmoothedValue<float> smoothedDelayTime { 350.0f };
    juce::LinearSmoothedValue<float> smoothedFeedback { 0.40f };
    juce::LinearSmoothedValue<float> smoothedTone { 5000.0f };
    juce::LinearSmoothedValue<float> smoothedMix { 30.0f };
    juce::LinearSmoothedValue<float> smoothedTrim { 1.0f };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (DreamSpaceAudioProcessor)
};
