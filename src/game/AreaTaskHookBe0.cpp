#include <game/AreaTaskHookBe0.h>

namespace {

constexpr u32 kOperatorNew = 0x029F1594u;
constexpr u32 kStateMethodCtor = 0x029C4A08u;
constexpr u32 kAnimLayoutBaseCtor = 0x02672F04u;
constexpr u32 kAnimBufferCtorBatch = 0x02AFA350u;
constexpr u32 kAnimationCtor = 0x0264FE74u;

constexpr u32 kTailVtableEa = 0x100DF304u;
constexpr u32 kStateFactoryVtableEa = 0x100DF234u;
constexpr u32 kStateBaseVtableEa = 0x100DF214u;
constexpr u32 kStateMethodBaseVtableEa = 0x100DF1BCu;
constexpr u32 kStateMethodVtableEa = 0x100DF1CCu;
constexpr u32 kMulti2DVtableEa = 0x100DF1ECu;
constexpr u32 kStateIdEa = 0x1021B768u;

constexpr u32 kObjectSize = 0xF14u;
constexpr u32 kStateMemberOff = 0x4u;
constexpr u32 kStateMemberSize = 0x24u;
constexpr u32 kLayoutOff = 0x28u;
constexpr u32 kLayoutSize = 0xEC8u;
constexpr u32 kAnimBufOff = 0xE8Cu;
constexpr u32 kAnimCount = 3u;
constexpr u32 kAnimSize = 0x14u;
constexpr u32 kPrefixSize = 0x4u;
constexpr u32 kTrailMemberOff = 0xF00u;
constexpr u32 kTrailMemberSize = 0xCu;

inline void g_st32(u32 ea, u32 value)
{
    decomp::be32(ea) = value;
}

inline void g_st8(u32 ea, u8 value)
{
    *reinterpret_cast<u8*>(static_cast<uintptr_t>(ea)) = value;
}

void* guest_ptr(u32 ea)
{
    return reinterpret_cast<void*>(static_cast<uintptr_t>(ea));
}

}  // namespace

// Address: 0x0264ED44
void* sub_0264ED44(void* placement)
{
    u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(placement));
    if (self_ea == 0u)
    {
        self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(
            decomp::call<void*>(kOperatorNew, kObjectSize)));
        if (self_ea == 0u)
            return nullptr;
    }

    g_st32(self_ea + 0xF10u, kTailVtableEa);

    if (self_ea == 0u)
        decomp::call<void*>(kOperatorNew, kPrefixSize);

    u32 state_ea = self_ea + kStateMemberOff;
    if (state_ea == 0u)
    {
        state_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(
            decomp::call<void*>(kOperatorNew, kStateMemberSize)));
        if (state_ea == 0u)
            goto construct_layout;
    }

    g_st32(state_ea + 8u, self_ea);
    g_st32(state_ea + 0xCu, 0u);
    g_st32(state_ea + 4u, kStateBaseVtableEa);
    g_st32(state_ea + 0u, kStateFactoryVtableEa);
    g_st32(state_ea + 0x20u, kStateMethodBaseVtableEa);
    decomp::call<void>(
        kStateMethodCtor,
        guest_ptr(state_ea + 0x10u),
        guest_ptr(state_ea),
        guest_ptr(kStateIdEa));
    g_st32(state_ea + 0x20u, kStateMethodVtableEa);

construct_layout:
    u32 layout_ea = self_ea + kLayoutOff;
    if (layout_ea == 0u)
    {
        layout_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(
            decomp::call<void*>(kOperatorNew, kLayoutSize)));
        if (layout_ea == 0u)
            goto clear_flags;
    }

    {
        const u32 anim_ea = layout_ea + kAnimBufOff;
        decomp::call<void>(
            kAnimLayoutBaseCtor, guest_ptr(layout_ea), guest_ptr(anim_ea), static_cast<s32>(kAnimCount));
        g_st32(layout_ea + 0xCu, kMulti2DVtableEa);
        decomp::call<void>(
            kAnimBufferCtorBatch,
            guest_ptr(anim_ea),
            kAnimCount,
            kAnimSize,
            guest_ptr(kAnimationCtor));
    }

clear_flags:
    g_st8(self_ea + 0xEF6u, 0u);
    g_st32(self_ea + 0xEF0u, 0u);
    g_st8(self_ea + 0xEF4u, 0u);
    g_st8(self_ea + 0xEF7u, 0u);
    g_st32(self_ea + 0xEF8u, 0u);
    g_st8(self_ea + 0xEFCu, 0u);
    g_st8(self_ea + 0xEF5u, 0u);

    if (self_ea + kTrailMemberOff == 0u)
        decomp::call<void*>(kOperatorNew, kTrailMemberSize);

    return guest_ptr(self_ea);
}

namespace {

constexpr u32 kCreateLayoutObj = 0x026711C8u;
constexpr u32 kReadResource = 0x02673008u;
constexpr u32 kBuild = 0x02673050u;
constexpr u32 kAnimResRegister = 0x02671C54u;
constexpr u32 kNPaneRegister = 0x02671D3Cu;
constexpr u32 kRegisterGlobalObject = 0x02AFA52Cu;
constexpr u32 kSafeStringArrayDtor = 0x02AFA490u;
constexpr u32 kSafeStringDtor = 0x0264FE4Cu;

constexpr u32 kSafeStringVtableEa = 0x100DF104u;
constexpr u32 kResArchiveNameEa = 0x100DF26Cu;
constexpr u32 kLayoutFileNameEa = 0x100DF274u;
constexpr u32 kPaneNameEa = 0x100DF28Cu;
constexpr u32 kAnimNameTableEa = 0x1021B74Cu;
constexpr u32 kAnimNameTableGuardEa = 0x1021B764u;
constexpr u32 kAnimNameInOutEa = 0x1021B808u;
constexpr u32 kAnimNameLoopEa = 0x1021B810u;
constexpr u32 kAnimNameRotateEa = 0x1021B818u;
constexpr u32 kAnimNameTableDtorChainEa = 0x101D9E54u;

constexpr u32 kInitFrameSize = 0x28u;
constexpr u32 kSafeStringSize = 8u;

}  // namespace

// Address: 0x0264EE90
void sub_0264EE90(void* hook)
{
    const u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(hook));
    const u32 layout_ea = self_ea + kLayoutOff;
    const u32 frame_sp = decomp::guest_gpr(1) - kInitFrameSize;
    const u32 count_ea = frame_sp + 8u;
    const u32 res_name_ea = frame_sp + 0xCu;
    const u32 pane_name_ea = frame_sp + 0x14u;

    decomp::call<void>(kCreateLayoutObj, guest_ptr(layout_ea), nullptr);

    g_st32(res_name_ea + 4u, kSafeStringVtableEa);
    g_st32(res_name_ea, kResArchiveNameEa);
    decomp::call<void>(kReadResource, guest_ptr(layout_ea), guest_ptr(res_name_ea));

    g_st32(res_name_ea + 4u, kSafeStringVtableEa);
    g_st32(res_name_ea, kLayoutFileNameEa);
    decomp::call<void>(
        kBuild, guest_ptr(layout_ea), guest_ptr(res_name_ea), nullptr, nullptr, nullptr);

    if (decomp::be32(kAnimNameTableGuardEa) == 0u)
    {
        const u32 name_inout = decomp::be32(kAnimNameInOutEa);
        const u32 name_loop = decomp::be32(kAnimNameLoopEa);
        const u32 name_rotate = decomp::be32(kAnimNameRotateEa);
        g_st32(kAnimNameTableEa + 4u, kSafeStringVtableEa);
        g_st32(kAnimNameTableEa + 0u, name_inout);
        g_st32(kAnimNameTableEa + 0xCu, kSafeStringVtableEa);
        g_st32(kAnimNameTableEa + 8u, name_loop);
        g_st32(kAnimNameTableGuardEa, 1u);
        g_st32(kAnimNameTableEa + 0x14u, kSafeStringVtableEa);
        g_st32(kAnimNameTableEa + 0x10u, name_rotate);
        decomp::call<void>(kRegisterGlobalObject, guest_ptr(kAnimNameTableDtorChainEa));
    }

    g_st32(count_ea, 3u);
    decomp::call<void>(
        kAnimResRegister, guest_ptr(layout_ea), guest_ptr(kAnimNameTableEa), guest_ptr(count_ea));

    g_st32(pane_name_ea + 4u, kSafeStringVtableEa);
    g_st32(pane_name_ea, kPaneNameEa);
    g_st32(count_ea, 1u);
    decomp::call<void>(
        kNPaneRegister,
        guest_ptr(layout_ea),
        guest_ptr(self_ea),
        guest_ptr(pane_name_ea),
        guest_ptr(count_ea));

    decomp::call<void>(
        kSafeStringArrayDtor,
        guest_ptr(pane_name_ea),
        1u,
        kSafeStringSize,
        guest_ptr(kSafeStringDtor),
        0u,
        0u);
}
