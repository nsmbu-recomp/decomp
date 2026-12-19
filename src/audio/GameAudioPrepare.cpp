#include <audio/GameAudio.h>

namespace {

constexpr u32 kGameAudioInstanceEa = 0x101C63E0u;
constexpr u32 kFlagMask0EOff = 0x0Eu;
constexpr u32 kFlagMask10Off = 0x10u;
constexpr u32 kFlagMask12Off = 0x12u;

}  // namespace

// Address: 0x0202B098
void sub_0202B098()
{
    const u32 audio_ea = static_cast<u32>(decomp::be32(kGameAudioInstanceEa));
    if (audio_ea == 0u)
        return;

    decomp::be16(audio_ea + kFlagMask0EOff) = 0u;
    decomp::be16(audio_ea + kFlagMask12Off) = 0u;
    decomp::be16(audio_ea + kFlagMask10Off) = 0u;
}
