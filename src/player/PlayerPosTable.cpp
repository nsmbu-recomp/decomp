#include <player/PlayerPosTable.h>
#include <player/PlayerObject.h>

#if 0 // not a decomp slot until verified (gen.py skips #if 0)
// Address: 0x028F2188
void PlayerPosTable::registerPlayer_(s32 player_no, PlayerObject* player_obj)
{
    /* Sketch:
     * slot_ptr = &mPlayerObject[0];
     * if (player_no < 4)
     *   slot_ptr = &mPlayerObject[player_no];
     * *slot_ptr = player_obj;
     *
     * pos_slot = &mPosPtr[0];
     * if (player_no < 4)
     *   pos_slot = &mPosPtr[player_no];
     * *pos_slot = &player_obj->mPos;
     *
     * speed_slot = &mSpeedComponentPtr[0];
     * if (player_no < 4)
     *   speed_slot = &mSpeedComponentPtr[player_no];
     * *speed_slot = (f32*)((u8*)player_obj + 0x78);
     *
     * return;
     * (mActiveMask bit for player_no is set in PlayerMgr::setPlayer before tail-calling here.)
     */
}
#endif
