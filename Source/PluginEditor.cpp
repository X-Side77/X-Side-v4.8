#include "PluginEditor.h"

static const char* effectNames[32] =
{
    "Cathedral","Plate","Small Hall","Room","Studio","Concert","Stage","Vocal",
    "Percussion","Delay","Echo","Gated Reverb","Reverse Reverb","Vocal Distortion",
    "Rotary Speaker","Vocoder","Pitch","Flanger","Chorus","Tremolo & Delay",
    "Delay & Reverb","Pitch & Reverb","Flanger & Reverb","Chorus & Reverb",
    "Pitch / Reverb","Flanger / Reverb","Chorus / Reverb","Tremolo / Reverb",
    "Delay / Reverb","Pitch / Echo","Flanger / Echo","Chorus / Echo"
};

void XSideAudioProcessorEditor::setupKnob(
    juce::Slider& s,
    const juce::String& suffix)
{
    s.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    s.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 66, 20);
    s.setTextValueSuffix(suffix);

    s.setRotaryParameters(
        juce::MathConstants<float>::pi * 1.20f,
        juce::MathConstants<float>::pi * 2.80f,
        true);

    s.setColour(
        juce::Slider::rotarySliderOutlineColourId,
        juce::Colour(0xff353a40));

    s.setColour(
        juce::Slider::rotarySliderFillColourId,
        juce::Colour(0xff8d98a3));

    s.setColour(
        juce::Slider::thumbColourId,
        juce::Colour(0xffe8e8e4));

    s.setColour(
        juce::Slider::textBoxBackgroundColourId,
        juce::Colour(0xff101316));

    s.setColour(
        juce::Slider::textBoxOutlineColourId,
        juce::Colour(0xff30363d));

    s.setColour(
        juce::Slider::textBoxTextColourId,
        juce::Colour(0xff8dff78));
}

void XSideAudioProcessorEditor::setupKnobLabel(
    juce::Label& label,
    const juce::String& text)
{
    label.setText(text, juce::dontSendNotification);
    label.setJustificationType(juce::Justification::centred);
    label.setFont(juce::FontOptions(12.0f, juce::Font::bold));
    label.setColour(
        juce::Label::textColourId,
        juce::Colour(0xffd8d9d5));
}

XSideAudioProcessorEditor::XSideAudioProcessorEditor(
    XSideAudioProcessor& proc)
    : AudioProcessorEditor(&proc),
      p(proc)
{
    setSize(1040, 650);

    title.setText(
        "X-SIDE VST3 | v4.8 | DSP1000P CONTROLLER",
        juce::dontSendNotification);

    title.setFont(
        juce::FontOptions(20.0f, juce::Font::bold));

    title.setColour(
        juce::Label::textColourId,
        juce::Colour(0xff141414));

    addAndMakeVisible(title);

    presetCaption.setText(
        "PRESET",
        juce::dontSendNotification);

    presetCaption.setFont(
        juce::FontOptions(11.0f, juce::Font::bold));

    presetCaption.setColour(
        juce::Label::textColourId,
        juce::Colour(0xff9aa4ad));

    addAndMakeVisible(presetCaption);

    presetName.setText(
        p.getCurrentPresetName(),
        juce::dontSendNotification);

    presetName.setColour(
        juce::Label::textColourId,
        juce::Colour(0xff8dff78));

    presetName.setFont(
        juce::FontOptions(17.0f, juce::Font::bold));

    addAndMakeVisible(presetName);

    info.setColour(
        juce::Label::textColourId,
        juce::Colour(0xffa7b0b7));

    info.setFont(
        juce::FontOptions(11.5f));

    addAndMakeVisible(info);

    liveTitle.setText(
        "LIVE SLOTS",
        juce::dontSendNotification);

    liveTitle.setFont(
        juce::FontOptions(13.0f, juce::Font::bold));

    liveTitle.setColour(
        juce::Label::textColourId,
        juce::Colour(0xffd7d8d4));

    addAndMakeVisible(liveTitle);

    midiStatus.setFont(
        juce::FontOptions(11.5f, juce::Font::bold));

    addAndMakeVisible(midiStatus);

    addAndMakeVisible(presets);
    rebuildPresetMenu();

    presets.onChange =
        [this]
        {
            const auto fp = p.getFactoryPresets();

            if (auto* arr = fp.getArray())
            {
                const int i = presets.getSelectedId() - 1;

                if (juce::isPositiveAndBelow(i, arr->size()))
                {
                    p.loadFactoryPreset((*arr)[i]);
                    updateLabels();
                }
            }
        };

    for (int i = 0; i < 32; ++i)
    {
        effect.addItem(
            juce::String(i + 1).paddedLeft('0', 2)
            + "  "
            + effectNames[i],
            i + 1);
    }

    for (int i = 0; i < 32; ++i)
        variation.addItem(juce::String(i + 1), i + 1);

    engine.addItemList({ "COUPLE", "LEFT", "RIGHT" }, 1);

    addAndMakeVisible(effect);
    addAndMakeVisible(variation);
    addAndMakeVisible(engine);

    setupKnob(a, "");
    setupKnob(b, "");
    setupKnob(low, "");
    setupKnob(high, "");
    setupKnob(mix, "%");

    setupKnobLabel(labelA, "PARAM A");
    setupKnobLabel(labelB, "PARAM B");
    setupKnobLabel(labelLow, "LOW EQ");
    setupKnobLabel(labelHigh, "HIGH EQ");
    setupKnobLabel(labelMix, "DRY / WET");

    for (auto* label : { &labelA, &labelB, &labelLow, &labelHigh, &labelMix })
        addAndMakeVisible(*label);

    for (auto* slider : { &a, &b, &low, &high, &mix })
        addAndMakeVisible(*slider);

    addAndMakeVisible(bypass);

    ae =
        std::make_unique<
            juce::AudioProcessorValueTreeState::ComboBoxAttachment>(
            p.apvts, "effect", effect);

    av =
        std::make_unique<
            juce::AudioProcessorValueTreeState::ComboBoxAttachment>(
            p.apvts, "variation", variation);

    aeng =
        std::make_unique<
            juce::AudioProcessorValueTreeState::ComboBoxAttachment>(
            p.apvts, "engine", engine);

    aa =
        std::make_unique<
            juce::AudioProcessorValueTreeState::SliderAttachment>(
            p.apvts, "editA", a);

    ab =
        std::make_unique<
            juce::AudioProcessorValueTreeState::SliderAttachment>(
            p.apvts, "editB", b);

    al =
        std::make_unique<
            juce::AudioProcessorValueTreeState::SliderAttachment>(
            p.apvts, "lowEQ", low);

    ah =
        std::make_unique<
            juce::AudioProcessorValueTreeState::SliderAttachment>(
            p.apvts, "highEQ", high);

    am =
        std::make_unique<
            juce::AudioProcessorValueTreeState::SliderAttachment>(
            p.apvts, "dryWet", mix);

    aby =
        std::make_unique<
            juce::AudioProcessorValueTreeState::ButtonAttachment>(
            p.apvts, "bypass", bypass);

    effect.onChange = [this] { updateLabels(); };
    variation.onChange = [this] { updateLabels(); };

    rebuildLiveButtons();

    addAndMakeVisible(midiOut);
    addAndMakeVisible(midiChannel);
    addAndMakeVisible(refreshMidi);
    addAndMakeVisible(connectMidi);
    addAndMakeVisible(disconnectMidi);

    for (int ch = 1; ch <= 16; ++ch)
        midiChannel.addItem(juce::String(ch), ch);

    midiChannel.setSelectedId(
        p.getMidiChannel(),
        juce::dontSendNotification);

    midiChannel.onChange =
        [this]
        {
            p.setMidiChannel(midiChannel.getSelectedId());
            updateLabels();
        };

    rebuildMidiMenu();

    midiOut.onChange =
        [this]
        {
            p.setSelectedMidiOutIndex(
                midiOut.getSelectedItemIndex());
        };

    refreshMidi.onClick =
        [this]
        {
            rebuildMidiMenu();
            updateLabels();
        };

    connectMidi.onClick =
        [this]
        {
            p.setSelectedMidiOutIndex(
                midiOut.getSelectedItemIndex());

            if (!p.connectMidiOut())
            {
                juce::NativeMessageBox::showMessageBoxAsync(
                    juce::MessageBoxIconType::WarningIcon,
                    "X-Side MIDI",
                    p.getLastMidiError());
            }

            updateLabels();
        };

    disconnectMidi.onClick =
        [this]
        {
            p.disconnectMidiOut();
            updateLabels();
        };

    updateLabels();
}

void XSideAudioProcessorEditor::rebuildPresetMenu()
{
    presets.clear();

    const auto fp = p.getFactoryPresets();
    auto* arr = fp.getArray();

    if (arr == nullptr)
        return;

    for (int i = 0; i < arr->size(); ++i)
    {
        juce::String name =
            "Preset " + juce::String(i + 1);

        const juce::var& presetVar = (*arr)[i];

        if (presetVar.isObject())
        {
            auto* object = presetVar.getDynamicObject();

            if (object != nullptr
                && object->hasProperty("name"))
            {
                name =
                    object->getProperty("name").toString();
            }
        }

        presets.addItem(name, i + 1);
    }
}

void XSideAudioProcessorEditor::rebuildLiveButtons()
{
    liveRecallButtons.clear();
    liveSetButtons.clear();

    for (int i = 0; i < 12; ++i)
    {
        auto* recall =
            liveRecallButtons.add(
                new juce::TextButton(
                    p.getLiveSlotName(i)));

        auto* store =
            liveSetButtons.add(
                new juce::TextButton(
                    "SET " + juce::String(i + 1)));

        recall->setColour(
            juce::TextButton::buttonColourId,
            juce::Colour(0xff252b30));

        recall->setColour(
            juce::TextButton::textColourOffId,
            juce::Colour(0xffe4e5e1));

        store->setColour(
            juce::TextButton::buttonColourId,
            juce::Colour(0xff353c43));

        addAndMakeVisible(recall);
        addAndMakeVisible(store);

        recall->onClick =
            [this, i]
            {
                p.recallLiveSlot(i);
                updateLabels();
            };

        store->onClick =
            [this, i]
            {
                p.storeLiveSlot(i);
                rebuildLiveButtons();
            };
    }

    resized();
    repaint();
}

void XSideAudioProcessorEditor::rebuildMidiMenu()
{
    const int previousIndex =
        p.getSelectedMidiOutIndex();

    midiOut.clear(
        juce::dontSendNotification);

    const auto names =
        p.getMidiOutNames();

    midiOut.addItemList(
        names,
        1);

    if (juce::isPositiveAndBelow(
            previousIndex,
            midiOut.getNumItems()))
    {
        midiOut.setSelectedItemIndex(
            previousIndex,
            juce::dontSendNotification);
    }
}

void XSideAudioProcessorEditor::updateLabels()
{
    presetName.setText(
        p.getCurrentPresetName(),
        juce::dontSendNotification);

    auto* fxParam =
        p.apvts.getRawParameterValue("effect");

    auto* varParam =
        p.apvts.getRawParameterValue("variation");

    if (fxParam != nullptr
        && varParam != nullptr)
    {
        const int fx =
            juce::jlimit(
                0,
                31,
                juce::roundToInt(
                    fxParam->load()));

        const int var =
            juce::jlimit(
                0,
                31,
                juce::roundToInt(
                    varParam->load()));

        info.setText(
            juce::String(effectNames[fx])
            + " | VAR "
            + juce::String(var + 1)
            + " | MIDI CH "
            + juce::String(p.getMidiChannel()),
            juce::dontSendNotification);
    }

    midiStatus.setText(
        p.getMidiStatusText(),
        juce::dontSendNotification);

    midiStatus.setColour(
        juce::Label::textColourId,
        p.isMidiOutConnected()
            ? juce::Colour(0xff8dff78)
            : juce::Colour(0xffff7366));
}

void XSideAudioProcessorEditor::paint(
    juce::Graphics& g)
{
    g.fillAll(
        juce::Colour(0xff111417));

    g.setColour(
        juce::Colour(0xff1a1e22));

    g.fillRoundedRectangle(
        getLocalBounds().toFloat().reduced(8),
        10.0f);

    g.setColour(
        juce::Colour(0xffb8b9b5));

    g.fillRoundedRectangle(
        12.0f,
        12.0f,
        static_cast<float>(getWidth() - 24),
        48.0f,
        5.0f);

    g.setColour(
        juce::Colour(0xff2c3238));

    g.drawRoundedRectangle(
        getLocalBounds().toFloat().reduced(8),
        10.0f,
        1.0f);

    // Main control panel
    g.setColour(
        juce::Colour(0xff171b1f));

    g.fillRoundedRectangle(
        18.0f,
        132.0f,
        static_cast<float>(getWidth() - 36),
        250.0f,
        7.0f);
}

void XSideAudioProcessorEditor::resized()
{
    title.setBounds(
        28,
        17,
        getWidth() - 56,
        36);

    presetCaption.setBounds(
        28,
        75,
        100,
        18);

    presetName.setBounds(
        28,
        92,
        500,
        28);

    info.setBounds(
        545,
        92,
        getWidth() - 573,
        28);

    // Main selector row
    presets.setBounds(
        34,
        145,
        315,
        34);

    effect.setBounds(
        365,
        145,
        250,
        34);

    variation.setBounds(
        631,
        145,
        80,
        34);

    engine.setBounds(
        727,
        145,
        115,
        34);

    bypass.setBounds(
        864,
        145,
        110,
        34);

    // Compact knobs
    const int knobY = 214;
    const int knobLabelY = 194;
    const int knobW = 116;
    const int knobH = 132;
    const int gap = 46;
    const int totalW = knobW * 5 + gap * 4;
    const int startX = (getWidth() - totalW) / 2;

    labelA.setBounds(startX, knobLabelY, knobW, 20);
    labelB.setBounds(startX + (knobW + gap), knobLabelY, knobW, 20);
    labelLow.setBounds(startX + (knobW + gap) * 2, knobLabelY, knobW, 20);
    labelHigh.setBounds(startX + (knobW + gap) * 3, knobLabelY, knobW, 20);
    labelMix.setBounds(startX + (knobW + gap) * 4, knobLabelY, knobW, 20);

    a.setBounds(startX, knobY, knobW, knobH);
    b.setBounds(startX + (knobW + gap), knobY, knobW, knobH);
    low.setBounds(startX + (knobW + gap) * 2, knobY, knobW, knobH);
    high.setBounds(startX + (knobW + gap) * 3, knobY, knobW, knobH);
    mix.setBounds(startX + (knobW + gap) * 4, knobY, knobW, knobH);

    // MIDI strip
    midiOut.setBounds(
        32,
        405,
        265,
        32);

    midiChannel.setBounds(
        308,
        405,
        62,
        32);

    refreshMidi.setBounds(
        382,
        405,
        112,
        32);

    connectMidi.setBounds(
        506,
        405,
        118,
        32);

    disconnectMidi.setBounds(
        636,
        405,
        110,
        32);

    midiStatus.setBounds(
        765,
        405,
        240,
        32);

    liveTitle.setBounds(
        28,
        458,
        160,
        24);

    // LIVE: 6 columns x 2 rows for compact layout
    const int cols = 6;
    const int rows = 2;
    const int areaX = 24;
    const int areaY = 490;
    const int areaW = getWidth() - 48;
    const int areaH = getHeight() - areaY - 18;

    const int cellW = areaW / cols;
    const int cellH = areaH / rows;

    for (int i = 0; i < 12; ++i)
    {
        const int col = i % cols;
        const int row = i / cols;

        auto cell =
            juce::Rectangle<int>(
                areaX + col * cellW,
                areaY + row * cellH,
                cellW,
                cellH)
                .reduced(5);

        auto setArea =
            cell.removeFromBottom(25);

        if (juce::isPositiveAndBelow(
                i,
                liveRecallButtons.size()))
        {
            liveRecallButtons[i]
                ->setBounds(cell);
        }

        if (juce::isPositiveAndBelow(
                i,
                liveSetButtons.size()))
        {
            liveSetButtons[i]
                ->setBounds(setArea);
        }
    }
}
