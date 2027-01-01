#include <juce_audio_utils/juce_audio_utils.h>

class VampireProcessor : public juce::AudioProcessor
{
public:
    VampireProcessor()
        : AudioProcessor (BusesProperties().withOutput ("Output", juce::AudioChannelSet::stereo(), true))
    {
        formats.registerBasicFormats();
        for (int i = 0; i < 8; ++i)
            synth.addVoice (new juce::SamplerVoice());
    }

    void loadSample (const juce::File& file)
    {
        std::unique_ptr<juce::AudioFormatReader> reader (formats.createReaderFor (file));
        if (reader == nullptr)
            return;

        juce::BigInteger notes;
        notes.setRange (0, 128, true);

        synth.clearSounds();
        synth.addSound (new juce::SamplerSound ("sample", *reader, notes, 60, 0.005, 0.1, 60.0));
        thumbnail.setSource (new juce::FileInputSource (file));
    }

    void prepareToPlay (double sampleRate, int) override { synth.setCurrentPlaybackSampleRate (sampleRate); }
    void releaseResources() override {}

    void processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi) override
    {
        buffer.clear();
        keyboard.processNextMidiBuffer (midi, 0, buffer.getNumSamples(), true);
        synth.renderNextBlock (buffer, midi, 0, buffer.getNumSamples());
    }

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }
    const juce::String getName() const override { return "Vampire Sampler"; }
    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return false; }
    double getTailLengthSeconds() const override { return 0.1; }
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}
    void getStateInformation (juce::MemoryBlock&) override {}
    void setStateInformation (const void*, int) override {}

    juce::AudioFormatManager formats;
    juce::AudioThumbnailCache cache { 4 };
    juce::AudioThumbnail thumbnail { 256, formats, cache };
    juce::MidiKeyboardState keyboard;
    juce::Synthesiser synth;
};

class VampireEditor : public juce::AudioProcessorEditor,
                      private juce::ChangeListener
{
public:
    explicit VampireEditor (VampireProcessor& p)
        : AudioProcessorEditor (p), processor (p),
          piano (p.keyboard, juce::MidiKeyboardComponent::horizontalKeyboard)
    {
        addButton.setColour (juce::TextButton::buttonColourId, juce::Colour (0xff8b0000));
        addButton.onClick = [this] { chooseFile(); };
        addAndMakeVisible (addButton);
        addAndMakeVisible (piano);
        processor.thumbnail.addChangeListener (this);
        setSize (800, 450);
    }

    ~VampireEditor() override { processor.thumbnail.removeChangeListener (this); }

    void paint (juce::Graphics& g) override
    {
        g.fillAll (juce::Colour (0xff0d0708));
        g.setColour (juce::Colour (0xffb3001b));
        g.setFont (28.0f);
        g.drawText ("VAMPIRE SAMPLER", 20, 12, 500, 40, juce::Justification::centredLeft);

        juce::Rectangle<int> wave (20, 70, getWidth() - 40, 260);
        g.setColour (juce::Colour (0xff1c0d10));
        g.fillRoundedRectangle (wave.toFloat(), 10.0f);
        g.setColour (juce::Colour (0xffd1002a));

        if (processor.thumbnail.getTotalLength() > 0.0)
            processor.thumbnail.drawChannels (g, wave.reduced (8), 0.0, processor.thumbnail.getTotalLength(), 1.0f);
        else
            g.drawText (juce::String::fromUTF8 ("Pulsa + para a\xc3\xb1" "adir un sonido"), wave, juce::Justification::centred);
    }

    void resized() override
    {
        addButton.setBounds (getWidth() - 70, 14, 50, 40);
        piano.setBounds (20, 345, getWidth() - 40, 90);
    }

private:
    void chooseFile()
    {
        chooser = std::make_unique<juce::FileChooser> ("Elige un sonido", juce::File(), "*.wav;*.mp3;*.aif;*.aiff;*.flac;*.ogg");
        chooser->launchAsync (juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles,
                              [this] (const juce::FileChooser& fc)
                              {
                                  if (fc.getResult().existsAsFile())
                                      processor.loadSample (fc.getResult());
                              });
    }

    void changeListenerCallback (juce::ChangeBroadcaster*) override { repaint(); }

    VampireProcessor& processor;
    juce::TextButton addButton { "+" };
    juce::MidiKeyboardComponent piano;
    std::unique_ptr<juce::FileChooser> chooser;
};

juce::AudioProcessorEditor* VampireProcessor::createEditor() { return new VampireEditor (*this); }

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new VampireProcessor(); }
