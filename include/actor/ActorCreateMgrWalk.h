#pragma once

#include <basis/seadTypes.h>

struct MapActorData;

/// Growable pointer table used during area-enter box walks (count, capacity, slot array).
struct MapActorWalkList
{
    u32 count;
    u32 limit;
    u32* slots;
};

/// 12-byte triple stamped into walk lists before deferred spawn (spawn flag pointer, entry, profile object).
struct MapActorWalkRecord
{
    u32 spawn_flag_ptr;
    u32 entry_ptr;
    u32 profile_object_ptr;
};

class ActorCreateMgr
{
public:
    /// Walks a contiguous @c MapActorData run inside the visibility box and calls @c spawnFromMapActorData_ per match.
    /// @p walk_mode bit @c 1 (`0x1`): defer rows with @c ActorCreateInfo flag masks @c 0x812 into walk lists / @c +0x1460.
    /// Bit @c 2 (`0x2`): overlap/spawn path — @c findAreaIdForOverlappingBox_ when set; when clear skips area-id probe (modes @c 4 / @c 5).
    /// Area-enter passes @c 3 then @c 2 (path A) or @c 5 then @c 4 (path B).
    // Address: 0x02004EC4
    void walkMapActorsInBox_(
        u8* spawn_flag_ptr,
        MapActorData* entry_cursor,
        u32 remaining,
        u32 walk_mode,
        MapActorWalkList* defer_list_low,     // mid-defer slot table (area-enter stack @c +0xc)
        MapActorWalkRecord* defer_mid_scratch,  // stamp buffer for profile bit @c 0x10 (+0x2f4)
        MapActorWalkList* defer_list_high,    // high-defer slot table (+0x158)
        MapActorWalkRecord* scratch_triple);  // high-defer stamp buffer (+0x6b4)
};