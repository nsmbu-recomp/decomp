#include <system/OpenFirstSave.h>

#include <decomp_guest.h>
#include <game/FieldGame.h>
#include <player/PlayerEnum.h>
#include <scene/Scene.h>
#include <system/MainGame.h>
#include <system/SaveMgr.h>

namespace {

constexpr u32 kSaveRecordStride       = 0x204;
constexpr u32 kMainRecordExistsOffset = 0x10;
constexpr u32 kEmptyFileWrapperFactory = 0x0202B570u;
constexpr u32 kCourseSelectTaskFactory = 0x0202B86Cu;
constexpr u32 kPlayLogDevice         = 0x101D4D70u;
constexpr u32 kPlayLogDrcByteOffset  = 0xA1772u;
constexpr u32 kSceneCourseSelectWord = 0x00020002u;

void request_next_scene(sead::TaskBase* src_task, u32 factory)
{
    sead::TaskClassID next_scene{};
    decomp::be32(&next_scene) = 2;
    decomp::be32(reinterpret_cast<u8*>(&next_scene) + 4) = factory;
    Scene::instance()->setNextScene(src_task, next_scene, 2, 0);
}

u8* savedataBuffer(SaveMgr* save_mgr)
{
    return reinterpret_cast<u8*>(
        *reinterpret_cast<SaveData**>(reinterpret_cast<u8*>(save_mgr) + 0x24));
}

} // namespace

// Address: 0x029872BC
void sub_029872BC(sead::TaskBase* src_task)
{
    SaveMgr* const     save_mgr    = SaveMgr::instance();
    u8* const          savedata    = savedataBuffer(save_mgr);
    const u8           last_file   = savedata[7];
    u8* const          file_record = savedata + last_file * kSaveRecordStride;
    const bool         record_exists = file_record[kMainRecordExistsOffset] != 0;

    MainGame* const    main_game   = MainGame::instance();
    FieldGameData&     game_data   = FieldGame::instance()->getGameData();
    Scene* const       scene       = Scene::instance();

    if (record_exists)
    {
        main_game->setNewGame(false);
        request_next_scene(src_task, kCourseSelectTaskFactory);
    }
    else
    {
        main_game->setNewGame(true);
        *reinterpret_cast<u16*>(reinterpret_cast<u8*>(main_game) + 0x21E0A) = 0;
        request_next_scene(src_task, kEmptyFileWrapperFactory);
    }

    FieldPlayerData* players = &game_data.getPlayerData(0);
    for (s32 i = 0; i < cPlayerNum; ++i)
    {
        FieldPlayerData& player = players[i];

        if (!player.is_entry)
            continue;

        if (player.character != cPlayerCharacter_NumCore)
            continue;

        player.player_mode = cPlayerMode_Normal;
    }

    decomp::be32(reinterpret_cast<u8*>(scene) + 0x6C) = kSceneCourseSelectWord;
    decomp::be32(reinterpret_cast<u8*>(&game_data) + 0x15C) = 0;

    const u8* const play_log =
        *reinterpret_cast<u8* const*>(kPlayLogDevice);
    reinterpret_cast<u8*>(main_game)[0x14] = play_log[kPlayLogDrcByteOffset];

    decomp::call<void>(0x029D9E80u, save_mgr);
}