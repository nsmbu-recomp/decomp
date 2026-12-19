#include <game/AreaTask.h>

#include <system/MainGame.h>

namespace {

constexpr u32 kMainGameInstanceEa = 0x101E7D7Cu;
constexpr u32 kCourseOutRequestOff = 0x730u;
constexpr u32 kCourseOutRequestDown = 2u;
constexpr u32 kCourseOutRequestNormal = 3u;

inline u32 guest_word(u32 ea)
{
    return decomp::be32(ea);
}

inline void guest_word(u32 ea, u32 value)
{
    decomp::be32(ea) = value;
}

}  // namespace

// Marks a normal course clear: MainGame exit type Beaten, beaten type Normal, and AreaTask request kind 3.
// Address: 0x024B77DC
void AreaTask::requestCourseOut_Normal()
{
    u32 main_game_ea = guest_word(kMainGameInstanceEa);
    guest_word(main_game_ea + 0x20u, static_cast<u32>(cCourseExitType_Beaten));

    main_game_ea = guest_word(kMainGameInstanceEa);
    guest_word(main_game_ea + 0x24u, static_cast<u32>(cCourseBeatenType_Normal));

    const u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(this));
    guest_word(self_ea + kCourseOutRequestOff, kCourseOutRequestNormal);
}

// Marks a death course-out: MainGame exit type Dead, and AreaTask request kind 2.
// Address: 0x024B7808
void AreaTask::requestCourseOut_Down()
{
    const u32 main_game_ea = guest_word(kMainGameInstanceEa);
    guest_word(main_game_ea + 0x20u, static_cast<u32>(cCourseExitType_Dead));

    const u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(this));
    guest_word(self_ea + kCourseOutRequestOff, kCourseOutRequestDown);
}

// Marks a secret-exit course clear: MainGame exit type Beaten, beaten type Secret, and AreaTask request kind 3.
// Address: 0x024B8158
void AreaTask::requestCourseOut_Secret()
{
    u32 main_game_ea = guest_word(kMainGameInstanceEa);
    guest_word(main_game_ea + 0x20u, static_cast<u32>(cCourseExitType_Beaten));

    main_game_ea = guest_word(kMainGameInstanceEa);
    guest_word(main_game_ea + 0x24u, static_cast<u32>(cCourseBeatenType_Secret));

    const u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(this));
    guest_word(self_ea + kCourseOutRequestOff, kCourseOutRequestNormal);
}

// Marks a treasure-chest course clear: MainGame exit type Beaten, beaten type TreasureChest, and AreaTask request kind 3.
// Address: 0x024B8184
void AreaTask::requestCourseOut_TreasureChest()
{
    u32 main_game_ea = guest_word(kMainGameInstanceEa);
    guest_word(main_game_ea + 0x20u, static_cast<u32>(cCourseExitType_Beaten));

    main_game_ea = guest_word(kMainGameInstanceEa);
    guest_word(main_game_ea + 0x24u, static_cast<u32>(cCourseBeatenType_TreasureChest));

    const u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(this));
    guest_word(self_ea + kCourseOutRequestOff, kCourseOutRequestNormal);
}

// Marks a failed treasure-chest course clear: MainGame exit type Beaten, beaten type TreasureChestFail, and AreaTask request kind 3.
// Address: 0x024B81AC
void AreaTask::requestCourseOut_TreasureChestFail()
{
    u32 main_game_ea = guest_word(kMainGameInstanceEa);
    guest_word(main_game_ea + 0x20u, static_cast<u32>(cCourseExitType_Beaten));

    main_game_ea = guest_word(kMainGameInstanceEa);
    guest_word(main_game_ea + 0x24u, static_cast<u32>(cCourseBeatenType_TreasureChestFail));

    const u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(this));
    guest_word(self_ea + kCourseOutRequestOff, kCourseOutRequestNormal);
}

// Marks a subject-course clear: MainGame exit type Beaten, beaten type Normal, and AreaTask request kind 2.
// Address: 0x024B81D4
void AreaTask::requestCourseOut_Subject()
{
    u32 main_game_ea = guest_word(kMainGameInstanceEa);
    guest_word(main_game_ea + 0x20u, static_cast<u32>(cCourseExitType_Beaten));

    main_game_ea = guest_word(kMainGameInstanceEa);
    guest_word(main_game_ea + 0x24u, static_cast<u32>(cCourseBeatenType_Normal));

    const u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(this));
    guest_word(self_ea + kCourseOutRequestOff, kCourseOutRequestDown);
}
