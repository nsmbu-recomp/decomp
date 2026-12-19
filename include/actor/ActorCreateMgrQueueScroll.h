#pragma once

#include <basis/seadTypes.h>

/// Area-enter walk helpers for grouped / scroll-setup MapActor rows.
class ActorCreateMgr
{
public:
    /// Returns true when the high byte of MapActor @p param_0 is nonzero.
    /// That byte is the Group Controller group id (@c ActorCreateInfo::cFlag_Grouped).
    /// @c walkMapActorsInBox_ (@c 0x02004EC4) loads @c MapActorData::param_0 and calls
    /// this probe on the high-defer path; a false result skips the row. The manager
    /// pointer in the first integer argument is unused.
    // Address: 0x020048C8
    bool sub_020048C8(u32 param_0);

    /// Truncates world @p x and @p y toward zero, keeps the low 16 bits of each integer,
    /// and writes tile unit @c 0x64 on layer 0 of the current course file through
    /// @c Bg::setUnitCurrentCdFile on @c Bg::sInstance (@c 0x101DAB94).
    /// @c walkMapActorsInBox_ (@c 0x02004EC4) converts the MapActor halfword offsets to
    /// world floats and calls this helper; the manager pointer in the first integer
    /// argument is unused.
    // Address: 0x020048D8
    void sub_020048D8(f32 x, f32 y);
};
