#include <system/SaveMgr.h>

#include <cstring>

#include <decomp_guest.h>
#include <game/FieldGame.h>
#include <game_info/CourseInfo.h>
#include <player/PlayerEnum.h>

namespace {

constexpr u32 kRecordStride           = 0x204;
constexpr u32 kMainRecordBase         = 0x10;
constexpr u32 kBackupFlagOffset       = 0xC28;
constexpr u32 kPlaySecondsMax         = 0x3B9AC9FF;
constexpr u32 kDefaultCharacterTable  = 0x10170BA8u;
constexpr u32 kApplyGateObject        = 0x101E7D9Cu;

bool isApplyGateSet()
{
    const u8* gate = reinterpret_cast<const u8*>(kApplyGateObject);
    return gate[0x11] != 0;
}

u8* pickRecord(u8* savedata, u8 file)
{
    u8* record = savedata + file * kRecordStride;
    const u8  backup_flag = record[kBackupFlagOffset];
    record += kBackupFlagOffset;

    if (backup_flag == 0)
        record = savedata + kMainRecordBase + file * kRecordStride;

    return record;
}

void constructDefaultFieldGameData(void* out)
{
    decomp::call<void>(0x024C1B04u, out);
}

void copyFieldGameData(FieldGameData& dst, const void* src)
{
    std::memcpy(&dst, src, sizeof(FieldGameData));
}

void setFieldGameMode(FieldGameData& data, FieldGameMode::Mode mode)
{
    decomp::be32(reinterpret_cast<u8*>(&data) + 0x15C) = static_cast<u32>(mode);
}

void initDefaultPlayerCharacters(FieldGameData& data)
{
    FieldPlayerData* players   = &data.getPlayerData(0);
    const u32*       defaults  = reinterpret_cast<const u32*>(kDefaultCharacterTable);

    for (s32 i = 0; i < cPlayerNum; ++i)
        decomp::be32(reinterpret_cast<u8*>(&players[i]) + 0x0C) = defaults[i];
}

void writePlayerTableFromRecord(FieldGameData& data, const u8* record)
{
    u8* players = reinterpret_cast<u8*>(&data.getPlayerData(0));

    for (s32 i = 0; i < cPlayerNum; ++i)
    {
        u8* const entry = players + i * sizeof(FieldPlayerData);

        s32 life = record[0x0C + i];
        if (life > 99)
            life = 99;

        const u8 mode_byte = record[0x14 + i];

        decomp::be32(entry + 0x04) = static_cast<u32>(life);
        decomp::be32(entry + 0x08) = static_cast<u32>(mode_byte & 0x7F);
        entry[0x1E]                = (mode_byte >> 7) & 1;
        decomp::be32(entry + 0x3C) = static_cast<u32>(record[0x18 + i]);
    }
}

void copyPlaySecondsAndMainGameSetup(FieldGameData& data, u8* record)
{
    s32 play_seconds = static_cast<s32>(decomp::be32(record + 0x30));
    if (play_seconds < 0)
        play_seconds = 0;
    else if (static_cast<u32>(play_seconds) > kPlaySecondsMax)
        play_seconds = static_cast<s32>(kPlaySecondsMax);

    decomp::be32(reinterpret_cast<u8*>(&data) + 0x138) = static_cast<u32>(play_seconds);
    decomp::call<void>(0x029CF590u, record);
}

} // namespace

// Address: 0x029D714C
void SaveMgr::setLastFile(u8 file)
{
    const_cast<SaveData*>(mpSavedata)->header.last_file = file;
}

// Address: 0x029D7648
void SaveMgr::applySaveFile(u8 file)
{
    auto* const    savedata = reinterpret_cast<u8*>(const_cast<SaveData*>(mpSavedata));
    u8* const      record   = pickRecord(savedata, file);
    FieldGameData& game_data = FieldGame::instance()->getGameData();

    CourseInfo::instance()->reset();

    alignas(FieldGameData) u8 default_storage[sizeof(FieldGameData)];

    if (record[0] == 0)
    {
        constructDefaultFieldGameData(default_storage);
        copyFieldGameData(game_data, default_storage);

        if (isApplyGateSet())
            decomp::call<void>(0x029D7200u, this, &game_data);

        setFieldGameMode(game_data, FieldGameMode::cBoostRush);
        game_data.sub_024C2230(FieldGameMode::cBoostRush);
        decomp::call<void>(0x029CF2D0u);
        return;
    }

    decomp::call<void>(0x029D727Cu, this, record);

    constructDefaultFieldGameData(default_storage);
    copyFieldGameData(game_data, default_storage);

    const auto mode = static_cast<FieldGameMode::Mode>(record[1]);
    setFieldGameMode(game_data, mode);
    game_data.sub_024C2230(mode);

    if (isApplyGateSet())
        decomp::call<void>(0x029D7200u, this, &game_data);
    else
        initDefaultPlayerCharacters(game_data);

    decomp::call<void>(0x024C1FC4u, &game_data, record[0x10], record[0x11], record[0x12], record[0x13]);
    writePlayerTableFromRecord(game_data, record);

    reinterpret_cast<u8*>(&game_data)[0x164] = record[0x4E];
    decomp::call<void>(0x024C203Cu, &game_data, record[2]);

    copyPlaySecondsAndMainGameSetup(game_data, record);
}

// Address: 0x029D7CC8
void SaveMgr::writeBackAppliedSave()
{
    auto* const    savedata = reinterpret_cast<u8*>(const_cast<SaveData*>(mpSavedata));
    u8* const      record0  = savedata + kMainRecordBase + 0 * kRecordStride;
    u8* const      record1  = savedata + kMainRecordBase + 1 * kRecordStride;
    u8* const      record2  = savedata + kMainRecordBase + 2 * kRecordStride;
    FieldGameData& game_data = FieldGame::instance()->getGameData();

    alignas(FieldGameData) u8 default_storage[sizeof(FieldGameData)];

    constructDefaultFieldGameData(default_storage);
    copyFieldGameData(game_data, default_storage);

    setFieldGameMode(game_data, FieldGameMode::cChallenge);

    CourseInfo::instance()->reset();
    decomp::call<void>(0x029CFB54u, record0, record1, record2);
}