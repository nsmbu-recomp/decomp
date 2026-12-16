#pragma once

#include <ptcl/seadPtclSystem.h>

class Actor;
class ActorCreateParam;

/// Live finale Bowser (profile 374). Draws on @c AreaLayerMgr::cLayer_FinalKoopa.
class FinalKoopa // : public Boss
{
public:
    // Address: 0x0208E268
    static void emitterPostCalcCallback(nw::eft::EmitterPostCalcArg& arg);

    // Address: 0x02091014
    void registerCollisionSensors_();
};
