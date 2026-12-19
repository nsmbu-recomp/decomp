#pragma once

#include <basis/seadTypes.h>

/// Area-enter 12-byte float-slice spawn helper (`0x02006040`) for @c cProfileID_1AA.
/// Called from @c spawnAreaEnterDeferredQueuedRows_ (`0x0200613C`) after the CourseDataFile
/// @c 0x960..0x984 slice overlap test.
class ActorCreateMgr
{
public:
    /// Builds a zeroed @c ActorCreateParam for @c ProfileInfo::cProfileID_1AA, packs
    /// @p record_index into @c param_0 (`<< 12`), places the actor at
    /// (@p pos_x − actor XY bias, @p pos_y + actor XY bias, Z @c 550), stores
    /// @p spawn_flag_ptr on the param, calls @c ActorMgr::createImmediately, then
    /// sets spawn-flag bit @c 0. The manager @c this pointer is unused in the body.
    // Address: 0x02006040
    void sub_02006040(u8* spawn_flag_ptr, u32 record_index, f32 pos_x, f32 pos_y);
};
