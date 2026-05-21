#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"

class DreamSpaceAudioProcessorEditor  : public juce::AudioProcessorEditor
{
public:
    DreamSpaceAudioProcessorEditor (DreamSpaceAudioProcessor&);
    ~DreamSpaceAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    // Custom Look and Feel matching DESIGN.md & Baby Audio vibe
    class BabyAudioLookAndFeel : public juce::LookAndFeel_V4
    {
    public:
        BabyAudioLookAndFeel()
        {
            setColour (juce::Slider::thumbColourId, juce::Colour::fromString ("#FF6E7BFF"));
            setColour (juce::Slider::rotarySliderFillColourId, juce::Colour::fromString ("#FF303545"));
            setColour (juce::Slider::rotarySliderOutlineColourId, juce::Colour::fromString ("#FF191C24"));
        }

        void drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height,
                               float sliderPosProportional, float rotaryStartAngle, float rotaryEndAngle,
                               juce::Slider& slider) override
        {
            auto bounds = juce::Rectangle<float> (x, y, width, height).reduced (8.0f);
            auto radius = juce::jmin (bounds.getWidth(), bounds.getHeight()) / 2.0f;
            auto toX = bounds.getCentreX();
            auto toY = bounds.getCentreY();
            auto lineW = (slider.getName() == "vibe") ? 8.0f : 5.0f;
            auto arcRadius = radius - lineW * 1.5f;

            // 1. Draw outline track
            juce::Path backgroundArc;
            backgroundArc.addCentredArc (toX, toY, arcRadius, arcRadius, 0.0f, rotaryStartAngle, rotaryEndAngle, true);
            g.setColour (juce::Colour::fromString ("#FF1E222D"));
            g.strokePath (backgroundArc, juce::PathStrokeType (lineW, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

            // 2. Draw active fill path
            if (sliderPosProportional > 0.0f)
            {
                auto currentAngle = rotaryStartAngle + sliderPosProportional * (rotaryEndAngle - rotaryStartAngle);
                juce::Path valueArc;
                valueArc.addCentredArc (toX, toY, arcRadius, arcRadius, 0.0f, rotaryStartAngle, currentAngle, true);
                
                // Highlight vibe in violet, others in mint/green
                juce::Colour activeColor = (slider.getName() == "vibe") 
                    ? juce::Colour::fromString ("#FF6E7BFF") 
                    : juce::Colour::fromString ("#FF38D39F");
                    
                g.setColour (activeColor);
                g.strokePath (valueArc, juce::PathStrokeType (lineW, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
            }

            // 3. Draw dial center cap
            auto dialRadius = arcRadius - lineW * 0.75f;
            g.setColour (juce::Colour::fromString ("#FF12141C"));
            g.fillEllipse (toX - dialRadius, toY - dialRadius, dialRadius * 2.0f, dialRadius * 2.0f);
            
            g.setColour (juce::Colour::fromString ("#FF222735"));
            g.drawEllipse (toX - dialRadius, toY - dialRadius, dialRadius * 2.0f, dialRadius * 2.0f, 1.5f);

            // 4. Draw pointer indicator dot
            auto angle = rotaryStartAngle + sliderPosProportional * (rotaryEndAngle - rotaryStartAngle);
            auto dotRadius = (slider.getName() == "vibe") ? 4.5f : 3.0f;
            auto dotDistance = dialRadius * 0.62f;
            auto dotX = toX + dotDistance * std::sin (angle);
            auto dotY = toY - dotDistance * std::cos (angle);

            g.setColour (juce::Colour::fromString ("#FFF7F3EA"));
            g.fillEllipse (dotX - dotRadius, dotY - dotRadius, dotRadius * 2.0f, dotRadius * 2.0f);
        }
    };

    BabyAudioLookAndFeel customLookAndFeel;

    // Rotary Sliders
    juce::Slider vibeSlider;
    juce::Slider reverbSizeSlider;
    juce::Slider delayTimeSlider;
    juce::Slider delayFeedbackSlider;
    juce::Slider toneSlider;
    juce::Slider mixSlider;
    juce::Slider trimSlider;

    // APVTS Attachments
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> vibeAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> reverbSizeAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> delayTimeAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> delayFeedbackAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> toneAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> mixAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> trimAttachment;

    DreamSpaceAudioProcessor& audioProcessor;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (DreamSpaceAudioProcessorEditor)
};
