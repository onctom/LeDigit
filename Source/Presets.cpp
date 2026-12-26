#include "Presets.h"

#include <cmath>

namespace ledigit
{
namespace
{
constexpr OperatorSettings op (float ratio, float level, float attackMs, float decayMs,
                               float sustain, float releaseMs) noexcept
{
    return { ratio, level, attackMs, decayMs, sustain, releaseMs };
}

constexpr Preset makePreset (const char* bank, const char* name, int algorithm, float feedback,
                             float reverb, float echo, float chorus, float master,
                             OperatorSettings o1, OperatorSettings o2,
                             OperatorSettings o3, OperatorSettings o4) noexcept
{
    return { bank, name, SoundSettings { 0, algorithm, feedback, reverb, echo, chorus, master,
                                        { o1, o2, o3, o4 } } };
}

constexpr std::array<AlgorithmInfo, numAlgorithms> kAlgorithms { {
    { 8, ",,1,2,3,4", "DUAL STACK", "OP2(OP1) + OP4(OP3)",
      "Two parallel two-operator stacks. Feedback on OP1.", { roleModulator | roleFeedback, roleCarrier, roleModulator, roleCarrier } },
    { 2, ",,1,2,3,4", "TWIN FOLD", "OP2(OP1) + OP4(OP3)",
      "Two stacked pairs with feedback on the second pair's modulator.", { roleModulator, roleCarrier, roleModulator | roleFeedback, roleCarrier } },
    { 10, ",,1,2,3,4", "PYRAMID", "OP1 + OP4(OP3(OP2))",
      "A three-operator tower beside an independent carrier. Feedback on OP2.", { roleCarrier, roleModulator | roleFeedback, roleModulator, roleCarrier } },
    { 17, ",,1,2,3,4", "CROWN", "OP4(OP2(OP1) + OP3)",
      "One carrier fed by a two-operator branch and a feedback operator.", { roleModulator, roleModulator, roleModulator | roleFeedback, roleCarrier } },
    { 18, ",,1,2,3,4", "CONVERGE", "OP4(OP1 + OP2 + OP3)",
      "Three modulators summed into a single carrier. Feedback on OP2.", { roleModulator, roleModulator | roleFeedback, roleModulator, roleCarrier } },
    { 27, ",,1,2,3,4", "BRANCH", "OP1 + OP3(OP2) + OP4",
      "One modulated carrier plus two independent carriers. Feedback on OP2.", { roleCarrier, roleModulator | roleFeedback, roleCarrier, roleCarrier } },
    { 20, ",,1,2,3,4", "FORK", "OP1 + OP3(OP2) + OP4(OP2)",
      "One modulator drives two carriers alongside an independent carrier. Feedback on OP2.", { roleCarrier, roleModulator | roleFeedback, roleCarrier, roleCarrier } },
    { 32, "1,2,3,4,,", "PARALLEL", "OP1 + OP2 + OP3 + OP4",
      "Four carriers summed directly. Feedback colours OP1.", { roleCarrier | roleFeedback, roleCarrier, roleCarrier, roleCarrier } }
} };

// All programs are original designs written for LeDigit's four-operator engine.
// Columns: bank, name, algorithm, feedback, reverb, echo, chorus, master, then OP1..OP4.
constexpr std::array<Preset, numPrograms> kPresets { {
    // ---------------------------------------------------------------- Bank A
    makePreset ("KEYS & BELLS", "Glass Horizon", 0, 0.36f, 0.38f, 0.25f, 0.35f, 0.78f,
                op (2.0f, 0.62f, 8.0f, 900.0f, 0.22f, 900.0f),
                op (1.0f, 0.84f, 8.0f, 1800.0f, 0.32f, 1400.0f),
                op (3.0f, 0.40f, 9.0f, 600.0f, 0.14f, 700.0f),
                op (1.0f, 0.74f, 9.0f, 1500.0f, 0.28f, 1200.0f)),
    makePreset ("KEYS & BELLS", "Velvet Tines", 1, 0.24f, 0.30f, 0.18f, 0.30f, 0.82f,
                op (1.0f, 0.52f, 6.0f, 700.0f, 0.12f, 600.0f),
                op (1.0f, 0.86f, 6.0f, 1600.0f, 0.30f, 1000.0f),
                op (4.0f, 0.34f, 5.0f, 260.0f, 0.04f, 260.0f),
                op (1.0f, 0.80f, 6.0f, 1800.0f, 0.34f, 1200.0f)),
    makePreset ("KEYS & BELLS", "Winter Chimes", 3, 0.40f, 0.50f, 0.35f, 0.30f, 0.74f,
                op (3.0f, 0.54f, 5.0f, 420.0f, 0.08f, 700.0f),
                op (1.0f, 0.55f, 5.0f, 900.0f, 0.18f, 900.0f),
                op (7.0f, 0.32f, 4.0f, 220.0f, 0.00f, 350.0f),
                op (1.0f, 0.86f, 5.0f, 1500.0f, 0.24f, 1300.0f)),
    makePreset ("KEYS & BELLS", "Rubber Marimba", 4, 0.26f, 0.20f, 0.12f, 0.16f, 0.86f,
                op (1.0f, 0.56f, 4.0f, 180.0f, 0.04f, 150.0f),
                op (3.0f, 0.36f, 4.0f, 85.0f, 0.00f, 85.0f),
                op (7.0f, 0.22f, 4.0f, 65.0f, 0.00f, 80.0f),
                op (1.0f, 0.95f, 4.0f, 270.0f, 0.02f, 230.0f)),
    makePreset ("KEYS & BELLS", "Analog Brass", 2, 0.30f, 0.25f, 0.15f, 0.40f, 0.80f,
                op (1.0f, 0.68f, 60.0f, 1200.0f, 0.62f, 500.0f),
                op (1.0f, 0.60f, 45.0f, 900.0f, 0.50f, 450.0f),
                op (2.0f, 0.54f, 55.0f, 800.0f, 0.45f, 500.0f),
                op (1.0f, 0.86f, 70.0f, 1400.0f, 0.66f, 600.0f)),
    makePreset ("KEYS & BELLS", "Hollow Reed", 5, 0.32f, 0.30f, 0.20f, 0.30f, 0.80f,
                op (1.0f, 0.34f, 25.0f, 350.0f, 0.55f, 300.0f),
                op (2.0f, 0.60f, 20.0f, 250.0f, 0.35f, 250.0f),
                op (1.0f, 0.32f, 25.0f, 350.0f, 0.55f, 300.0f),
                op (2.0f, 0.46f, 25.0f, 350.0f, 0.50f, 300.0f)),
    makePreset ("KEYS & BELLS", "Crystal Pluck", 6, 0.34f, 0.38f, 0.32f, 0.30f, 0.78f,
                op (1.0f, 0.64f, 4.0f, 260.0f, 0.00f, 300.0f),
                op (2.0f, 0.50f, 4.0f, 180.0f, 0.10f, 200.0f),
                op (1.0f, 0.50f, 4.0f, 450.0f, 0.15f, 450.0f),
                op (3.0f, 0.30f, 4.0f, 900.0f, 0.30f, 700.0f)),
    makePreset ("KEYS & BELLS", "Night Piano", 4, 0.20f, 0.35f, 0.12f, 0.22f, 0.80f,
                op (1.0f, 0.42f, 6.0f, 1500.0f, 0.12f, 900.0f),
                op (1.0f, 0.42f, 6.0f, 700.0f, 0.10f, 500.0f),
                op (2.0f, 0.28f, 6.0f, 500.0f, 0.05f, 400.0f),
                op (1.0f, 0.95f, 6.0f, 2600.0f, 0.22f, 1500.0f)),

    // ---------------------------------------------------------------- Bank B
    makePreset ("PADS & STRINGS", "Aurora Drift", 0, 0.26f, 0.55f, 0.25f, 0.55f, 0.72f,
                op (2.0f, 0.30f, 1200.0f, 2500.0f, 0.55f, 2400.0f),
                op (1.0f, 0.70f, 1400.0f, 3000.0f, 0.70f, 2800.0f),
                op (3.0f, 0.22f, 1000.0f, 2200.0f, 0.45f, 2200.0f),
                op (1.0f, 0.66f, 1300.0f, 2800.0f, 0.65f, 2600.0f)),
    makePreset ("PADS & STRINGS", "Slow Current", 2, 0.22f, 0.50f, 0.30f, 0.60f, 0.72f,
                op (1.0f, 0.56f, 900.0f, 2600.0f, 0.60f, 2200.0f),
                op (1.0f, 0.42f, 1100.0f, 2400.0f, 0.55f, 2300.0f),
                op (2.0f, 0.40f, 1000.0f, 2000.0f, 0.50f, 2100.0f),
                op (2.0f, 0.56f, 1200.0f, 2600.0f, 0.60f, 2400.0f)),
    makePreset ("PADS & STRINGS", "Cloud Cathedral", 3, 0.26f, 0.68f, 0.25f, 0.50f, 0.70f,
                op (1.5f, 0.34f, 1500.0f, 2400.0f, 0.50f, 3000.0f),
                op (1.0f, 0.60f, 1200.0f, 2200.0f, 0.55f, 2600.0f),
                op (2.0f, 0.44f, 1300.0f, 2000.0f, 0.40f, 2400.0f),
                op (1.0f, 0.82f, 1600.0f, 3000.0f, 0.65f, 3200.0f)),
    makePreset ("PADS & STRINGS", "Warm Ember", 1, 0.22f, 0.45f, 0.20f, 0.45f, 0.75f,
                op (1.0f, 0.38f, 700.0f, 2000.0f, 0.50f, 1800.0f),
                op (1.0f, 0.72f, 800.0f, 2400.0f, 0.60f, 2000.0f),
                op (1.0f, 0.36f, 900.0f, 1800.0f, 0.45f, 1700.0f),
                op (1.0f, 0.74f, 900.0f, 2600.0f, 0.62f, 2200.0f)),
    makePreset ("PADS & STRINGS", "Glass Choir", 3, 0.20f, 0.62f, 0.30f, 0.60f, 0.70f,
                op (2.0f, 0.34f, 600.0f, 1800.0f, 0.40f, 2200.0f),
                op (1.0f, 0.52f, 700.0f, 2000.0f, 0.45f, 2300.0f),
                op (3.0f, 0.28f, 650.0f, 1500.0f, 0.30f, 2000.0f),
                op (1.0f, 0.82f, 800.0f, 2400.0f, 0.55f, 2600.0f)),
    makePreset ("PADS & STRINGS", "Tidal Bloom", 6, 0.26f, 0.55f, 0.35f, 0.55f, 0.72f,
                op (1.0f, 0.50f, 1000.0f, 2800.0f, 0.55f, 2600.0f),
                op (2.0f, 0.45f, 900.0f, 2200.0f, 0.45f, 2200.0f),
                op (1.0f, 0.38f, 1100.0f, 2600.0f, 0.50f, 2500.0f),
                op (3.0f, 0.24f, 1200.0f, 2400.0f, 0.50f, 2500.0f)),
    makePreset ("PADS & STRINGS", "Soft Focus", 1, 0.16f, 0.50f, 0.25f, 0.50f, 0.74f,
                op (1.0f, 0.32f, 1600.0f, 3000.0f, 0.60f, 3200.0f),
                op (1.0f, 0.72f, 1800.0f, 3400.0f, 0.68f, 3500.0f),
                op (1.0f, 0.30f, 1700.0f, 2800.0f, 0.55f, 3000.0f),
                op (2.0f, 0.54f, 1700.0f, 3200.0f, 0.62f, 3300.0f)),
    makePreset ("PADS & STRINGS", "Deep Space", 2, 0.20f, 0.68f, 0.35f, 0.45f, 0.72f,
                op (0.5f, 0.50f, 1800.0f, 3500.0f, 0.65f, 3800.0f),
                op (1.0f, 0.45f, 2000.0f, 3200.0f, 0.60f, 3500.0f),
                op (4.0f, 0.38f, 2200.0f, 3000.0f, 0.45f, 3200.0f),
                op (0.5f, 0.72f, 1900.0f, 3600.0f, 0.68f, 4000.0f)),

    // ---------------------------------------------------------------- Bank C
    makePreset ("BASS & LEAD", "Sub Punch", 4, 0.20f, 0.05f, 0.05f, 0.05f, 0.82f,
                op (1.0f, 0.34f, 3.0f, 140.0f, 0.20f, 120.0f),
                op (1.0f, 0.28f, 3.0f, 80.0f, 0.05f, 80.0f),
                op (2.0f, 0.24f, 3.0f, 70.0f, 0.00f, 70.0f),
                op (0.5f, 0.95f, 3.0f, 220.0f, 0.30f, 160.0f)),
    makePreset ("BASS & LEAD", "Growl Bass", 2, 0.46f, 0.06f, 0.05f, 0.08f, 0.80f,
                op (1.0f, 0.55f, 4.0f, 300.0f, 0.45f, 150.0f),
                op (1.0f, 0.70f, 4.0f, 250.0f, 0.35f, 140.0f),
                op (2.0f, 0.54f, 4.0f, 200.0f, 0.25f, 120.0f),
                op (1.0f, 0.90f, 4.0f, 350.0f, 0.50f, 180.0f)),
    makePreset ("BASS & LEAD", "Metal Edge", 5, 0.50f, 0.10f, 0.10f, 0.15f, 0.78f,
                op (1.0f, 0.45f, 3.0f, 250.0f, 0.30f, 150.0f),
                op (2.0f, 0.76f, 3.0f, 180.0f, 0.20f, 140.0f),
                op (1.0f, 0.50f, 3.0f, 350.0f, 0.35f, 180.0f),
                op (3.0f, 0.30f, 3.0f, 200.0f, 0.15f, 160.0f)),
    makePreset ("BASS & LEAD", "Fat Saw Bass", 6, 0.40f, 0.08f, 0.08f, 0.25f, 0.80f,
                op (1.0f, 0.55f, 4.0f, 400.0f, 0.50f, 180.0f),
                op (2.0f, 0.62f, 4.0f, 300.0f, 0.35f, 150.0f),
                op (1.0f, 0.42f, 4.0f, 420.0f, 0.45f, 180.0f),
                op (1.0f, 0.42f, 4.0f, 420.0f, 0.45f, 180.0f)),
    makePreset ("BASS & LEAD", "Leader Line", 0, 0.36f, 0.25f, 0.28f, 0.22f, 0.80f,
                op (2.0f, 0.54f, 12.0f, 350.0f, 0.35f, 280.0f),
                op (1.0f, 0.80f, 12.0f, 600.0f, 0.50f, 350.0f),
                op (3.0f, 0.38f, 10.0f, 250.0f, 0.20f, 220.0f),
                op (1.0f, 0.72f, 12.0f, 600.0f, 0.50f, 350.0f)),
    makePreset ("BASS & LEAD", "Whistle Lead", 4, 0.26f, 0.30f, 0.30f, 0.20f, 0.80f,
                op (1.0f, 0.25f, 20.0f, 400.0f, 0.50f, 300.0f),
                op (2.0f, 0.25f, 15.0f, 300.0f, 0.35f, 250.0f),
                op (3.0f, 0.15f, 15.0f, 250.0f, 0.25f, 200.0f),
                op (1.0f, 0.95f, 25.0f, 600.0f, 0.65f, 350.0f)),
    makePreset ("BASS & LEAD", "Resonant Sweep", 3, 0.46f, 0.22f, 0.22f, 0.25f, 0.78f,
                op (2.0f, 0.42f, 8.0f, 500.0f, 0.25f, 300.0f),
                op (1.0f, 0.55f, 8.0f, 600.0f, 0.30f, 320.0f),
                op (5.0f, 0.44f, 7.0f, 400.0f, 0.20f, 280.0f),
                op (1.0f, 0.85f, 9.0f, 900.0f, 0.45f, 400.0f)),
    makePreset ("BASS & LEAD", "Acid Wire", 5, 0.52f, 0.10f, 0.20f, 0.12f, 0.78f,
                op (1.0f, 0.38f, 3.0f, 220.0f, 0.20f, 120.0f),
                op (3.0f, 0.70f, 3.0f, 160.0f, 0.15f, 110.0f),
                op (1.0f, 0.48f, 3.0f, 300.0f, 0.25f, 160.0f),
                op (2.0f, 0.36f, 3.0f, 240.0f, 0.20f, 140.0f)),

    // ---------------------------------------------------------------- Bank D
    makePreset ("FX & PERCUSSION", "Laser Harp", 2, 0.42f, 0.42f, 0.42f, 0.35f, 0.75f,
                op (1.0f, 0.55f, 4.0f, 500.0f, 0.10f, 500.0f),
                op (4.0f, 0.54f, 4.0f, 260.0f, 0.00f, 260.0f),
                op (8.0f, 0.40f, 4.0f, 180.0f, 0.00f, 200.0f),
                op (2.0f, 0.42f, 4.0f, 700.0f, 0.20f, 650.0f)),
    makePreset ("FX & PERCUSSION", "Steel Drum", 4, 0.25f, 0.30f, 0.22f, 0.20f, 0.80f,
                op (1.0f, 0.55f, 3.0f, 160.0f, 0.05f, 180.0f),
                op (1.5f, 0.35f, 3.0f, 100.0f, 0.00f, 100.0f),
                op (3.5f, 0.30f, 3.0f, 80.0f, 0.00f, 90.0f),
                op (1.0f, 0.95f, 3.0f, 420.0f, 0.12f, 380.0f)),
    makePreset ("FX & PERCUSSION", "Robot Choir", 6, 0.42f, 0.45f, 0.30f, 0.50f, 0.74f,
                op (1.0f, 0.45f, 50.0f, 1200.0f, 0.55f, 900.0f),
                op (2.0f, 0.45f, 40.0f, 800.0f, 0.40f, 700.0f),
                op (1.0f, 0.32f, 60.0f, 1000.0f, 0.50f, 850.0f),
                op (3.0f, 0.26f, 55.0f, 900.0f, 0.45f, 800.0f)),
    makePreset ("FX & PERCUSSION", "Bell Forest", 3, 0.38f, 0.50f, 0.38f, 0.35f, 0.76f,
                op (4.0f, 0.45f, 4.0f, 300.0f, 0.05f, 400.0f),
                op (1.0f, 0.45f, 4.0f, 800.0f, 0.12f, 700.0f),
                op (7.0f, 0.35f, 4.0f, 200.0f, 0.00f, 300.0f),
                op (2.0f, 0.80f, 4.0f, 1400.0f, 0.18f, 1200.0f)),
    makePreset ("FX & PERCUSSION", "Clangor", 5, 0.50f, 0.38f, 0.30f, 0.32f, 0.74f,
                op (1.0f, 0.42f, 3.0f, 500.0f, 0.24f, 420.0f),
                op (5.0f, 0.68f, 3.0f, 800.0f, 0.30f, 500.0f),
                op (3.0f, 0.40f, 3.0f, 460.0f, 0.20f, 400.0f),
                op (7.0f, 0.30f, 3.0f, 380.0f, 0.18f, 360.0f)),
    makePreset ("FX & PERCUSSION", "Harmonic Rise", 2, 0.28f, 0.50f, 0.32f, 0.45f, 0.74f,
                op (1.0f, 0.55f, 50.0f, 900.0f, 0.40f, 800.0f),
                op (1.0f, 0.50f, 180.0f, 1200.0f, 0.50f, 900.0f),
                op (2.0f, 0.50f, 260.0f, 1200.0f, 0.45f, 850.0f),
                op (1.0f, 0.80f, 300.0f, 1500.0f, 0.55f, 900.0f)),
    makePreset ("FX & PERCUSSION", "Distant Thunder", 0, 0.34f, 0.66f, 0.42f, 0.40f, 0.72f,
                op (0.5f, 0.35f, 4.0f, 1200.0f, 0.20f, 1000.0f),
                op (0.5f, 0.72f, 5.0f, 1800.0f, 0.35f, 1400.0f),
                op (3.0f, 0.28f, 6.0f, 700.0f, 0.10f, 800.0f),
                op (1.0f, 0.62f, 5.0f, 2000.0f, 0.30f, 1500.0f)),
    makePreset ("FX & PERCUSSION", "Glass Rain", 1, 0.34f, 0.55f, 0.45f, 0.40f, 0.75f,
                op (2.0f, 0.50f, 4.0f, 350.0f, 0.05f, 400.0f),
                op (1.0f, 0.70f, 4.0f, 1000.0f, 0.18f, 900.0f),
                op (5.0f, 0.40f, 4.0f, 250.0f, 0.02f, 300.0f),
                op (2.0f, 0.68f, 4.0f, 1200.0f, 0.20f, 1100.0f))
} };
} // namespace

const std::array<Preset, numPrograms>& presets() noexcept
{
    return kPresets;
}

const std::array<AlgorithmInfo, numAlgorithms>& algorithms() noexcept
{
    return kAlgorithms;
}

juce::String bankLetter (int bank)
{
    return juce::String::charToString (static_cast<juce::juce_wchar> ('A' + juce::jlimit (0, numBanks - 1, bank)));
}

juce::String bankName (int bank)
{
    return presets()[static_cast<size_t> (programIndexFor (juce::jlimit (0, numBanks - 1, bank), 0))].bankName;
}

juce::String programLabel (int programIndex)
{
    const auto index = juce::jlimit (0, numPrograms - 1, programIndex);
    return bankLetter (bankForProgram (index)) + juce::String (slotForProgram (index) + 1);
}

juce::String programTitle (int programIndex)
{
    return presets()[static_cast<size_t> (juce::jlimit (0, numPrograms - 1, programIndex))].name;
}

juce::String programFullName (int programIndex)
{
    return programLabel (programIndex) + " " + programTitle (programIndex);
}

juce::String choiceName (int programIndex)
{
    return programLabel (programIndex) + "  " + programTitle (programIndex);
}

juce::String operatorRoleText (int role)
{
    const auto modulator = (role & roleModulator) != 0;
    const auto carrier = (role & roleCarrier) != 0;
    const auto feedback = (role & roleFeedback) != 0;

    if (modulator && feedback) return "MOD / FB";
    if (modulator) return "MODULATOR";
    if (carrier && feedback) return "CARRIER / FB";
    return "CARRIER";
}

int bankForProgram (int programIndex) noexcept
{
    return juce::jlimit (0, numBanks - 1, programIndex / programsPerBank);
}

int slotForProgram (int programIndex) noexcept
{
    const auto index = juce::jlimit (0, numPrograms - 1, programIndex);
    return index % programsPerBank;
}

int programIndexFor (int bank, int slot) noexcept
{
    return juce::jlimit (0, numBanks - 1, bank) * programsPerBank
           + juce::jlimit (0, programsPerBank - 1, slot);
}

float feedbackToAmy (float normalised) noexcept
{
    const auto value = juce::jlimit (0.0f, 1.0f, normalised);
    if (value <= 0.0005f)
        return 0.0f;
    return 0.0005f + 0.0995f * std::pow (value, 1.7f);
}

bool sameSound (const SoundSettings& a, const SoundSettings& b) noexcept
{
    const auto near = [] (float x, float y, float tolerance) { return std::abs (x - y) <= tolerance; };

    if (a.algorithm != b.algorithm
        || ! near (a.feedback, b.feedback, 0.002f)
        || ! near (a.reverb, b.reverb, 0.002f)
        || ! near (a.echo, b.echo, 0.002f)
        || ! near (a.chorus, b.chorus, 0.002f)
        || ! near (a.master, b.master, 0.002f))
        return false;

    for (size_t i = 0; i < a.ops.size(); ++i)
    {
        const auto& x = a.ops[i];
        const auto& y = b.ops[i];
        if (! near (x.ratio, y.ratio, 0.003f * std::max (1.0f, y.ratio))
            || ! near (x.level, y.level, 0.002f)
            || ! near (x.attackMs, y.attackMs, std::max (0.05f, 0.001f * y.attackMs))
            || ! near (x.decayMs, y.decayMs, std::max (0.05f, 0.001f * y.decayMs))
            || ! near (x.sustain, y.sustain, 0.002f)
            || ! near (x.releaseMs, y.releaseMs, std::max (0.05f, 0.001f * y.releaseMs)))
            return false;
    }

    return true;
}
} // namespace ledigit
