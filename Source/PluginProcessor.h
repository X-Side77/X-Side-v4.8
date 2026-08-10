#pragma once
#include <JuceHeader.h>
#include <atomic>

class XSideAudioProcessor final
    : public juce::AudioProcessor,
      private juce::AudioProcessorValueTreeState::Listener
{
public:
    XSideAudioProcessor();
    ~XSideAudioProcessor() override;

    void prepareToPlay(double, int) override {}
    void releaseResources() override {}
    bool isBusesLayoutSupported(const BusesLayout&) const override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return "X-Side"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int, const juce::String&) override {}

    void getStateInformation(juce::MemoryBlock&) override;
    void setStateInformation(const void*, int) override;

    juce::AudioProcessorValueTreeState apvts;
    static juce::AudioProcessorValueTreeState::ParameterLayout createLayout();

    juce::var getFactoryPresets() const { return factoryPresets; }
    void loadFactoryPreset(const juce::var&);
    juce::String getCurrentPresetName() const { return currentPresetName; }

    void storeLiveSlot(int slot);
    void recallLiveSlot(int slot);
    juce::String getLiveSlotName(int slot) const;
    bool liveSlotHasData(int slot) const;

    // Safe MIDI OUT only
    juce::StringArray getMidiOutNames() const;
    void setSelectedMidiOutIndex(int index) { selectedMidiOutIndex = index; }
    int getSelectedMidiOutIndex() const { return selectedMidiOutIndex; }

    bool connectMidiOut();
    void disconnectMidiOut();
    bool isMidiOutConnected() const { return midiOut != nullptr; }
    juce::String getMidiStatusText() const;
    juce::String getLastMidiError() const { return lastMidiError; }

    void setMidiChannel(int channel) { midiChannel = juce::jlimit(1, 16, channel); }
    int getMidiChannel() const { return midiChannel; }

private:
    juce::var factoryPresets;
    juce::String currentPresetName { "DSP Capture" };
    juce::Array<juce::var> liveSlots;

    std::unique_ptr<juce::MidiOutput> midiOut;
    juce::CriticalSection midiOutLock;

    int selectedMidiOutIndex = -1;
    int midiChannel = 1;
    juce::String lastMidiError;

    std::atomic<bool> suppressMidiOut { false };

    juce::var snapshot() const;
    void applySnapshot(const juce::var&);

    void parameterChanged(const juce::String&, float) override;
    void sendCC(int cc, int value);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(XSideAudioProcessor)
};
