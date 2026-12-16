#include <actor/Prof_24A.h>

// Address: 0x029DCF3C
s32 Prof_24A::getCourseProgressGate_() const
{
    /* Sketch:
     * game = *(void**)0x101E7D7C;  // MainGame singleton
     * save_byte = *(u8*)((u8*)game + 0x21DFA);
     *     // same as save view @ game+0x20000, byte @ +0x1DFA (CourseTask::kMainGameFlagOffset)
     * if (save_byte == 0)
     *   return 1;  // first visit / progress not recorded yet
     * return 2;  // course progress byte already set
     */
}