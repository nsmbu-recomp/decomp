#include <game/AreaTask.h>

#include <game/AreaLayerMgr.h>

namespace {

constexpr u32 kGuestMgrD2b3cEa = 0x101D2B3Cu;
constexpr u32 kPtclMgrInstanceEa = 0x101CD3A8u;
constexpr u32 kPlayerMgrInstanceEa = 0x101E6994u;
constexpr u32 kGuestMgrDc398Ea = 0x101DC398u;
constexpr u32 kActorMgrInstanceEa = 0x101C30C8u;
constexpr u32 kCoinOriginInstanceEa = 0x101DB040u;
constexpr u32 kBgTexMgrInstanceEa = 0x101DB014u;
constexpr u32 kEventMgrInstanceEa = 0x101D136Cu;
constexpr u32 kTottenMgrInstanceEa = 0x101D0264u;
constexpr u32 kAglRendererInstanceEa = 0x101F8A2Cu;
constexpr u32 kGuestMgrD2b88Ea = 0x101D2B88u;
constexpr u32 kGuestMgrD2e00Ea = 0x101D2E00u;
constexpr u32 kGuestMgrE7d64Ea = 0x101E7D64u;

constexpr u32 kSub_024D9A50 = 0x024D9A50u;
constexpr u32 kPtclMgrExitScene = 0x022AD434u;
constexpr u32 kSub_02917DCC = 0x02917DCCu;
constexpr u32 kSub_02743AEC = 0x02743AECu;
constexpr u32 kActorMgrDestroy = 0x020098A8u;
constexpr u32 kCoinOriginRemoveDrawMethod = 0x02698DA0u;
constexpr u32 kSub_026945F8 = 0x026945F8u;
constexpr u32 kListClear = 0x029F1E4Cu;
constexpr u32 kSub_02423F4C = 0x02423F4Cu;
constexpr u32 kSub_024DE8D0 = 0x024DE8D0u;
constexpr u32 kSub_025113B8 = 0x025113B8u;

inline u32 guest_word(u32 ea)
{
    return decomp::be32(ea);
}

inline void guest_word(u32 ea, u32 value)
{
    decomp::be32(ea) = value;
}

inline u8 guest_byte(u32 ea)
{
    return *reinterpret_cast<const u8*>(static_cast<uintptr_t>(ea));
}

inline void guest_byte(u32 ea, u8 value)
{
    *reinterpret_cast<u8*>(static_cast<uintptr_t>(ea)) = value;
}

inline void* guest_ptr(u32 ea)
{
    return reinterpret_cast<void*>(static_cast<uintptr_t>(ea));
}

inline void* guest_object(u32 instance_ea)
{
    return guest_ptr(guest_word(instance_ea));
}

void clear_layer_render_mgr_word(u32 layer_index)
{
    const u32 renderer_ea = guest_word(kAglRendererInstanceEa);
    const u32 layer_num = guest_word(renderer_ea + 0xDA8u);
    u32 layer_slot = guest_word(renderer_ea + 0xDACu);
    if (layer_num > layer_index)
        layer_slot += layer_index * 4u;
    const u32 layer_ea = guest_word(layer_slot);
    const u32 render_mgr_ea = guest_word(layer_ea + 0x420u);
    guest_word(render_mgr_ea + 0x4B4u, 0u);
}

}  // namespace

// Address: 0x024B7F14
void AreaTask::exit()
{
    decomp::call<void>(kSub_024D9A50, guest_object(kGuestMgrD2b3cEa));
    decomp::call<void>(kPtclMgrExitScene, guest_object(kPtclMgrInstanceEa));
    decomp::call<void>(kSub_02917DCC, guest_object(kPlayerMgrInstanceEa));
    decomp::call<void>(kSub_02743AEC, guest_object(kGuestMgrDc398Ea));
    decomp::call<void>(kActorMgrDestroy, guest_object(kActorMgrInstanceEa));
    decomp::call<void>(kCoinOriginRemoveDrawMethod, guest_object(kCoinOriginInstanceEa));
    decomp::call<void>(kSub_026945F8, guest_object(kBgTexMgrInstanceEa));
    decomp::call<void>(
        kListClear, guest_ptr(guest_word(kEventMgrInstanceEa) + 0x10u));
    decomp::call<void>(kSub_02423F4C, guest_object(kTottenMgrInstanceEa));

    clear_layer_render_mgr_word(static_cast<u32>(AreaLayerMgr::cLayer_3D));
    clear_layer_render_mgr_word(static_cast<u32>(AreaLayerMgr::cLayer_FinalKoopa));

    const u32 mgr_d2b88_ea = guest_word(kGuestMgrD2b88Ea);
    if (guest_word(mgr_d2b88_ea + 0xB8u) != 0u)
        decomp::call<void>(kSub_024DE8D0, guest_ptr(mgr_d2b88_ea), 3u);

    decomp::call<void>(kSub_025113B8, guest_object(kGuestMgrD2e00Ea), 1u, 0u);

    const u32 mgr_e7d64_ea = guest_word(kGuestMgrE7d64Ea);
    guest_byte(mgr_e7d64_ea + 0x16Cu, static_cast<u8>(guest_byte(mgr_e7d64_ea + 0x16Cu) & 0xFEu));
}
