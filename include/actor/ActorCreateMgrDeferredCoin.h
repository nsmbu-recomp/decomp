#pragma once

#include <actor/ActorCreateMgr.h>

/// Area-enter deferred coin spawn helper (`0x02005F54`) — called from
/// @c spawnAreaEnterDeferredQueuedRows_ (`0x0200613C`) after a queued MapObj row
/// overlaps the course visibility box. Sibling float-slice helper is `0x02006040`.
class ActorCreateMgr
{
public:
    /// Zeros an @c ActorCreateParam for @c ProfileInfo::cProfileID_ActorCoin, places it at
    /// (@p pos_x − 8, @p pos_y + 8, 550), stores @p spawn_flag_ptr in @c ActorCreateParam::_28,
    /// creates the actor with @c ActorMgr::createImmediately, then sets spawn-flag bit @c 0.
    /// The manager @c this pointer is unused; the caller still passes it.
    // Address: 0x02005F54
    void sub_02005F54(u8* spawn_flag_ptr, f32 pos_x, f32 pos_y);
};
