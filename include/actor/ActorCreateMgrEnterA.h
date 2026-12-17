#pragma once

#include <basis/seadTypes.h>

/// Area-enter spawn path A (`0x0200684C`) — sibling of @c createForAreaEnterB_ (`0x02006F18`).
/// Declaration lives here so @c ActorCreateMgr.cpp can hold @c spawnFromMapActorData_ without pulling enter-A into verify units.
class ActorCreateMgr
{
public:
    /// Area-enter spawn path A from @c AreaTask (~`0x024B5D30` when the area-enter flag is set).
    // Address: 0x0200684C
    void createForAreaEnter_();
};