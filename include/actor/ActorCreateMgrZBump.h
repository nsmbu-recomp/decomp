#pragma once

class ActorCreateMgr;

/// Nested from @c ActorCreateMgrPrePack::prePackZBiasMapObjWithLayer_ (`0x02004AC0`).
/// Increments the map-obj-with-layer Z-bias stagger counter at guest @c +0x1C and
/// wraps the counter to 0 when the new value is at least @c 0x1E.
// Address: 0x02004AA4
void sub_02004AA4(ActorCreateMgr* mgr);

/// Nested from @c ActorCreateMgrPrePack::prePackZBiasMapObjNoLayer_ (`0x02004B38`).
/// Increments the map-obj-no-layer Z-bias stagger counter at guest @c +0x18 and
/// wraps the counter to 0 when the new value is at least @c 0x1E.
// Address: 0x02004B1C
void sub_02004B1C(ActorCreateMgr* mgr);

/// Nested from @c ActorCreateMgrPrePack::prePackZBiasActorWithLayer_ (`0x02004BB0`).
/// Increments the actor-with-layer Z-bias stagger counter at guest @c +0x14 and
/// wraps the counter to 0 when the new value is at least @c 0x1E.
// Address: 0x02004B94
void sub_02004B94(ActorCreateMgr* mgr);

/// Nested from @c ActorCreateMgrPrePack::prePackZBiasActorNoLayer_ (`0x02004C28`).
/// Increments the actor-no-layer Z-bias stagger counter at guest @c +0x10 and
/// wraps the counter to 0 when the new value is at least @c 0x1E.
// Address: 0x02004C0C
void sub_02004C0C(ActorCreateMgr* mgr);
