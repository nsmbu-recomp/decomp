#include <game/FieldGame.h>

// Address: 0x024BAD4C
void FieldGameData::clearCheckPoint()
{
    u8* const check_point = reinterpret_cast<u8*>(mCheckPoint);

    mCheckPoint[2] = 0;
    check_point[5] = 0;
    mCheckPoint[0] = static_cast<u32>(-1);
    check_point[7] = 0;
    check_point[4] = 0;
    check_point[6] = 0;

    for (s32 index = 0; index < 2; ++index)
        check_point[0xC + index] = static_cast<u8>(-1);

    for (s32 index = 0; index < 2; ++index)
        check_point[0xE + index] = 0;

    for (s32 index = 0; index < 3; ++index)
        check_point[0x10 + index] = static_cast<u8>(-1);
}

// Address: 0x024BADCC
s32 FieldGameData::getCheckPointIndexIfMatches(s32 world_no, s32 course_no) const
{
    const u8* check_point = reinterpret_cast<const u8*>(mCheckPoint);
    if (static_cast<u32>(world_no) != static_cast<u32>(check_point[4]))
        return -1;
    if (static_cast<u32>(course_no) != static_cast<u32>(check_point[5]))
        return -1;
    return static_cast<s32>(mCheckPoint[0]);
}

namespace {

constexpr uintptr_t kCourseInfoInstance = 0x101D18ECu;

inline u32 guest_ea(const void* ptr)
{
    return static_cast<u32>(reinterpret_cast<uintptr_t>(ptr));
}

inline u8 g_ld8(u32 ea)
{
    return *reinterpret_cast<u8*>(static_cast<uintptr_t>(ea));
}

inline void g_st8(u32 ea, u8 value)
{
    *reinterpret_cast<u8*>(static_cast<uintptr_t>(ea)) = value;
}

inline void g_st32(u32 ea, u32 value)
{
    decomp::be32(ea) = value;
}

void clear_banner_bytes(u32 banner_ea)
{
    g_st8(banner_ea + 0, static_cast<u8>(-1));
    g_st8(banner_ea + 1, static_cast<u8>(-1));
    g_st8(banner_ea + 2, static_cast<u8>(-1));
}

void copy_banner_into_checkpoint(u32 checkpoint_banner_ea, u32 banner_ea)
{
    s32 index = 0;
    while (true)
    {
        const u8 value = g_ld8(banner_ea + static_cast<u32>(index));
        if (static_cast<u32>(index) >= 3u)
        {
            index += 1;
            if (index == 3)
            {
                g_st8(checkpoint_banner_ea, value);
                return;
            }
            if (index >= 3)
                return;
            continue;
        }
        g_st8(checkpoint_banner_ea + static_cast<u32>(index), value);
        index += 1;
        if (index == 3)
            return;
        if (index >= 3)
        {
            g_st8(checkpoint_banner_ea, value);
            return;
        }
    }
}

void copy_checkpoint_banner(u32 banner_ea, u32 checkpoint_banner_ea)
{
    s32 index = 0;
    while (true)
    {
        const u8 value = g_ld8(checkpoint_banner_ea + static_cast<u32>(index));
        if (static_cast<u32>(index) >= 3u)
        {
            index += 1;
            if (index == 3)
            {
                g_st8(banner_ea, value);
                return;
            }
            if (index >= 3)
                return;
            continue;
        }
        g_st8(banner_ea + static_cast<u32>(index), value);
        index += 1;
        if (index == 3)
            return;
        if (index >= 3)
        {
            g_st8(banner_ea, value);
            return;
        }
    }
}

void write_map_entry_fill_block(u32 block_ea)
{
    s32 index = 0;
    s32 remaining = 5;
    while (remaining > 0)
    {
        if (static_cast<u32>(index) >= 5u)
            g_st32(block_ea, 0xEu);
        else
            g_st32(block_ea + static_cast<u32>(index * 4), 0xEu);
        index += 1;
        remaining -= 1;
    }
}

}  // namespace

// Address: 0x024BADF4
void FieldGameData::setCheckPoint(s32 index, u8 entry_c, u8 entry_e, u32 word_at_8, u8 world, u8 course,
                                  u8 file, u32 goto_no, const u8* banner)
{
    (void)goto_no;
    (void)banner;

    const u32 self_ea = guest_ea(this);
    const u32 sp = decomp::guest_gpr(1);
    const u8 goto_byte = g_ld8(sp + 0xBu);
    const u32 banner_ea = static_cast<u32>(decomp::be32(sp + 0xCu));

    g_st32(self_ea, static_cast<u32>(index));

    u32 slot_c_ea = self_ea + 0xCu;
    u32 slot_e_ea = self_ea + 0xEu;
    if (static_cast<u32>(index) < 2u)
    {
        slot_c_ea += static_cast<u32>(index);
        slot_e_ea += static_cast<u32>(index);
    }
    g_st8(slot_c_ea, entry_c);
    g_st8(slot_e_ea, entry_e);

    g_st8(self_ea + 6u, file);
    g_st32(self_ea + 8u, word_at_8);
    g_st8(self_ea + 5u, course);
    g_st8(self_ea + 4u, world);
    g_st8(self_ea + 7u, goto_byte);

    copy_banner_into_checkpoint(self_ea + 0x10u, banner_ea);
}

// Address: 0x024C1DF0
s32 FieldGameData::sub_024C1DF0(u32 character)
{
    const u32 players_ea = guest_ea(this) + 0x14u;
    s32 index = 0;
    u32 cursor_ea = players_ea;
    for (;;)
    {
        u32 entry_ea;
        if (static_cast<u32>(index) >= 4u)
            entry_ea = players_ea;
        else
            entry_ea = cursor_ea;

        if (static_cast<u32>(decomp::be32(entry_ea + 0xCu)) == character)
            return index;

        index += 1;
        if (index == 4)
            return -1;
        cursor_ea += 0x48u;
        if (index < 4)
            continue;
        return -1;
    }
}

// Address: 0x024C1E8C
void FieldGameData::sub_024C1E8C(s32 dest_index, s32 src_index)
{
    const u32 players_ea = guest_ea(this) + 0x14u;

    u32 dest_ea;
    if (static_cast<u32>(dest_index) >= 4u)
        dest_ea = players_ea;
    else
        dest_ea = players_ea + static_cast<u32>(dest_index) * 0x48u;

    u32 src_ea = players_ea;
    if (static_cast<u32>(src_index) < 4u)
        src_ea = players_ea + static_cast<u32>(src_index) * 0x48u;

    u8 temp[0x48];

    for (u32 offset = 0; offset < 0x48u; ++offset)
        temp[offset] = g_ld8(dest_ea + offset);

    for (u32 offset = 0; offset < 0x48u; ++offset)
        g_st8(dest_ea + offset, g_ld8(src_ea + offset));

    for (u32 offset = 0; offset < 0x48u; ++offset)
        g_st8(src_ea + offset, temp[offset]);
}

// Address: 0x024C1F50
void FieldGameData::sub_024C1F50(void* record_character_words)
{
    u32 record_cursor_ea =
        static_cast<u32>(reinterpret_cast<uintptr_t>(record_character_words)) - 4u;

    for (s32 slot_index = 0; slot_index < 4; ++slot_index)
    {
        record_cursor_ea += 4u;
        const u32 character = static_cast<u32>(decomp::be32(record_cursor_ea));
        const s32 found_slot = decomp::call<s32>(0x024C1DF0u, this, character);
        decomp::call<void>(0x024C1E8Cu, this, slot_index, found_slot);
    }
}

// Address: 0x024C1FC4
void FieldGameData::sub_024C1FC4(u8 record_10, u8 record_11, u8 record_12, u8 record_13)
{
    const u32 entry_sp = decomp::guest_gpr(1);
    const u32 record_ea = entry_sp - 0x18u;

    decomp::be32(record_ea + 0x00u) = static_cast<u32>(record_10);
    decomp::be32(record_ea + 0x04u) = static_cast<u32>(record_11);
    decomp::be32(record_ea + 0x08u) = static_cast<u32>(record_12);
    decomp::be32(record_ea + 0x0Cu) = static_cast<u32>(record_13);

    decomp::call<void>(0x024C1F50u, this, reinterpret_cast<void*>(static_cast<uintptr_t>(record_ea)));
}

// Address: 0x024C203C
void FieldGameData::setCoinNum(s32 num)
{
    decomp::be32(guest_ea(this) + 0x134u) = static_cast<u32>(num);
}

// Address: 0x024C2044
void FieldGameData::clearAllPlayerCoinNums()
{
    const u32 players_ea = guest_ea(this) + 0x14u;
    u32 slot = 0;
    for (;;)
    {
        const u32 entry_ea = players_ea + slot * 0x48u;
        slot++;
        g_st32(entry_ea + 0x30u, 0);
        if (slot >= 4u)
            return;
    }
}

// Address: 0x024C2230
void FieldGameData::sub_024C2230(u32 mode_unused)
{
    (void)mode_unused;

    const u32 self_ea = guest_ea(this);

    decomp::call<void>(0x024C203Cu, this, 0u);
    g_st32(self_ea + 0x138, 0);
    decomp::call<void>(0x024C2044u, this);

    const u32 course_info_ea = static_cast<u32>(decomp::be32(kCourseInfoInstance));
    void* const course_info = reinterpret_cast<void*>(static_cast<uintptr_t>(course_info_ea));

    const u32 banner_ea = self_ea + 0x13D;
    const u32 word_block_ea = self_ea + 0x144;
    const FieldGameMode::Mode game_mode =
        static_cast<FieldGameMode::Mode>(static_cast<u32>(decomp::be32(self_ea + 0x15C)));

    if (game_mode == FieldGameMode::cCoinBattle || game_mode == FieldGameMode::cCoinEdit)
    {
        decomp::call<void>(0x024BAD4Cu, this);
        clear_banner_bytes(banner_ea);
        decomp::call<void>(0x024D296Cu, course_info, 0u);
        decomp::call<void>(0x024D2984u, course_info, 0xFFu);
        decomp::call<void>(0x024D299Cu, course_info, 1u);
    }
    else if (game_mode == FieldGameMode::cChallenge)
    {
        decomp::call<void>(0x024BAD4Cu, this);
        clear_banner_bytes(banner_ea);
    }
    else
    {
        bool resume_checkpoint = false;
        if (static_cast<s32>(decomp::be32(self_ea)) != -1)
        {
            const s32 match = getCheckPointIndexIfMatches(static_cast<s32>(g_ld8(course_info_ea + 0x1C)),
                                                           static_cast<s32>(g_ld8(course_info_ea + 0x1D)));
            if (match != -1)
            {
                copy_checkpoint_banner(banner_ea, self_ea + 0x10);
                decomp::call<void>(0x024D296Cu, course_info, static_cast<u32>(g_ld8(self_ea + 6)));
                decomp::call<void>(0x024D2984u, course_info, static_cast<u32>(g_ld8(self_ea + 7)));
                decomp::call<void>(0x024D299Cu, course_info, 2u);
                resume_checkpoint = true;
            }
        }
        if (!resume_checkpoint)
        {
            decomp::call<void>(0x024BAD4Cu, this);
            clear_banner_bytes(banner_ea);
            decomp::call<void>(0x024D296Cu, course_info, 0u);
            decomp::call<void>(0x024D2984u, course_info, 0xFFu);
            decomp::call<void>(0x024D299Cu, course_info, 1u);
        }
    }

    write_map_entry_fill_block(word_block_ea);
    g_st8(self_ea + 0x1A4, 0);
    g_st32(self_ea + 0x164, 0xEu);
}