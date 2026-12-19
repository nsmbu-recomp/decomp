#pragma once

#include <math/seadBoundBox.h>

class ActorCreateMgr;

/// MapObj prefetch overlap helper called from @c sub_02007294 (`0x02007294`)
/// with @p mgr and a world @c BoundBox2f probe. Walks live
/// @c ProfileInfo::cProfileID_ActorBlockMakeDRC actors from @c ActorMgr, keeps
/// those derived from that type, pads each actor position by the @c 0x10000AFC
/// / @c 0x10000AF8 margins, and on overlap with @p probe calls @c 0x026B0C80.
/// @p mgr is unused.
// Address: 0x020046C0
void sub_020046C0(ActorCreateMgr* mgr, const sead::BoundBox2f* probe);
