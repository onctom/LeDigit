#pragma once

#include <array>

#include <juce_core/juce_core.h>

namespace ledigit
{
constexpr int numOperators = 4;
constexpr int numBanks = 4;
constexpr int programsPerBank = 8;
constexpr int numPrograms = numBanks * programsPerBank;
constexpr int numAlgorithms = 8;

/** Per-operator parameters stored in the preset bank and mirrored by the editor. */
struct OperatorSettings
{
    float ratio = 1.0f;
    float level = 0.5f;
    float attackMs = 10.0f;
    float decayMs = 500.0f;
    float sustain = 0.4f;
    float releaseMs = 500.0f;
};

/** A complete sound description, including the program slot it was loaded from. */
struct SoundSettings
{
    int program = 0;
    int algorithm = 0;
    float feedback = 0.0f;
    float reverb = 0.0f;
    float echo = 0.0f;
    float chorus = 0.0f;
    float master = 0.75f;
    std::array<OperatorSettings, numOperators> ops {};
};

struct Preset
{
    const char* bankName;
    const char* name;
    SoundSettings sound;
};

/** Role bits used by the interface to label an operator for the selected algorithm. */
enum OperatorRole : int
{
    roleModulator = 1,
    roleCarrier = 2,
    roleFeedback = 4
};

struct AlgorithmInfo
{
    int amyAlgorithm;
    const char* source; // AMY algo_source mapping for oscillator slots 0..5
    const char* name;
    const char* formula;
    const char* description;
    std::array<int, numOperators> roles;
};

const std::array<Preset, numPrograms>& presets() noexcept;
const std::array<AlgorithmInfo, numAlgorithms>& algorithms() noexcept;

juce::String bankLetter (int bank);
juce::String bankName (int bank);
juce::String programLabel (int programIndex);
juce::String programTitle (int programIndex);
juce::String programFullName (int programIndex);
juce::String choiceName (int programIndex);
juce::String operatorRoleText (int role);

int bankForProgram (int programIndex) noexcept;
int slotForProgram (int programIndex) noexcept;
int programIndexFor (int bank, int slot) noexcept;

/** Maps the normalised 0..1 feedback control to AMY's feedback coefficient. */
float feedbackToAmy (float normalised) noexcept;

/** True when two settings describe the same sound, ignoring the program number. */
bool sameSound (const SoundSettings& a, const SoundSettings& b) noexcept;
} // namespace ledigit
