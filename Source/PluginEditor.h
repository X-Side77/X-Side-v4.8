#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

class XSideAudioProcessorEditor final
    : public juce::AudioProcessorEditor
{
public:
    explicit XSideAudioProcessorEditor(XSideAudioProcessor&);
    ~XSideAudioProcessorEditor() override = default;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    XSideAudioProcessor& p;

    juce::Label title;
    juce::Label presetCaption, presetName, info;
    juce::Label liveTitle, midiStatus;

    juce::Label labelA, labelB, labelLow, labelHigh, labelMix;

    juce::ComboBox presets, effect, variation, engine;
    juce::Slider a,b,low,high,mix;
    juce::ToggleButton bypass { "BYPASS" };

    juce::ComboBox midiOut, midiChannel;
    juce::TextButton refreshMidi { "REFRESH MIDI" };
    juce::TextButton connectMidi { "CONNECT DSP" };
    juce::TextButton disconnectMidi { "DISCONNECT" };

    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> ae,av,aeng;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> aa,ab,al,ah,am;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> aby;

    juce::OwnedArray<juce::TextButton> liveRecallButtons;
    juce::OwnedArray<juce::TextButton> liveSetButtons;

    void rebuildPresetMenu();
    void rebuildLiveButtons();
    void rebuildMidiMenu();
    void updateLabels();

    static void setupKnob(juce::Slider&, const juce::String&);
    static void setupKnobLabel(juce::Label&, const juce::String&);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(XSideAudioProcessorEditor)
};
