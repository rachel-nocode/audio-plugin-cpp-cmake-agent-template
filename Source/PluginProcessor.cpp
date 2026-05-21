#include "PluginProcessor.h"
#include "PluginEditor.h"

DreamSpaceAudioProcessor::DreamSpaceAudioProcessor()
#ifndef JucePlugin_PreferredChannelConfigurations
     : AudioProcessor (BusesProperties()
                     #if ! JucePlugin_IsMidiEffect
                      #if ! JucePlugin_IsSynth
                       .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                      #endif
                       .withOutput ("Output", juce::AudioChannelSet::stereo(), true)
                     #endif
                       ),
       apvts(*this, nullptr, "Parameters", createParameterLayout())
#endif
{
}

DreamSpaceAudioProcessor::~DreamSpaceAudioProcessor()
{
}

const juce::String DreamSpaceAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool DreamSpaceAudioProcessor::acceptsMidi() const
{
   #if JucePlugin_WantsMidiInput
    return true;
   #else
    return false;
   #endif
}

bool DreamSpaceAudioProcessor::producesMidi() const
{
   #if JucePlugin_ProducesMidiOutput
    return true;
   #else
    return false;
   #endif
}

bool DreamSpaceAudioProcessor::isMidiEffect() const
{
   #if JucePlugin_IsMidiEffect
    return true;
   #else
    return false;
   #endif
}

double DreamSpaceAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int DreamSpaceAudioProcessor::getNumPrograms()
{
    return 1;   // NB: some hosts require at least one program
}

int DreamSpaceAudioProcessor::getCurrentProgram()
{
    return 0;
}

void DreamSpaceAudioProcessor::setCurrentProgram (int index)
{
}

const juce::String DreamSpaceAudioProcessor::getProgramName (int index)
{
    return {};
}

void DreamSpaceAudioProcessor::changeProgramName (int index, const juce::String& newName)
{
}

void DreamSpaceAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    // Reset parameter smoothers (50ms ramp for quick response without clicks)
    const double rampTimeSec = 0.05;
    smoothedVibe.reset(sampleRate, rampTimeSec);
    smoothedReverbSize.reset(sampleRate, rampTimeSec);
    smoothedDelayTime.reset(sampleRate, rampTimeSec);
    smoothedFeedback.reset(sampleRate, rampTimeSec);
    smoothedTone.reset(sampleRate, rampTimeSec);
    smoothedMix.reset(sampleRate, rampTimeSec);
    smoothedTrim.reset(sampleRate, rampTimeSec);

    // Set initial values
    smoothedVibe.setCurrentAndTargetValue(apvts.getRawParameterValue("VIBE")->load());
    smoothedReverbSize.setCurrentAndTargetValue(apvts.getRawParameterValue("REVERB_SIZE")->load());
    smoothedDelayTime.setCurrentAndTargetValue(apvts.getRawParameterValue("DELAY_TIME")->load());
    smoothedFeedback.setCurrentAndTargetValue(apvts.getRawParameterValue("DELAY_FEEDBACK")->load() / 100.0f);
    smoothedTone.setCurrentAndTargetValue(apvts.getRawParameterValue("TONE")->load());
    smoothedMix.setCurrentAndTargetValue(apvts.getRawParameterValue("MIX")->load() / 100.0f);
    smoothedTrim.setCurrentAndTargetValue(juce::Decibels::decibelsToGain(apvts.getRawParameterValue("TRIM")->load()));

    // Prepare custom delay line
    delayLine.prepare(sampleRate);

    // Reset filters
    toneFilterL.reset();
    toneFilterR.reset();

    // Prepare JUCE Reverb
    juce::dsp::ProcessSpec spec;
    spec.sampleRate = sampleRate;
    spec.maximumBlockSize = static_cast<juce::uint32>(samplesPerBlock);
    spec.numChannels = static_cast<juce::uint32>(getTotalNumOutputChannels());
    reverb.prepare(spec);
    reverb.reset();

    // Size the temporary wet buffer
    wetBuffer.setSize(getTotalNumOutputChannels(), samplesPerBlock);
    wetBuffer.clear();
}

void DreamSpaceAudioProcessor::releaseResources()
{
    delayLine.clear();
}

bool DreamSpaceAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
  #if JucePlugin_IsMidiEffect
    juce::ignoreUnused (layouts);
    return true;
  #else
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
     && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

   #if ! JucePlugin_IsSynth
    if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;
   #endif

    return true;
  #endif
}

void DreamSpaceAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    auto totalNumInputChannels  = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();

    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear (i, 0, buffer.getNumSamples());

    // Update targets for smoothed values from APVTS
    smoothedVibe.setTargetValue(apvts.getRawParameterValue("VIBE")->load());
    smoothedReverbSize.setTargetValue(apvts.getRawParameterValue("REVERB_SIZE")->load());
    smoothedDelayTime.setTargetValue(apvts.getRawParameterValue("DELAY_TIME")->load());
    smoothedFeedback.setTargetValue(apvts.getRawParameterValue("DELAY_FEEDBACK")->load() / 100.0f);
    smoothedTone.setTargetValue(apvts.getRawParameterValue("TONE")->load());
    smoothedMix.setTargetValue(apvts.getRawParameterValue("MIX")->load() / 100.0f);
    smoothedTrim.setTargetValue(juce::Decibels::decibelsToGain(apvts.getRawParameterValue("TRIM")->load()));

    int numSamples = buffer.getNumSamples();

    // Ensure wetBuffer has enough samples (in case host dynamically changes block size)
    if (wetBuffer.getNumSamples() < numSamples)
        wetBuffer.setSize(totalNumOutputChannels, numSamples);

    wetBuffer.clear();

    if (totalNumInputChannels >= 2)
    {
        auto* dryL = buffer.getReadPointer(0);
        auto* dryR = buffer.getReadPointer(1);
        auto* wetL = wetBuffer.getWritePointer(0);
        auto* wetR = wetBuffer.getWritePointer(1);

        for (int sample = 0; sample < numSamples; ++sample)
        {
            float currentVibe = smoothedVibe.getNextValue() / 100.0f;
            float currentDelayTime = smoothedDelayTime.getNextValue();
            float currentFeedback = smoothedFeedback.getNextValue();
            float currentTone = smoothedTone.getNextValue();

            // Right delay time has a small offset controlled by Vibe to create stereo width
            float leftDelayTime = currentDelayTime;
            float rightDelayTime = currentDelayTime + (currentVibe * 20.0f); // Max 20ms Haas offset

            // Update low-pass cutoff per sample for smoothing
            toneFilterL.setCutoff(currentTone, getSampleRate());
            toneFilterR.setCutoff(currentTone, getSampleRate());

            // Read delay line outputs
            float dL = delayLine.readDelay(0, leftDelayTime);
            float dR = delayLine.readDelay(1, rightDelayTime);

            // Apply Warmth (Tone) filter
            dL = toneFilterL.process(dL);
            dR = toneFilterR.process(dR);

            // Feedback loop: feed filter output back into delay buffer with input
            float delayInL = dryL[sample] + dL * currentFeedback;
            float delayInR = dryR[sample] + dR * currentFeedback;

            delayLine.writeSample(0, delayInL);
            delayLine.writeSample(1, delayInR);
            delayLine.advance();

            // Save delay output to wet output
            wetL[sample] = dL;
            wetR[sample] = dR;
        }

        // Configure Reverb using latest parameter values
        juce::dsp::Reverb::Parameters reverbParams;
        float vibeVal = apvts.getRawParameterValue("VIBE")->load() / 100.0f;
        float sizeVal = apvts.getRawParameterValue("REVERB_SIZE")->load() / 100.0f;
        float toneVal = apvts.getRawParameterValue("TONE")->load();

        reverbParams.roomSize = sizeVal * 0.95f;
        reverbParams.damping = 1.0f - (toneVal / 20000.0f);
        reverbParams.width = 0.5f + (vibeVal * 0.5f); // Vibe directly affects stereo width
        reverbParams.dryLevel = 0.0f;
        reverbParams.wetLevel = 0.7f + (vibeVal * 0.3f);
        reverb.setParameters(reverbParams);

        // Process Reverb on wetBuffer
        juce::dsp::AudioBlock<float> wetBlock(wetBuffer);
        juce::dsp::AudioBlock<float> activeWetBlock = wetBlock.getSubBlock(0, (size_t)numSamples);
        juce::dsp::ProcessContextReplacing<float> context(activeWetBlock);
        reverb.process(context);

        // Final output mix
        auto* writeL = buffer.getWritePointer(0);
        auto* writeR = buffer.getWritePointer(1);

        for (int sample = 0; sample < numSamples; ++sample)
        {
            float mixVal = smoothedMix.getNextValue();
            float trimVal = smoothedTrim.getNextValue();

            float finalL = (dryL[sample] * (1.0f - mixVal)) + (wetL[sample] * mixVal);
            float finalR = (dryR[sample] * (1.0f - mixVal)) + (wetR[sample] * mixVal);

            writeL[sample] = finalL * trimVal;
            writeR[sample] = finalR * trimVal;
        }
    }
    else if (totalNumInputChannels == 1)
    {
        auto* dryL = buffer.getReadPointer(0);
        auto* wetL = wetBuffer.getWritePointer(0);

        for (int sample = 0; sample < numSamples; ++sample)
        {
            float currentDelayTime = smoothedDelayTime.getNextValue();
            float currentFeedback = smoothedFeedback.getNextValue();
            float currentTone = smoothedTone.getNextValue();

            toneFilterL.setCutoff(currentTone, getSampleRate());

            float dL = delayLine.readDelay(0, currentDelayTime);
            dL = toneFilterL.process(dL);

            float delayInL = dryL[sample] + dL * currentFeedback;
            delayLine.writeSample(0, delayInL);
            delayLine.advance();

            wetL[sample] = dL;
        }

        // Reverb on mono
        juce::dsp::Reverb::Parameters reverbParams;
        float sizeVal = apvts.getRawParameterValue("REVERB_SIZE")->load() / 100.0f;
        reverbParams.roomSize = sizeVal * 0.95f;
        reverbParams.damping = 0.5f;
        reverbParams.width = 0.5f;
        reverbParams.dryLevel = 0.0f;
        reverbParams.wetLevel = 0.8f;
        reverb.setParameters(reverbParams);

        juce::dsp::AudioBlock<float> wetBlock(wetBuffer);
        juce::dsp::AudioBlock<float> activeWetBlock = wetBlock.getSubBlock(0, (size_t)numSamples);
        juce::dsp::ProcessContextReplacing<float> context(activeWetBlock);
        reverb.process(context);

        auto* writeL = buffer.getWritePointer(0);
        for (int sample = 0; sample < numSamples; ++sample)
        {
            float mixVal = smoothedMix.getNextValue();
            float trimVal = smoothedTrim.getNextValue();

            float finalL = (dryL[sample] * (1.0f - mixVal)) + (wetL[sample] * mixVal);
            writeL[sample] = finalL * trimVal;
        }
    }
}

bool DreamSpaceAudioProcessor::hasEditor() const
{
    return true;
}

juce::AudioProcessorEditor* DreamSpaceAudioProcessor::createEditor()
{
    return new DreamSpaceAudioProcessorEditor (*this);
}

void DreamSpaceAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, destData);
}

void DreamSpaceAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xmlState (getXmlFromBinary (data, sizeInBytes));
    if (xmlState.get() != nullptr)
        if (xmlState->hasTagName (apvts.state.getType()))
            apvts.replaceState (juce::ValueTree::fromXml (*xmlState));
}

juce::AudioProcessorValueTreeState::ParameterLayout DreamSpaceAudioProcessor::createParameterLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;

    // Vibe (Macro)
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("VIBE", 1), "Vibe",
        juce::NormalisableRange<float>(0.0f, 100.0f, 1.0f), 50.0f,
        juce::String(), juce::AudioProcessorParameter::genericParameter,
        [](float value, int) { return juce::String (value, 0) + " %"; },
        [](const juce::String& text) { return text.getFloatValue(); }
    ));

    // Space (Reverb Size)
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("REVERB_SIZE", 1), "Space",
        juce::NormalisableRange<float>(0.0f, 100.0f, 1.0f), 60.0f,
        juce::String(), juce::AudioProcessorParameter::genericParameter,
        [](float value, int) { return juce::String (value, 0) + " %"; },
        [](const juce::String& text) { return text.getFloatValue(); }
    ));

    // Echo Time (Delay Time)
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("DELAY_TIME", 1), "Echo Time",
        juce::NormalisableRange<float>(50.0f, 1000.0f, 1.0f, 0.7f), 350.0f,
        juce::String(), juce::AudioProcessorParameter::genericParameter,
        [](float value, int) { return juce::String (value, 0) + " ms"; },
        [](const juce::String& text) { return text.getFloatValue(); }
    ));

    // Feedback
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("DELAY_FEEDBACK", 1), "Feedback",
        juce::NormalisableRange<float>(0.0f, 95.0f, 1.0f), 40.0f,
        juce::String(), juce::AudioProcessorParameter::genericParameter,
        [](float value, int) { return juce::String (value, 0) + " %"; },
        [](const juce::String& text) { return text.getFloatValue(); }
    ));

    // Warmth (Tone Filter Cutoff)
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("TONE", 1), "Warmth",
        juce::NormalisableRange<float>(200.0f, 20000.0f, 1.0f, 0.35f), 5000.0f,
        juce::String(), juce::AudioProcessorParameter::genericParameter,
        [](float value, int) {
            if (value >= 1000.0f)
                return juce::String (value / 1000.0f, 1) + " kHz";
            return juce::String (static_cast<int>(value)) + " Hz";
        },
        [](const juce::String& text) { return text.getFloatValue(); }
    ));

    // Mix
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("MIX", 1), "Mix",
        juce::NormalisableRange<float>(0.0f, 100.0f, 1.0f), 30.0f,
        juce::String(), juce::AudioProcessorParameter::genericParameter,
        [](float value, int) { return juce::String (value, 0) + " %"; },
        [](const juce::String& text) { return text.getFloatValue(); }
    ));

    // Trim
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("TRIM", 1), "Trim",
        juce::NormalisableRange<float>(-24.0f, 12.0f, 0.1f), 0.0f,
        juce::String(), juce::AudioProcessorParameter::genericParameter,
        [](float value, int) { return juce::String (value, 1) + " dB"; },
        [](const juce::String& text) { return text.getFloatValue(); }
    ));

    return layout;
}

// This creates new instances of the plugin..
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new DreamSpaceAudioProcessor();
}

