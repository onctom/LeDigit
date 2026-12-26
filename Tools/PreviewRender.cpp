#include "PluginEditor.h"
#include "PluginProcessor.h"

#include <juce_gui_basics/juce_gui_basics.h>

#include <iostream>

int main (int argc, char* argv[])
{
    juce::ScopedJuceInitialiser_GUI juceInit;

    const auto output = juce::File::getCurrentWorkingDirectory().getChildFile (
        argc > 1 ? argv[1] : "docs/ledigit-panel.png");
    const auto width = argc > 2 ? juce::jmax (750, juce::String (argv[2]).getIntValue())
                                : ledigit::LeDigitPanel::designWidth;
    const auto height = argc > 3 ? juce::jmax (420, juce::String (argv[3]).getIntValue())
                                 : width * ledigit::LeDigitPanel::designHeight
                                       / ledigit::LeDigitPanel::designWidth;

    // Optional positional arguments: program index (0..31) and power state ("on"/"off").
    const auto program = argc > 4
                             ? juce::jlimit (0, ledigit::numPrograms - 1,
                                             juce::String (argv[4]).getIntValue())
                             : 0;
    const auto powered = argc > 5 ? juce::String (argv[5]).toLowerCase() != "off"
                                  : true;

    ledigit::LeDigitAudioProcessor processor;
    processor.loadProgram (program);
    processor.setPowered (powered);
    processor.prepareToPlay (48000.0, 512);

    std::unique_ptr<juce::AudioProcessorEditor> editor (processor.createEditor());
    editor->setSize (width, height);
    editor->setVisible (true);

    juce::Image image (juce::Image::ARGB, width, height, true);
    {
        juce::Graphics g (image);
        editor->paintEntireComponent (g, true);
    }

    output.getParentDirectory().createDirectory();

    // FileOutputStream keeps existing trailing bytes; start from a clean file so
    // re-rendering the preview never appends a second PNG to the old one.
    output.deleteFile();

    if (auto stream = std::unique_ptr<juce::FileOutputStream> (output.createOutputStream()))
    {
        juce::PNGImageFormat png;
        if (! png.writeImageToStream (image, *stream))
        {
            std::cerr << "Could not encode the preview.\n";
            return 1;
        }
    }
    else
    {
        std::cerr << "Could not open " << output.getFullPathName() << " for writing.\n";
        return 1;
    }

    editor.reset();
    processor.releaseResources();
    std::cout << "Rendered " << output.getFullPathName() << '\n';
    return 0;
}
