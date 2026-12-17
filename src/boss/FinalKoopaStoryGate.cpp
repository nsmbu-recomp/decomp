#include <boss/FinalKoopaStoryGate.h>

#include <boss/FinalKoopaDemo.h>

#if 0 // not a decomp slot until verified (gen.py skips #if 0)
// Address: 0x0290FFA8
bool checkFinalKoopaDemoStoryGate_(FinalKoopaDemo* demo, u32 phase)
{
    /* Sketch:
     * storyStateDescA = rodata table @ 0x1023A8CC;
     * storyStateDescB = rodata table @ 0x1023A8EC;
     * switch (phase) {
     * case 0:
     *   sub_0290C688(demo, storyStateDescA, 0);
     *     // changeStateMethod on demo+0x20; demo+0x34 = sub-index; demo+0x38 = 0
     *   return true;
     * case 1:  // BattleStDemo script entry (battle-start story gate)
     *   sub_0290C688(demo, storyStateDescB, 0);
     *   return true;  // no player or sub-phase predicate on this path
     * case 2:
     *   sub_0290C688(demo, storyStateDescB, 1);
     *   return true;
     * case 3:
     *   if (!sub_0290F214(demo))  // active PlayerMgr slots: each needs PlayerBase::isBossDemoLand
     *     return false;
     *   if (!sub_0290CBAC(demo, storyStateDescB))
     *     // compare current StateMethod predicate (demo+0x20) with descriptor vtbl hooks
     *     return false;
     *   if (*(u32*)((u8*)demo + 0x34) != 3)
     *     return false;
     *   *(u32*)((u8*)demo + 0x34) = 4;
     *   return true;
     * case 4:
     *   if (!sub_0290CBAC(demo, storyStateDescB))
     *     return false;
     *   if (*(u32*)((u8*)demo + 0x34) != 5)
     *     return false;
     *   *(u32*)((u8*)demo + 0x34) = 6;
     *   return true;
     * default:
     *   return false;
     * }
     */
}
#endif
