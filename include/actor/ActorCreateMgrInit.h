#pragma once

/// Area-enter spawn-state reset helper (`0x02004880`) used from @c createForAreaEnter_ / @c createForAreaEnterB_.
class ActorCreateMgr
{
public:
    /// Fills the @c 0x100-byte table at guest @c this+0x1360 with @c 0xFF and clears the dword at @c +0x2C.
    // Address: 0x02004880
    void resetAreaEnterPartitionTable_();
};