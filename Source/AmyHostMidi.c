// Host-side MIDI hooks for the vendored AMY synthesiser.
//
// LeDigit receives MIDI from the plug-in host through JUCE, so AMY's own
// hardware MIDI layer is disabled with AMY_HOST_MIDI=1. AMY still references
// these entry points from its platform-neutral code; providing no-op
// implementations keeps the build self-contained on every platform.
//
// This matters especially on macOS: AMY's desktop macOS port normally relies
// on a separate macos_midi.m (MACOS builds) or the Linux/Windows empty
// fallbacks. Without them, linking fails with undefined _run_midi/_stop_midi.

#include <stddef.h>

#include "amy_midi.h"

void run_midi(void)
{
}

void stop_midi(void)
{
}

void midi_out(uint8_t* bytes, uint16_t len)
{
    midi_out_external_hook(bytes, len);
}
