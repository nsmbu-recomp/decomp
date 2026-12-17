#pragma once

#include <basis/seadTypes.h>

// MapActor profile 0x1E6 area-hook 2D layout: embedded AnimLayoutBase, one Animation slot,
// tail vtable for hook helpers at +0xEA4.
// vtbl Address: 0x100D138C
class MapActorAreaHookLayout
{
    u8 _storage[0xEA8];
};
static_assert(sizeof(MapActorAreaHookLayout) == 0xEA8);

// Address: 0x025C0930
MapActorAreaHookLayout* createMapActorAreaHookLayout(MapActorAreaHookLayout* placement);