#pragma once

class ActorCreateMgr;

/// Pre-@c ActorCreateParam Z bias helpers called from @c ActorCreateMgr::spawnFromMapActorData_
/// (`0x02004C84`) before the spawn param block is filled. Retail selects one of the four by
/// @c ActorCreateInfo::cFlag_MapObj and @c MapActorData::layer; each returns a float used as
/// @c ActorCreateParam::position.z. Bodies live here until merged into @c ActorCreateMgr (do not
/// add these declarations to @c ActorCreateMgr.h).
namespace ActorCreateMgrPrePack {

/// @c cFlag_MapObj set, @c MapActorData::layer != 0 — stagger counter on manager at guest +0x1C.
// Address: 0x02004AC0
f32 prePackZBiasMapObjWithLayer_(ActorCreateMgr* mgr);

/// @c cFlag_MapObj set, @c MapActorData::layer == 0 — stagger counter on manager at guest +0x18.
// Address: 0x02004B38
f32 prePackZBiasMapObjNoLayer_(ActorCreateMgr* mgr);

/// Map-object flag clear, @c MapActorData::layer != 0 — stagger counter on manager at guest +0x14.
// Address: 0x02004BB0
f32 prePackZBiasActorWithLayer_(ActorCreateMgr* mgr);

/// Map-object flag clear, @c MapActorData::layer == 0 — stagger counter on manager at guest +0x10.
// Address: 0x02004C28
f32 prePackZBiasActorNoLayer_(ActorCreateMgr* mgr);

}  // namespace ActorCreateMgrPrePack