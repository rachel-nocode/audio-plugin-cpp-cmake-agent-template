#include "PluginProcessor.h"
#include "PluginEditor.h"

DreamSpaceAudioProcessorEditor::DreamSpaceAudioProcessorEditor (DreamSpaceAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    // Configure all sliders with custom look-and-feel and common settings
    auto setupSlider = [this] (juce::Slider& slider, const juce::String& name)
    {
        slider.setLookAndFeel (&customLookAndFeel);
        slider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
        slider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 80, 18);
        slider.setColour (juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
        slider.setColour (juce::Slider::textBoxTextColourId, juce::Colour::fromString ("#FFAAB1C2"));
        slider.setName (name);
        addAndMakeVisible (slider);
    };

    setupSlider (vibeSlider, "vibe");
    setupSlider (reverbSizeSlider, "space");
    setupSlider (delayTimeSlider, "echo");
    setupSlider (delayFeedbackSlider, "feedback");
    setupSlider (toneSlider, "warmth");
    setupSlider (mixSlider, "mix");
    setupSlider (trimSlider, "trim");

    // Instantiating APVTS attachments
    vibeAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (audioProcessor.apvts, "VIBE", vibeSlider);
    reverbSizeAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (audioProcessor.apvts, "REVERB_SIZE", reverbSizeSlider);
    delayTimeAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (audioProcessor.apvts, "DELAY_TIME", delayTimeSlider);
    delayFeedbackAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (audioProcessor.apvts, "DELAY_FEEDBACK", delayFeedbackSlider);
    toneAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (audioProcessor.apvts, "TONE", toneSlider);
    mixAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (audioProcessor.apvts, "MIX", mixSlider);
    trimAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (audioProcessor.apvts, "TRIM", trimSlider);

    setSize (600, 400);
}

DreamSpaceAudioProcessorEditor::~DreamSpaceAudioProcessorEditor()
{
    // Clean up look and feel pointers
    vibeSlider.setLookAndFeel (nullptr);
    reverbSizeSlider.setLookAndFeel (nullptr);
    delayTimeSlider.setLookAndFeel (nullptr);
    delayFeedbackSlider.setLookAndFeel (nullptr);
    toneSlider.setLookAndFeel (nullptr);
    mixSlider.setLookAndFeel (nullptr);
    trimSlider.setLookAndFeel (nullptr);
}

void DreamSpaceAudioProcessorEditor::paint (juce::Graphics& g)
{
    // Draw background surface
    g.fillAll (juce::Colour::fromString ("#FF101116"));

    // Header Title
    g.setColour (juce::Colour::fromString ("#FFF7F3EA"));
    g.setFont (juce::Font ("Inter", 24.0f, juce::Font::bold));
    g.drawFittedText ("DREAMSPACE", juce::Rectangle<int>(30, 20, 200, 30), juce::Justification::left, 1);

    g.setColour (juce::Colour::fromString ("#FFAAB1C2"));
    g.setFont (juce::Font ("Inter", 10.0f, juce::Font::bold));
    g.drawFittedText ("CREATIVE SPACE MAKER", juce::Rectangle<int>(30, 44, 200, 15), juce::Justification::left, 1);

    // Left Column Panel (Reverb / Echo)
    juce::Rectangle<float> leftPanel (30.0f, 75.0f, 135.0f, 295.0f);
    g.setColour (juce::Colour::fromString ("#FF161821"));
    g.fillRoundedRectangle (leftPanel, 8.0f);
    g.setColour (juce::Colour::fromString ("#FF222735"));
    g.drawRoundedRectangle (leftPanel, 8.0f, 1.0f);

    // Right Column Panel (Feedback / Warmth)
    juce::Rectangle<float> rightPanel (435.0f, 75.0f, 135.0f, 295.0f);
    g.setColour (juce::Colour::fromString ("#FF161821"));
    g.fillRoundedRectangle (rightPanel, 8.0f);
    g.setColour (juce::Colour::fromString ("#FF222735"));
    g.drawRoundedRectangle (rightPanel, 8.0f, 1.0f);

    // Center Panel (Vibe / Mix / Trim)
    juce::Rectangle<float> centerPanel (185.0f, 55.0f, 230.0f, 315.0f);
    g.setColour (juce::Colour::fromString ("#FF191C26"));
    g.fillRoundedRectangle (centerPanel, 12.0f);
    g.setColour (juce::Colour::fromString ("#FF303545"));
    g.drawRoundedRectangle (centerPanel, 12.0f, 1.5f);

    // Section Labels
    g.setColour (juce::Colour::fromString ("#FFF7F3EA"));
    g.setFont (juce::Font ("Inter", 11.0f, juce::Font::bold));

    // Left Panel Titles
    g.drawFittedText ("SPACE", juce::Rectangle<int>(30, 85, 135, 15), juce::Justification::centred, 1);
    g.drawFittedText ("ECHO", juce::Rectangle<int>(30, 215, 135, 15), juce::Justification::centred, 1);

    // Right Panel Titles
    g.drawFittedText ("FEEDBACK", juce::Rectangle<int>(435, 85, 135, 15), juce::Justification::centred, 1);
    g.drawFittedText ("WARMTH", juce::Rectangle<int>(435, 215, 135, 15), juce::Justification::centred, 1);

    // Center Panel Titles
    g.setColour (juce::Colour::fromString ("#FF6E7BFF")); // Glow highlight color for primary macro label
    g.drawFittedText ("VIBE MACRO", juce::Rectangle<int>(185, 65, 230, 15), juce::Justification::centred, 1);

    g.setColour (juce::Colour::fromString ("#FFF7F3EA"));
    g.drawFittedText ("MIX", juce::Rectangle<int>(185, 255, 115, 15), juce::Justification::centred, 1);
    g.drawFittedText ("TRIM", juce::Rectangle<int>(300, 255, 115, 15), juce::Justification::centred, 1);
}

void DreamSpaceAudioProcessorEditor::resized()
{
    // Symmetrical Layout bounds
    // Left column
    reverbSizeSlider.setBounds (48, 100, 100, 110);
    delayTimeSlider.setBounds (48, 230, 100, 110);

    // Right column
    delayFeedbackSlider.setBounds (453, 100, 100, 110);
    toneSlider.setBounds (453, 230, 100, 110);

    // Center column
    vibeSlider.setBounds (210, 85, 180, 165);
    mixSlider.setBounds (197, 270, 90, 90);
    trimSlider.setBounds (313, 270, 90, 90);
}
