#include <actor/Prof_24A.h>

#if 0 // not a decomp slot until verified (gen.py skips #if 0)
// Address: 0x029DC7E4
Prof_24A* Prof_24A::create(const ActorCreateParam& param)
{
    /* Sketch:
     * self = incoming actor buffer; if null, self = alloc(0x50); if still null, return null;
     * ActorBase::ActorBase(self, param);
     * self->vtable_slot_0x4c = Prof_24A vtbl @ 0x1019B878;
     *
     * min_xy = param.position.xy; max_xy = same seed from param.position;
     * decode scroll AABB from self->mParam0 / self->mParam1 nybbles into tile units (fixed-point / 4096),
     *   writing min corner floats @ local min_xy and max corner floats @ local max_xy;
     * axis_flip_flag = (low nybble of mParam0) != 0;
     * half_tile = rodata float @ 0x1019B910; zero_pad_z = rodata @ 0x1019B900;
     *
     * profile_id = self->getProfileID();
     * if (profile_id is cProfileID_242, _243, or _246) {
     *   min_xy.x += half_tile;
     *   if (axis_flip_flag) negate max_xy.y extent;
     *   else max_xy.y += half_tile;
     * } else if (profile_id is cProfileID_244 or _245) {
     *   max_xy.y += half_tile;
     *   if (!axis_flip_flag) { min_xy.x += half_tile; negate max width extent; }
     * } else {
     *   // Prof_24A (586): no half-tile profile bias on this branch
     * }
     *
     * local loc_packet[0x2c];
     * sub_029A7558(&loc_packet, profile_id, &min_xy, &max_xy,
     *              nibble fields from mParam0/mParam1, (u8)param.param_ex_0.general._1);
     *     // map spawn property byte @ ActorCreateParam+0x21 → course event / location id
     *
     * course_ctx = *(void**)0x101E7C54;
     * sub_029A65E8(course_ctx, &loc_packet);  // append Location block on live course data file
     *
     * self->mIsActive = true;  // +0x0f
     * return self;
     */
}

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
#endif
