#pragma once

class ActorCreateMgr;
struct MapActorData;

/// MapObj prefetch / side-table hook called from @c ActorCreateMgr::update_ (`0x02007A5C`)
/// when a MapActor row has @c ActorCreateInfo::cFlag_MapObj set, immediately before
/// @c spawnFromMapActorData_. Converts the row's grid offset to world XY (Y negated)
/// with the @c 0x10000B10 bias, expands a @c BoundBox2f by the @c 0x10000B04 margin,
/// and calls @c 0x020046C0 with @p mgr and that box. The callee walks
/// @c ProfileInfo::cProfileID_ActorBlockMakeDRC actors and marks those whose padded
/// positions overlap the box.
// Address: 0x02007294
void sub_02007294(ActorCreateMgr* mgr, const MapActorData* entry);
