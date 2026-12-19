#include <actor/ActorCreateMgrZBump.h>

#include <actor/ActorCreateMgr.h>

namespace {

constexpr u32 kCounterMapObjWithLayerOff = 0x1Cu;
constexpr u32 kCounterMapObjNoLayerOff = 0x18u;
constexpr u32 kCounterActorWithLayerOff = 0x14u;
constexpr u32 kCounterActorNoLayerOff = 0x10u;
constexpr s32 kCounterWrapAt = 0x1E;

}  // namespace

// Address: 0x02004AA4
void sub_02004AA4(ActorCreateMgr* mgr)
{
    const u32 mgr_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(mgr));
    s32 next = static_cast<s32>(decomp::be32(mgr_ea + kCounterMapObjWithLayerOff)) + 1;
    if (next >= kCounterWrapAt)
        next = 0;
    decomp::be32(mgr_ea + kCounterMapObjWithLayerOff) = static_cast<u32>(next);
}

// Address: 0x02004B1C
void sub_02004B1C(ActorCreateMgr* mgr)
{
    const u32 mgr_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(mgr));
    s32 next = static_cast<s32>(decomp::be32(mgr_ea + kCounterMapObjNoLayerOff)) + 1;
    if (next >= kCounterWrapAt)
        next = 0;
    decomp::be32(mgr_ea + kCounterMapObjNoLayerOff) = static_cast<u32>(next);
}

// Address: 0x02004B94
void sub_02004B94(ActorCreateMgr* mgr)
{
    const u32 mgr_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(mgr));
    s32 next = static_cast<s32>(decomp::be32(mgr_ea + kCounterActorWithLayerOff)) + 1;
    if (next >= kCounterWrapAt)
        next = 0;
    decomp::be32(mgr_ea + kCounterActorWithLayerOff) = static_cast<u32>(next);
}

// Address: 0x02004C0C
void sub_02004C0C(ActorCreateMgr* mgr)
{
    const u32 mgr_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(mgr));
    s32 next = static_cast<s32>(decomp::be32(mgr_ea + kCounterActorNoLayerOff)) + 1;
    if (next >= kCounterWrapAt)
        next = 0;
    decomp::be32(mgr_ea + kCounterActorNoLayerOff) = static_cast<u32>(next);
}
