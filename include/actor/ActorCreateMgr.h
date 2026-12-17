#pragma once

struct ActorCreateInfo;
class ActorBase;
struct MapActorData;

/// Level MapActor spawn manager (singleton @c 0x101C30C0, beside @c ActorMgr @c 0x101C30C8).
/// Per-frame entry from @c AreaTask calc (`0x024B75A8`); area-enter uses sibling paths @c 0x0200684C / @c 0x02006F18.
class ActorCreateMgr
{
public:
    // sInstance                                    Address: 0x101C30C0
    static ActorCreateMgr* sInstance;

    /// Walks @c CourseDataFile MapActor tables for the current area and spawns visible actors.
    // Address: 0x02007A5C
    void update_();

    /// Packs @c ActorCreateParam from one @c MapActorData row and calls @c ActorMgr::createImmediately.
    // Address: 0x02004C84
    ActorBase* spawnFromMapActorData_(
        u8* spawn_flag_ptr,
        const MapActorData* entry,
        const ActorCreateInfo* create_info,
        const u32* parent_id_word);

    /// Fills the @c 0x100-byte table at guest @c this+0x1360 with @c 0xFF and clears the dword at @c +0x2C.
    // Address: 0x02004880
    void resetAreaEnterPartitionTable_();
};