#include <system/SaveMgr.h>

#include <game/FieldGameMode.h>

namespace {

constexpr uintptr_t kCourseInfoInstance = 0x101D18ECu;
constexpr uintptr_t kFieldGameInstance  = 0x101D1604u;
constexpr uintptr_t kSaveApplyFlagPtr   = 0x101E7D9Cu;
constexpr uintptr_t kDefaultCharTable        = 0x10170BA8u;
constexpr uintptr_t kDefaultPlayerCharTable  = 0x1018ACD8u;
constexpr uintptr_t kDefaultPlayerColorTable = 0x1018ACE8u;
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

namespace {

u8 clamp_max_u8(u8 value, u8 max_value)
{
    return value > max_value ? max_value : value;
}

s8 clamp_max_s8(s8 value, s8 max_value)
{
    return value > max_value ? max_value : value;
}

void sanitize_record_player_setup_bytes(uintptr_t record)
{
    s8 byte49 = static_cast<s8>(guest_load8(record + 0x49u));
    s8 byte4a = static_cast<s8>(guest_load8(record + 0x4au));
    u8 byte4b = guest_load8(record + 0x4bu);

    if (byte49 >= -1)
    {
        byte49 = clamp_max_s8(byte49, 6);
        *reinterpret_cast<u8*>(record + 0x49u) = static_cast<u8>(byte49);

        if (byte4a >= -1)
        {
            byte4a = clamp_max_s8(byte4a, 6);
            *reinterpret_cast<u8*>(record + 0x4au) = static_cast<u8>(byte4a);
        }
        else
        {
            *reinterpret_cast<u8*>(record + 0x4au) = static_cast<u8>(-1);
        }
    }
    else
    {
        *reinterpret_cast<u8*>(record + 0x49u) = static_cast<u8>(-1);

        if (byte4a >= -1)
        {
            byte4a = clamp_max_s8(byte4a, 6);
            *reinterpret_cast<u8*>(record + 0x4au) = static_cast<u8>(byte4a);
        }
        else
        {
            *reinterpret_cast<u8*>(record + 0x4au) = static_cast<u8>(-1);
        }
    }

    if (byte4b > 5)
        byte4b = 5;
    *reinterpret_cast<u8*>(record + 0x4bu) = byte4b;
}

}  // namespace

// Address: 0x029D7200
void SaveMgr::writeDefaultPlayerCharacterTables(void* field_game_data)
{
    uintptr_t char_table   = kDefaultPlayerCharTable;
    uintptr_t color_table  = kDefaultPlayerColorTable;
    uintptr_t players_base = reinterpret_cast<uintptr_t>(field_game_data) + 0x14u;
    u32       index        = 0;

L_writeDefault_tables_7218:
    const u32   table_offs = index << 2;
    const u32   value_at_c = decomp::be32(char_table + table_offs);
    uintptr_t   entry      = players_base + index * 0x48u;
    index++;
    decomp::be32(entry + 0x0Cu) = value_at_c;
    const u32 value_at_10 = decomp::be32(color_table + table_offs);
    decomp::be32(entry + 0x10u) = value_at_10;
    if (static_cast<s32>(index) >= 4)
        return;

    const u32 table_offs_2 = index << 2;
    uintptr_t char_ptr     = char_table + table_offs_2;
    uintptr_t color_ptr    = color_table + table_offs_2;

L_writeDefault_tables_724c:
    if (index < 4)
        goto L_writeDefault_tables_7218;

    const u32 value_c = decomp::be32(char_ptr);
    index++;
    decomp::be32(players_base + 0x0Cu) = value_c;
    const u32 value_10 = decomp::be32(color_ptr);
    color_ptr += 4u;
    if (static_cast<s32>(index) >= 4)
        return;
    char_ptr += 4u;
    decomp::be32(players_base + 0x10u) = value_10;
    goto L_writeDefault_tables_724c;
}

// Address: 0x029D727C
void SaveMgr::sanitizeRecord(u8* record)
{
    const uintptr_t rec = reinterpret_cast<uintptr_t>(record);

    u8 exists = guest_load8(rec);
    if (exists > 1)
        exists = 1;
    *reinterpret_cast<u8*>(rec) = exists;
    if (exists == 0)
        return;

    u8 mode = guest_load8(rec + 0x01u);
    u8 coins = guest_load8(rec + 0x02u);
    u8 field_byte3;
    u8 field_byte4;

    if (mode == 0)
    {
        field_byte4 = guest_load8(rec + 0x04u);
        mode = 1;
        field_byte3 = guest_load8(rec + 0x03u);
        if (coins > 0x64)
            coins = 0x64;
        *reinterpret_cast<u8*>(rec + 0x01u) = mode;
    }
    else
    {
        if (mode > 4)
            mode = 4;
        field_byte3 = guest_load8(rec + 0x03u);
        if (coins > 0x64)
            coins = 0x64;
        field_byte4 = guest_load8(rec + 0x04u);
        *reinterpret_cast<u8*>(rec + 0x01u) = mode;
    }

    *reinterpret_cast<u8*>(rec + 0x02u) = coins;
    field_byte3 = static_cast<u8>(field_byte3 & 1u);
    *reinterpret_cast<u8*>(rec + 0x03u) = field_byte3;
    if (field_byte4 > 8)
        field_byte4 = 8;
    *reinterpret_cast<u8*>(rec + 0x04u) = field_byte4;

    u8 field_byte5 = clamp_max_u8(guest_load8(rec + 0x05u), 1);
    *reinterpret_cast<u8*>(rec + 0x05u) = field_byte5;

    u8 field_byte_a = static_cast<u8>(guest_load8(rec + 0x0au) & 0xFu);
    u8 field_byte_b = clamp_max_u8(guest_load8(rec + 0x0bu), 2);
    *reinterpret_cast<u8*>(rec + 0x0au) = field_byte_a;
    *reinterpret_cast<u8*>(rec + 0x0bu) = field_byte_b;

    for (u32 slot = 0; slot < 4; ++slot)
    {
        u8 life = clamp_max_u8(guest_load8(rec + 0x0cu + slot), 0x63);
        u8 mode_byte = clamp_max_u8(guest_load8(rec + 0x10u + slot), 4);
        u8 extra = static_cast<u8>(guest_load8(rec + 0x14u + slot) & 0x8Fu);
        u8 bonus = clamp_max_u8(guest_load8(rec + 0x18u + slot), 0x63);

        *reinterpret_cast<u8*>(rec + 0x0cu + slot) = life;
        *reinterpret_cast<u8*>(rec + 0x10u + slot) = mode_byte;
        *reinterpret_cast<u8*>(rec + 0x14u + slot) = extra;
        *reinterpret_cast<u8*>(rec + 0x18u + slot) = bonus;
    }

    u8 field_byte1e = static_cast<u8>(guest_load8(rec + 0x1eu) & 0x1Fu);
    u8 field_byte1f = static_cast<u8>(guest_load8(rec + 0x1fu) & 0x1Fu);
    *reinterpret_cast<u8*>(rec + 0x1eu) = field_byte1e;
    *reinterpret_cast<u8*>(rec + 0x1fu) = field_byte1f;

    u32 masked_word2c = decomp::be32(rec + 0x2cu) & 0x3FFFFu;
    decomp::be32(rec + 0x2cu) = masked_word2c;

    u16 masked_half1c = static_cast<u16>(decomp::be16(rec + 0x1cu) & 0x1FFu);
    decomp::be16(rec + 0x1cu) = masked_half1c;

    u32 play_seconds = decomp::be32(rec + 0x30u);
    if (play_seconds > kMaxPlaySeconds)
        play_seconds = kMaxPlaySeconds;
    decomp::be32(rec + 0x30u) = play_seconds;

    u16 half44 = decomp::be16(rec + 0x44u);
    if (half44 > 0x270Fu)
        half44 = 0x270Fu;
    decomp::be16(rec + 0x44u) = half44;

    sanitize_record_player_setup_bytes(rec);

    u8 byte4c = clamp_max_u8(guest_load8(rec + 0x4cu), 3);
    u8 byte4d = clamp_max_u8(guest_load8(rec + 0x4du), 4);
    u8 byte4e = clamp_max_u8(guest_load8(rec + 0x4eu), 0xEu);
    u8 byte4f = static_cast<u8>(guest_load8(rec + 0x4fu) & 0x3u);
    u8 byte51 = clamp_max_u8(guest_load8(rec + 0x51u), 1);
    u8 byte52 = clamp_max_u8(guest_load8(rec + 0x52u), 0x63);
    u8 byte53 = clamp_max_u8(guest_load8(rec + 0x53u), 0x63);
    u8 byte54 = clamp_max_u8(guest_load8(rec + 0x54u), 1);
    u8 byte56 = clamp_max_u8(guest_load8(rec + 0x56u), 4);
    u8 byte57 = clamp_max_u8(guest_load8(rec + 0x57u), 1);
    u8 byte58 = clamp_max_u8(guest_load8(rec + 0x58u), 1);
    u8 byte59 = clamp_max_u8(guest_load8(rec + 0x59u), 1);
    u8 byte5a = clamp_max_u8(guest_load8(rec + 0x5au), 5);
    u8 byte5b = clamp_max_u8(guest_load8(rec + 0x5bu), 5);

    *reinterpret_cast<u8*>(rec + 0x4cu) = byte4c;
    *reinterpret_cast<u8*>(rec + 0x4du) = byte4d;
    *reinterpret_cast<u8*>(rec + 0x4eu) = byte4e;
    *reinterpret_cast<u8*>(rec + 0x4fu) = byte4f;
    *reinterpret_cast<u8*>(rec + 0x51u) = byte51;
    *reinterpret_cast<u8*>(rec + 0x52u) = byte52;
    *reinterpret_cast<u8*>(rec + 0x53u) = byte53;
    *reinterpret_cast<u8*>(rec + 0x54u) = byte54;
    *reinterpret_cast<u8*>(rec + 0x56u) = byte56;
    *reinterpret_cast<u8*>(rec + 0x57u) = byte57;
    *reinterpret_cast<u8*>(rec + 0x58u) = byte58;
    *reinterpret_cast<u8*>(rec + 0x59u) = byte59;
    *reinterpret_cast<u8*>(rec + 0x5au) = byte5a;
    *reinterpret_cast<u8*>(rec + 0x5bu) = byte5b;

    for (u32 slot = 0; slot < 4; ++slot)
    {
        u8 value5c = clamp_max_u8(guest_load8(rec + 0x5cu + slot), 0x13);
        u8 value60 = clamp_max_u8(guest_load8(rec + 0x60u + slot), 7);
        *reinterpret_cast<u8*>(rec + 0x5cu + slot) = value5c;
        *reinterpret_cast<u8*>(rec + 0x60u + slot) = value60;
    }

    for (u32 slot = 0; slot < 7; ++slot)
    {
        u8 value64 = clamp_max_u8(guest_load8(rec + 0x64u + slot), 3);
        *reinterpret_cast<u8*>(rec + 0x64u + slot) = value64;
    }

    for (u32 slot = 0; slot < 0x0Au; ++slot)
    {
        u8 value14d = clamp_max_u8(guest_load8(rec + 0x14du + slot), 0xEu);
        *reinterpret_cast<u8*>(rec + 0x14du + slot) = value14d;
    }

    u8 byte1fc = static_cast<u8>(guest_load8(rec + 0x1fcu) & 0x7Fu);
    *reinterpret_cast<u8*>(rec + 0x1fcu) = byte1fc;
}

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

// Address: 0x029D6F54
void SaveMgr::clearPersonalSavedata()
{
    PersonalSavedata* const personal = reinterpret_cast<PersonalSavedata*>(static_cast<uintptr_t>(
        decomp::be32(reinterpret_cast<uintptr_t>(this) + 0x28u)));
    decomp::call<void>(0xF0D46869u, personal, reinterpret_cast<void*>(static_cast<uintptr_t>(0u)), 8u);
}

// Address: 0x029D8264
void SaveMgr::setPersonalSavedataVersion(u8 version)
{
    PersonalSavedata* const personal = reinterpret_cast<PersonalSavedata*>(static_cast<uintptr_t>(
        decomp::be32(reinterpret_cast<uintptr_t>(this) + 0x28u)));
    personal->version = version;
}

// Address: 0x029D82D4
void SaveMgr::startReadPersonalSavedata()
{
    const uintptr_t self = reinterpret_cast<uintptr_t>(this);
    if (decomp::be32(self + 0x14u) != static_cast<u32>(cStatus_Ready))
        return;

    decomp::be32(self + 0x14u) = static_cast<u32>(cStatus_Reading);

    const uintptr_t thread = static_cast<uintptr_t>(decomp::be32(self + 0x10u));
    const uintptr_t vtable = static_cast<uintptr_t>(decomp::be32(thread + 0x0Cu));
    const u32         entry  = decomp::be32(vtable + 0x1Cu);
    decomp::call<void>(entry, reinterpret_cast<void*>(thread), static_cast<u32>(5),
                       static_cast<u32>(sead::MessageQueue::cNoBlock));
}

// Address: 0x029D9ABC
void SaveMgr::normalizePersonalSavedataVersion()
{
    PersonalSavedata* const personal = reinterpret_cast<PersonalSavedata*>(static_cast<uintptr_t>(
        decomp::be32(reinterpret_cast<uintptr_t>(this) + 0x28u)));
    u8 version = personal->version;
    if (version > 2)
        version = 2;
    personal->version = version;
}

#if 0 // not a decomp slot until verified (gen.py skips #if 0)
// Address: 0x029D9AD8
void SaveMgr::readPersonalSavedata()
{
    /* Sketch:
     * open save_act for read: path "save_act://rp_personal_savedata.dat".
     * if open failed:
     *   mReadError = FileDeviceUnavailable (1)
     *   clearPersonalSavedata()
     *   finish / close; return
     * read 8 bytes into mPersonalSavedata
     * if read failed:
     *   mReadError = FileUnavailable (-1); finish; return
     * if bytes read != 8:
     *   mReadError = FileInvalid (-2); finish; return
     * mReadError = OK
     * if !verifyCrcTrailer(mPersonalSavedata, 8) @ 0x029E2924:
     *   clearPersonalSavedata()
     *   mReadError = FileInvalid (-2)
     * normalizePersonalSavedataVersion()
     * finish / unmount; return
     */
}

// Address: 0x029D8394
void SaveMgr::startWritePersonalSavedata()
{
    /* Sketch:
     * if mStatus != Ready:
     *   return
     * mStatus = Writing (2)
     * mDelegateThread->sendMessage(6, cNoBlock)
     */
}

// Address: 0x029D9CBC
void SaveMgr::writePersonalSavedata()
{
    /* Sketch:
     * recomputeCrcTrailer(mPersonalSavedata, 8) @ 0x029E2994
     * open save_act for write: path "save_act://rp_personal_savedata.dat"
     * if open failed:
     *   mWriteError = FileDeviceUnavailable (-1)
     *   mStatus = Ready; finish; return
     * write 8 bytes from mPersonalSavedata
     * if write failed or bytes written != 8:
     *   mWriteError = FileWriteFailed (-2); finish; return
     * mWriteError = OK
     * flush / sync; if sync fails set mWriteError = FileWriteFailed (-2)
     * finish; mStatus = Ready; unmount; return
     */
}

// Address: 0x029F19C4
u32 crc32OverBytes(const void* data, u32 byteCount)
{
    /* Sketch:
     * if guest byte at 0x101E7EF8 == 0:
     *     build 256-entry CRC32 lookup table at 0x105F9A54 (poly 0xEDB88320) @ 0x029F1960
     *     set guest byte at 0x101E7EF8 to 1
     * crc = 0xFFFFFFFFu
     * if byteCount == 0:
     *     return ~crc
     * bytes = (const u8*)data
     * repeat byteCount times:
     *     tbl_idx = (crc ^ *bytes++) & 0xFF
     *     crc = lookup_u32(0x105F9A54 + tbl_idx * 4) ^ (crc >> 8)
     * return ~crc
     */
}

// Address: 0x029E2924
bool verifyCrcTrailer(const void* block, u32 size)
{
    /* Sketch:
     * computed = crc32OverBytes(block, size - 4)
     * trailer_ptr = (const u8*)block + size - 4
     * stored = bigEndianU32FromBytes(trailer_ptr)  // sead endian helper vtable @ 0x101929B8
     * return computed == stored
     */
}

// Address: 0x029E2994
void recomputeCrcTrailer(void* block, u32 size)
{
    /* Sketch:
     * computed = crc32OverBytes(block, size - 4)
     * trailer_ptr = (u8*)block + size - 4
     * storeBigEndianU32(trailer_ptr, computed)     // sead endian helper vtable @ 0x101929B8
     */
}
#endif
