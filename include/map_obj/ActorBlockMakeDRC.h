#pragma once

#include <map_obj/ActorBlockBase.h>

class ActorBlockMakeDRC : public ActorBlockBase
{
    SEAD_RTTI_OVERRIDE(ActorBlockMakeDRC, ActorBlockBase)

public:
    /// Sets @c mIsActive and registers @c mBoxBgCollision with
    /// @c ActorBgCollisionMgr through @c 0x02192BF4. Called from MapObj
    /// prefetch overlap (@c 0x020046C0) when this block overlaps the probe.
    // Address: 0x026B0C80
    void sub_026B0C80();
};
