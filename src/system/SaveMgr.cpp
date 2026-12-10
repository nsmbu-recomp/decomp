#include <system/SaveMgr.h>

#include <game/FieldGameMode.h>

namespace {

constexpr uintptr_t kCourseInfoInstance = 0x101D18ECu;
constexpr uintptr_t kFieldGameInstance  = 0x101D1604u;
constexpr uintptr_t kSaveApplyFlagPtr   = 0x101E7D9Cu;
constexpr uintptr_t kDefaultCharTable   = 0x10170BA8u;
constexpr uintptr_t kFieldGameDataSize  = 0x1E4u;
constexpr u32         kMaxPlaySeconds   = 0x3B9AC9FFu;

uintptr_t field_game_data()
{
    return static_cast<uintptr_t>(decomp::be32(kFieldGameInstance)) + 0x10u;
}

u8 guest_load8(uintptr_t ea)
{
    return *reinterpret_cast<const u8*>(ea);
}

bool save_apply_gate_is_clear()
{
    const u32 holder = decomp::be32(kSaveApplyFlagPtr);
    if (holder == 0)
        return true;
    return guest_load8(static_cast<uintptr_t>(holder) + 0x11u) == 0;
}

u8* save_record(const SaveData* savedata, u8 file)
{
    const uintptr_t base = reinterpret_cast<uintptr_t>(savedata);
    const u32       offs = static_cast<u32>(file) * 0x204u;
    uintptr_t       backup_flag = base + offs + 0xC28u;
    if (guest_load8(backup_flag) != 0)
        return reinterpret_cast<u8*>(backup_flag);
    return reinterpret_cast<u8*>(base + 0x10u + offs);
}

void copy_player_table_from_record(uintptr_t players_base, uintptr_t record)
{
    uintptr_t lives_src = record + 0x0Cu;
    uintptr_t mode_src  = record + 0x14u;
    uintptr_t extra_src = record + 0x18u;

    u32       player_index = 0;
    uintptr_t player_ptr   = players_base;

    for (;;)
    {
        uintptr_t entry = player_index >= 4 ? players_base : player_ptr;

        u8 life = guest_load8(lives_src + player_index);
        if (life > 0x63)
            life = 0x63;
        decomp::be32(entry + 0x04u) = life;

        const u8 mode_byte = guest_load8(mode_src + player_index);
        decomp::be32(entry + 0x08u) = static_cast<u32>(mode_byte & 0x7Fu);
        *reinterpret_cast<u8*>(entry + 0x1Eu) = static_cast<u8>((mode_byte >> 7) & 1u);

        decomp::be32(entry + 0x3Cu) = guest_load8(extra_src + player_index);

        player_index++;
        player_ptr += 0x48u;
        if (player_index >= 4)
            break;
    }
}

void copy_default_character_ids(uintptr_t players_base)
{
    uintptr_t table = kDefaultCharTable;
    u32       slot  = 0;

    for (;;)
    {
        const u32 player_offs = slot * 0x48u;
        const u32 table_offs  = slot << 2;
        slot++;
        decomp::be32(players_base + player_offs + 0x0Cu) = decomp::be32(table + table_offs);
        if (slot >= 4)
            break;

        uintptr_t table_ptr = table + (static_cast<u32>(slot) << 2);
        for (;;)
        {
            if (slot < 4)
                break;
            decomp::be32(players_base + 0x0Cu) = decomp::be32(table_ptr);
            slot++;
            table_ptr += 4u;
            if (slot >= 4)
                break;
        }
    }
}

void apply_record_setup_bytes(uintptr_t game_data, uintptr_t record)
{
    decomp::call<void>(0x024C1FC4u, reinterpret_cast<void*>(game_data), guest_load8(record + 0x10u),
                        guest_load8(record + 0x11u), guest_load8(record + 0x12u), guest_load8(record + 0x13u));
}

void store_play_seconds(uintptr_t game_data, uintptr_t record)
{
    s32 play_seconds = static_cast<s32>(decomp::be32(record + 0x30u));
    if (play_seconds < 0)
    {
        play_seconds = 0;
        decomp::be32(game_data + 0x138u) = static_cast<u32>(play_seconds);
        decomp::call<void>(0x029CF590u, reinterpret_cast<void*>(record));
        return;
    }

    if (static_cast<u32>(play_seconds) > kMaxPlaySeconds)
        play_seconds = static_cast<s32>(kMaxPlaySeconds);

    decomp::be32(game_data + 0x138u) = static_cast<u32>(play_seconds);
    decomp::call<void>(0x029CF590u, reinterpret_cast<void*>(record));
}

}  // namespace

// Address: 0x029D7648
void SaveMgr::applySaveFile(u8 file)
{
    const uintptr_t savedata =
        static_cast<uintptr_t>(decomp::be32(reinterpret_cast<uintptr_t>(this) + 0x24u));
    const uintptr_t record = reinterpret_cast<uintptr_t>(save_record(reinterpret_cast<const SaveData*>(savedata), file));

    decomp::call<void>(0x024D2904u, reinterpret_cast<void*>(static_cast<uintptr_t>(decomp::be32(kCourseInfoInstance))));

    const uintptr_t game_data    = field_game_data();
    const uintptr_t players_base = game_data + 0x14u;
    const uintptr_t sp           = decomp::guest_gpr(1);

    if (guest_load8(record) == 0)
    {
        void* const stack_copy = reinterpret_cast<void*>(sp + 0x1ECu);
        decomp::call<void>(0x024C1B04u, stack_copy);
        decomp::call<void>(0x2B07410u, reinterpret_cast<void*>(game_data), stack_copy, kFieldGameDataSize, 0u);

        if (!save_apply_gate_is_clear())
            decomp::call<void>(0x029D7200u, this, reinterpret_cast<void*>(game_data));

        decomp::call<void>(0x024C2230u, reinterpret_cast<void*>(game_data), static_cast<u32>(FieldGameMode::cBoostRush));
        decomp::call<void>(0x029CF2D0u);
        return;
    }

    decomp::call<void>(0x029D727Cu, this, reinterpret_cast<void*>(record));

    void* const stack_copy = reinterpret_cast<void*>(sp + 0x08u);
    decomp::call<void>(0x024C1B04u, stack_copy);
    decomp::call<void>(0x2B07410u, reinterpret_cast<void*>(game_data), stack_copy, kFieldGameDataSize, 0u);
    decomp::call<void>(0x024C2230u, reinterpret_cast<void*>(game_data), static_cast<u32>(guest_load8(record + 1)));

    if (!save_apply_gate_is_clear())
    {
        decomp::call<void>(0x029D7200u, this, reinterpret_cast<void*>(game_data));
        apply_record_setup_bytes(game_data, record);
        copy_player_table_from_record(players_base, record);
    }
    else
    {
        copy_default_character_ids(players_base);
        apply_record_setup_bytes(game_data, record);
        copy_player_table_from_record(players_base, record);
    }

    decomp::be32(game_data + 0x164u) = guest_load8(record + 0x4Eu);

    decomp::call<void>(0x024C203Cu, reinterpret_cast<void*>(game_data), static_cast<u32>(guest_load8(record + 2)));

    store_play_seconds(game_data, record);
}