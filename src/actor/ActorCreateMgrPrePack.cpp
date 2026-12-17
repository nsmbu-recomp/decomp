#include <actor/ActorCreateMgrPrePack.h>

#include <actor/ActorCreateMgr.h>

#include <cstring>

extern "C" double vm_ldf32(uint32_t ea);
extern "C" double vm_ldf64(uint32_t ea);

namespace {

constexpr u32 kSpawnZIntToFloatBiasEa = 0x10000B10u;

constexpr u32 kMapObjWithLayerStepEa = 0x10000AE8u;
constexpr u32 kMapObjWithLayerBaseEa = 0x10000B08u;
constexpr u32 kMapObjNoLayerBaseEa = 0x10000B18u;

constexpr u32 kActorStepEa = 0x10000B04u;
constexpr u32 kActorWithLayerBaseEa = 0x10000B1Cu;
constexpr u32 kActorNoLayerBaseEa = 0x10000B20u;

constexpr u32 kBumpMapObjWithLayerCounter = 0x02004AA4u;
constexpr u32 kBumpMapObjNoLayerCounter = 0x02004B1Cu;
constexpr u32 kBumpActorWithLayerCounter = 0x02004B94u;
constexpr u32 kBumpActorNoLayerCounter = 0x02004C0Cu;

constexpr u32 kCounterMapObjWithLayerOff = 0x1Cu;
constexpr u32 kCounterMapObjNoLayerOff = 0x18u;
constexpr u32 kCounterActorWithLayerOff = 0x14u;
constexpr u32 kCounterActorNoLayerOff = 0x10u;

f32 staggerCounterToFloat(u32 counter)
{
    const u64 bits =
        (static_cast<u64>(0x43300000u) << 32) | (counter ^ 0x80000000u);
    f64 biased = 0.0;
    std::memcpy(&biased, &bits, sizeof(biased));
    biased -= vm_ldf64(kSpawnZIntToFloatBiasEa);
    return static_cast<f32>(biased);
}

}  // namespace

namespace ActorCreateMgrPrePack {

// Address: 0x02004AC0
f32 prePackZBiasMapObjWithLayer_(ActorCreateMgr* mgr)
{
    const u32 mgr_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(mgr));
    const f32 index_f = staggerCounterToFloat(decomp::be32(mgr_ea + kCounterMapObjWithLayerOff));
    const f32 step = static_cast<f32>(vm_ldf32(kMapObjWithLayerStepEa));
    const f32 base = static_cast<f32>(vm_ldf32(kMapObjWithLayerBaseEa));
    const f32 bias = base - index_f * step;
    decomp::call<void>(kBumpMapObjWithLayerCounter, mgr);
    return bias;
}

// Address: 0x02004B38
f32 prePackZBiasMapObjNoLayer_(ActorCreateMgr* mgr)
{
    const u32 mgr_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(mgr));
    const f32 index_f = staggerCounterToFloat(decomp::be32(mgr_ea + kCounterMapObjNoLayerOff));
    const f32 step = static_cast<f32>(vm_ldf32(kMapObjWithLayerStepEa));
    const f32 base = static_cast<f32>(vm_ldf32(kMapObjNoLayerBaseEa));
    const f32 bias = base - index_f * step;
    decomp::call<void>(kBumpMapObjNoLayerCounter, mgr);
    return bias;
}

// Address: 0x02004BB0
f32 prePackZBiasActorWithLayer_(ActorCreateMgr* mgr)
{
    const u32 mgr_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(mgr));
    const f32 index_f = staggerCounterToFloat(decomp::be32(mgr_ea + kCounterActorWithLayerOff));
    const f32 step = static_cast<f32>(vm_ldf32(kActorStepEa));
    const f32 base = static_cast<f32>(vm_ldf32(kActorWithLayerBaseEa));
    const f32 bias = index_f * step + base;
    decomp::call<void>(kBumpActorWithLayerCounter, mgr);
    return bias;
}

// Address: 0x02004C28
f32 prePackZBiasActorNoLayer_(ActorCreateMgr* mgr)
{
    const u32 mgr_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(mgr));
    const f32 index_f = staggerCounterToFloat(decomp::be32(mgr_ea + kCounterActorNoLayerOff));
    const f32 step = static_cast<f32>(vm_ldf32(kActorStepEa));
    const f32 base = static_cast<f32>(vm_ldf32(kActorNoLayerBaseEa));
    const f32 bias = base - index_f * step;
    decomp::call<void>(kBumpActorNoLayerCounter, mgr);
    return bias;
}

}  // namespace ActorCreateMgrPrePack