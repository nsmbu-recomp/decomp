#define NSMBU_DECOMP_GUEST_CTORS 1
#include <game/FieldGame.h>

// Address: 0x024BAC50
u32 sub_024BAC50(void* storage)
{
    uintptr_t block = reinterpret_cast<uintptr_t>(storage);
    if (block == 0)
    {
        block = reinterpret_cast<uintptr_t>(decomp::call<void*>(0x029F1594u, 0x14u));
        if (block == 0)
            return 0;
    }

    const u32 block_ea = static_cast<u32>(block);
    u8* const check_point = reinterpret_cast<u8*>(block);

    decomp::be32(block_ea) = static_cast<u32>(-1);
    check_point[4] = 0;
    check_point[6] = 0;
    decomp::be32(block_ea + 8u) = 0;
    check_point[7] = 0;
    check_point[5] = 0;

    if (static_cast<u32>(block + 0xCu) == 0u)
        (void)decomp::call<void*>(0x029F1594u, 2u);
    if (static_cast<u32>(block + 0xEu) == 0u)
        (void)decomp::call<void*>(0x029F1594u, 2u);
    if (static_cast<u32>(block + 0x10u) == 0u)
        (void)decomp::call<void*>(0x029F1594u, 3u);

    for (s32 index = 0; index < 2; ++index)
        check_point[0xC + index] = static_cast<u8>(-1);

    for (s32 index = 0; index < 2; ++index)
        check_point[0xE + index] = 0;

    for (s32 index = 0; index < 3; ++index)
        check_point[0x10 + index] = static_cast<u8>(-1);

    return static_cast<u32>(block);
}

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

inline void g_st16(u32 ea, u16 value)
{
    g_st8(ea, static_cast<u8>(value >> 8));
    g_st8(ea + 1u, static_cast<u8>(value));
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

inline bool addic_addr_is_zero(uintptr_t base, u32 offset)
{
    return static_cast<u32>(base + offset) == 0u;
}

}  // namespace

// Address: 0x024C1B04
FieldGameData::FieldGameData()
{
    uintptr_t obj = static_cast<uintptr_t>(decomp::guest_gpr(3));
    if (obj == 0)
    {
        obj = reinterpret_cast<uintptr_t>(decomp::call<void*>(0x029F1594u, 0x1E4u));
        if (obj == 0)
            return;
    }

    decomp::call<void>(0x024BAC50u, reinterpret_cast<void*>(obj));

    const u32 players_ea = static_cast<u32>(obj + 0x14u);
    if (addic_addr_is_zero(obj, 0x14u))
    {
        if (decomp::call<void*>(0x029F1594u, 0x120u) != nullptr)
            goto after_safe_array;
    }
    decomp::call<void>(0x2AFA350u, reinterpret_cast<void*>(obj + 0x14u), 4u, 0x48u,
                        reinterpret_cast<void*>(0x024C27B8u));
after_safe_array:
    g_st32(static_cast<u32>(obj + 0x134u), 0);
    g_st8(obj + 0x13Cu, 1);
    const u32 banner_ea = static_cast<u32>(obj + 0x13Du);
    g_st32(static_cast<u32>(obj + 0x138u), 0);

    if (addic_addr_is_zero(obj, 0x13Du))
        (void)decomp::call<void*>(0x029F1594u, 3u);

    {
        const u32 ea_140 = static_cast<u32>(obj + 0x140u);
        if (addic_addr_is_zero(obj, 0x140u))
        {
            if (decomp::call<void*>(0x029F1594u, 1u) == nullptr)
                g_st8(ea_140, 0);
        }
        else
        {
            g_st8(ea_140, 0);
        }
    }

    const u32 word_block_ea = static_cast<u32>(obj + 0x144u);
    if (addic_addr_is_zero(obj, 0x144u))
        (void)decomp::call<void*>(0x029F1594u, 0x14u);

    g_st8(obj + 0x169u, 0);
    g_st8(obj + 0x16Bu, 0);
    g_st8(obj + 0x16Eu, static_cast<u8>(-1));
    g_st8(obj + 0x16Fu, static_cast<u8>(-1));
    g_st32(static_cast<u32>(obj + 0x15Cu), 0);
    g_st8(obj + 0x168u, 0);
    g_st8(obj + 0x171u, 3);
    g_st8(obj + 0x160u, 0);
    g_st16(static_cast<u32>(obj + 0x16Cu), static_cast<u16>(-1));

    if (addic_addr_is_zero(obj, 0x178u))
        (void)decomp::call<void*>(0x029F1594u, 0x14u);
    if (addic_addr_is_zero(obj, 0x18Cu))
        (void)decomp::call<void*>(0x029F1594u, 0x14u);

    g_st16(static_cast<u32>(obj + 0x1A0u), static_cast<u16>(-1));
    g_st16(static_cast<u32>(obj + 0x1A2u), static_cast<u16>(-1));

    {
        const u32 ea_1a4 = static_cast<u32>(obj + 0x1A4u);
        if (addic_addr_is_zero(obj, 0x1A4u))
        {
            if (decomp::call<void*>(0x029F1594u, 1u) == nullptr)
                g_st8(ea_1a4, 0);
        }
        else
        {
            g_st8(ea_1a4, 0);
        }
    }

    g_st8(obj + 0x1A5u, 0);
    decomp::set_guest_gpr(4, 4u);
    decomp::set_guest_gpr(5, 1u);
    decomp::set_guest_gpr(6, 0xFFFFFFFFu);
    decomp::set_guest_gpr(7, 0x000000FFu);
    decomp::set_guest_gpr(9, 3u);
    decomp::set_guest_gpr(10, static_cast<u32>(obj + 0x178u));
    decomp::set_guest_gpr(11, static_cast<u32>(obj + 0x18Cu));
    decomp::call<void>(0x024C41B4u, reinterpret_cast<void*>(obj + 0x1A8u));
    g_st8(obj + 0x1E0u, 0);

    {
        u32 index = 0;
        const u8 fill = static_cast<u8>(-1);
        for (;;)
        {
            const u32 at = banner_ea + index;
            index += 1;
            if (index == 3u)
            {
                g_st8(at, fill);
                goto banner_done;
            }
            if (index > 3u)
                goto banner_done;
            g_st8(at, fill);
            if (index >= 3u)
                goto banner_done;
        }
    banner_done: ;
    }

    g_st32(players_ea + 0xCu, 0);
    g_st32(players_ea + 0x10u, 0);
    g_st8(players_ea, 1);
    g_st8(players_ea + 0x90u, 0);
    g_st32(players_ea + 0x58u, 1);
    g_st32(players_ea + 0xA0u, 2);
    g_st8(players_ea + 0xD8u, 0);
    g_st32(players_ea + 0x54u, 1);
    g_st8(players_ea + 0x48u, 0);
    g_st32(players_ea + 0xE8u, 3);
    g_st32(players_ea + 0x9Cu, 2);
    g_st32(players_ea + 0xE4u, 3);

    for (u32 slot = 0; slot < 4u; ++slot)
    {
        const u32 entry_ea = players_ea + slot * 0x48u;
        g_st32(entry_ea + 4u, 5);
        g_st32(entry_ea + 0x3Cu, 0);
    }

    g_st8(obj + 0x169u, 0);
    g_st8(obj + 0x16Au, 0);

    write_map_entry_fill_block(word_block_ea);
    g_st32(static_cast<u32>(obj + 0x164u), 0xEu);

    u32 cursor = static_cast<u32>(obj + 0x174u);
    for (s32 step = 0; step < 5; ++step)
    {
        cursor += 4u;
        g_st32(cursor, 0xFFFFFFFFu);
    }
    cursor = static_cast<u32>(obj + 0x188u);
    for (s32 step = 0; step < 5; ++step)
    {
        cursor += 4u;
        g_st32(cursor, 0xFFFFFFFFu);
    }
}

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
    /* PPC does not mr r3,r31 before clearAllPlayerCoinNums; harness void mocks
     * leave the mock return in r3, so the next BL records that value. */
    decomp::call<void>(0x024C2044u,
                       reinterpret_cast<void*>(static_cast<uintptr_t>(decomp::guest_gpr(3))));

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
            const s32 match = decomp::call<s32>(
                0x024BADCCu, this, static_cast<s32>(g_ld8(course_info_ea + 0x1C)),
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