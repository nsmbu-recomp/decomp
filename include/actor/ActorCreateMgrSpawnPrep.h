#pragma once

#include <basis/seadTypes.h>

struct MapActorData;

/// Area-enter walk spawn-prep for MapActor profiles @c 0x113 through @c 0x116.
/// Sibling high-defer probe is @c 0x020048C8; scroll-setup helper is @c 0x020048D8.
class ActorCreateMgr
{
public:
    /// When @p entry's @c MapActor::cProfileID is one of @c ProfileInfo::cProfileID_113
    /// through @c _116, builds a point @c BoundBox2f from the row offset halfwords
    /// (world Y negated), asks @c CourseDataFile::findAreaIdForOverlappingBox_ with
    /// the @c 0x10000B00 delta, and on a match with @p area_id writes the row's
    /// world X minus the @c 0x10000B04 bias into @c ActorStatus at guest @c +0x10.
    /// Other profiles return with no store. @c walkMapActorsInBox_ (@c 0x02004EC4)
    /// calls this before the visibility spawn test when walk_mode bit @c 2 is set.
    /// The manager pointer is unused.
    // Address: 0x02004924
    void sub_02004924(MapActorData* entry, u32 area_id);
};
