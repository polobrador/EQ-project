#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
AudioPluginAudioProcessorEditor::AudioPluginAudioProcessorEditor (AudioPluginAudioProcessor& p)
    : AudioProcessorEditor (&p), processorRef (p)
{
    juce::ignoreUnused (processorRef);
    // Make sure that before the constructor has finished, you've set the
    // editor's size to whatever you need it to be.
    setSize (600, 400);

    addAndMakeVisible(lowGainSlider);
    lowGainSlider.setSliderStyle(juce::Slider::LinearVertical);
    lowGainSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 80, 20);
    lowGainAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(processorRef.getParameters(), "lowGain", lowGainSlider);

    addAndMakeVisible(midGainSlider);
    midGainSlider.setSliderStyle(juce::Slider::LinearVertical);
    midGainSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 80, 20);
    midGainAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(processorRef.getParameters(), "midGain", midGainSlider);

    addAndMakeVisible(highGainSlider);
    highGainSlider.setSliderStyle(juce::Slider::LinearVertical);
    highGainSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 80, 20);
    highGainAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(processorRef.getParameters(), "highGain", highGainSlider);

    addAndMakeVisible(lowGainLabel);
    lowGainLabel.setText("Low", juce::dontSendNotification);
    lowGainLabel.attachToComponent(&lowGainSlider, false);

    addAndMakeVisible(midGainLabel);
    midGainLabel.setText("Mid", juce::dontSendNotification);
    midGainLabel.attachToComponent(&midGainSlider, false);

    addAndMakeVisible(highGainLabel);
    highGainLabel.setText("High", juce::dontSendNotification);
    highGainLabel.attachToComponent(&highGainSlider, false);
}

AudioPluginAudioProcessorEditor::~AudioPluginAudioProcessorEditor()
{
}

//==============================================================================
void AudioPluginAudioProcessorEditor::paint (juce::Graphics& g)
{
    // (Our component is opaque, so we must completely fill the background with a solid colour)
    g.fillAll (getLookAndFeel().findColour (juce::ResizableWindow::backgroundColourId));

    g.setColour (juce::Colours::white);
    g.setFont (20.0f);
    g.drawFittedText ("Adaptive EQ", getLocalBounds().removeFromTop(50), juce::Justification::centred, 1);
}

void AudioPluginAudioProcessorEditor::resized()
{
    auto area = getLocalBounds().withTop(50);
    auto sliderWidth = area.getWidth() / 3;

    lowGainSlider.setBounds(area.removeFromLeft(sliderWidth).reduced(10));
    midGainSlider.setBounds(area.removeFromLeft(sliderWidth).reduced(10));
    highGainSlider.setBounds(area.reduced(10));
}
