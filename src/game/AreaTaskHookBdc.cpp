#include <game/AreaTaskHookBdc.h>

namespace {

constexpr u32 kOperatorNew = 0x029F1594u;
constexpr u32 kBaseCtor = 0x025BE0A0u;
constexpr u32 kStateMethodCtor = 0x029C4A08u;
constexpr u32 kAnimBufferCtorBatch = 0x02AFA350u;
constexpr u32 kLayoutCtor = 0x025841A4u;

constexpr u32 kDerivedVtableEa = 0x100CBCB0u;
constexpr u32 kStateFactoryVtableEa = 0x100CBA64u;
constexpr u32 kStateBaseVtableEa = 0x100CBA9Cu;
constexpr u32 kStateMethodBaseVtableEa = 0x100CBA24u;
constexpr u32 kStateMethodVtableEa = 0x100CBA34u;
constexpr u32 kStateIdEa = 0x1020FA44u;

constexpr u32 kObjectSize = 0x1FA0u;
constexpr u32 kStateMemberOff = 0x1F4u;
constexpr u32 kStateMemberSize = 0x24u;
constexpr u32 kLayoutArrayOff = 0x254u;
constexpr u32 kLayoutArrayBytes = 0x1D38u;
constexpr u32 kLayoutCount = 2u;
constexpr u32 kLayoutSize = 0xE9Cu;

constexpr u32 kHeapAlloc = 0x029F1630u;
constexpr u32 kAnimLayoutBaseCtor = 0x02672F04u;
constexpr u32 kAnimationCtor = 0x025840F8u;
constexpr u32 kCreateLayoutObj = 0x026711C8u;
constexpr u32 kReadResource = 0x02673008u;
constexpr u32 kBuildLayout = 0x02673050u;
constexpr u32 kAnimResRegister = 0x02671C54u;
constexpr u32 kRegisterStaticDtor = 0x02AFA52Cu;
constexpr u32 kBindCursorAnims = 0x02682ABCu;
constexpr u32 kNPaneRegister = 0x02671D3Cu;
constexpr u32 kPPaneRegister = 0x02671E90u;
constexpr u32 kPaPaneRegister = 0x02672828u;
constexpr u32 kPartsCreateLayoutObj = 0x026731A0u;
constexpr u32 kPaBPaneRegister = 0x026725B8u;
constexpr u32 kPaTPaneRegister = 0x02672544u;

constexpr u32 kSafeStringVtableEa = 0x100CB97Cu;
constexpr u32 kAnimLayoutVtableEa = 0x100CBA44u;
constexpr u32 kArchiveNameEa = 0x100CBAD4u;
constexpr u32 kLayoutFileNameEa = 0x100CBADCu;
constexpr u32 kNameNArea00Ea = 0x100CBAF0u;
constexpr u32 kNameNArea01Ea = 0x100CBAFCu;
constexpr u32 kNameNArea02Ea = 0x100CBB08u;
constexpr u32 kNameNArea03Ea = 0x100CBB14u;
constexpr u32 kNameNGoalArea00Ea = 0x100CBB20u;
constexpr u32 kNamePaStarCoin00Ea = 0x100CBB30u;
constexpr u32 kNamePaCoin00Ea = 0x100CBB40u;
constexpr u32 kNameNBtn00Ea = 0x100CBB4Cu;
constexpr u32 kNameNCameraGuide00Ea = 0x100CBB58u;
constexpr u32 kNameNAreaGuide00Ea = 0x100CBB6Cu;
constexpr u32 kNamePArrow00Ea = 0x100CBB7Cu;
constexpr u32 kNameTNum00Ea = 0x100CBB88u;
constexpr u32 kNameBBtn00Ea = 0x100CBB94u;

constexpr u32 kAnimResTableEa = 0x1020F978u;
constexpr u32 kAnimObjNameTableEa = 0x1020F9B8u;
constexpr u32 kNPaneNameTableEa = 0x1020F9C8u;
constexpr u32 kPPaneNameEa = 0x1020F958u;
constexpr u32 kPartsNameTableEa = 0x1020FA08u;
constexpr u32 kTNumNameEa = 0x1020F960u;
constexpr u32 kBBtnNameEa = 0x1020F968u;
constexpr u32 kOnOffCursorNameEa = 0x1020F970u;

constexpr u32 kSrcInOutEa = 0x1020FA64u;
constexpr u32 kSrcArea5Ea = 0x1020FA6Cu;
constexpr u32 kSrcArea4Ea = 0x1020FA74u;
constexpr u32 kSrcArea3Ea = 0x1020FA7Cu;
constexpr u32 kSrcArea2Ea = 0x1020FA84u;
constexpr u32 kSrcArea1Ea = 0x1020FA8Cu;
constexpr u32 kSrcPointEa = 0x1020FA94u;
constexpr u32 kSrcOnOffCursorEa = 0x1020FA9Cu;
constexpr u32 kSrcInOutAttentionEa = 0x1020FAA4u;

constexpr u32 kFlagAnimResEa = 0x1020FA24u;
constexpr u32 kFlagAnimObjNamesEa = 0x1020FA28u;
constexpr u32 kFlagNPaneNamesEa = 0x1020FA2Cu;
constexpr u32 kFlagPPaneNameEa = 0x1020FA30u;
constexpr u32 kFlagPartsNamesEa = 0x1020FA34u;
constexpr u32 kFlagTNumNameEa = 0x1020FA38u;
constexpr u32 kFlagBBtnNameEa = 0x1020FA3Cu;
constexpr u32 kFlagOnOffCursorEa = 0x1020FA40u;

constexpr u32 kDtorAnimResEa = 0x101D4EACu;
constexpr u32 kDtorAnimObjNamesEa = 0x101D4EB8u;
constexpr u32 kDtorNPaneNamesEa = 0x101D4EC4u;
constexpr u32 kDtorPPaneNameEa = 0x101D4ED0u;
constexpr u32 kDtorPartsNamesEa = 0x101D4EDCu;
constexpr u32 kDtorTNumNameEa = 0x101D4EE8u;
constexpr u32 kDtorBBtnNameEa = 0x101D4EF4u;
constexpr u32 kDtorOnOffCursorEa = 0x101D4F00u;

constexpr u32 kCoinEditLayoutSize = 0xEF0u;
constexpr u32 kAnimBufOff = 0xE8Cu;
constexpr u32 kAnimCount = 5u;
constexpr u32 kAnimSize = 0x14u;
constexpr u32 kCursorBtnMgrOff = 0x14u;
constexpr u32 kAnimObjArrayOff = 0x0Cu;
constexpr u32 kNPaneArrayOff = 0x218u;
constexpr u32 kPPaneOff = 0x238u;
constexpr u32 kTPaneArrayOff = 0x23Cu;
constexpr u32 kPartsPaneArrayOff = 0x244u;
constexpr u32 kBPaneArrayOff = 0x24Cu;
constexpr u32 kPartsLayoutOff = 0x254u;
constexpr u32 kPartsLayoutSize = 0xE9Cu;
constexpr u32 kAnimObjFlagOff = 0xACu;
constexpr u32 kCursorExecStepOff = 0x1Cu;
constexpr u32 kCursorButtonFlagOff = 0x7Cu;
constexpr u32 kInitStackFrame = 0x50u;
constexpr u32 kStackSafeStringOff = 0x10u;
constexpr u32 kStackCountOff = 0x0Cu;
constexpr u32 kStackPartsCountOff = 0x08u;

inline u32 g_ld32(u32 ea)
{
    return decomp::be32(ea);
}

inline void g_st32(u32 ea, u32 value)
{
    decomp::be32(ea) = value;
}

inline void g_st8(u32 ea, u8 value)
{
    *reinterpret_cast<u8*>(static_cast<uintptr_t>(ea)) = value;
}

inline u8 g_ld8(u32 ea)
{
    return *reinterpret_cast<const u8*>(static_cast<uintptr_t>(ea));
}

void* guest_ptr(u32 ea)
{
    return reinterpret_cast<void*>(static_cast<uintptr_t>(ea));
}

void construct_empty_member(u32 self_ea, u32 offset, u32 size)
{
    if (self_ea + offset == 0u)
        decomp::call<void*>(kOperatorNew, size);
}

void write_safe_string(u32 ea, u32 text_ea)
{
    g_st32(ea, text_ea);
    g_st32(ea + 4u, kSafeStringVtableEa);
}

void construct_safe_string_slot(u32 slot_ea, u32 text_ea)
{
    if (slot_ea == 0u)
    {
        slot_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(
            decomp::call<void*>(kOperatorNew, 8u)));
        if (slot_ea == 0u)
            return;
    }
    write_safe_string(slot_ea, text_ea);
}

void write_stack_safe_string(u32 frame_sp, u32 text_ea)
{
    write_safe_string(frame_sp + kStackSafeStringOff, text_ea);
}

void register_anim_res_table()
{
    write_safe_string(kAnimResTableEa + 0x00u, g_ld32(kSrcInOutEa));
    write_safe_string(kAnimResTableEa + 0x08u, g_ld32(kSrcArea5Ea));
    write_safe_string(kAnimResTableEa + 0x10u, g_ld32(kSrcArea4Ea));
    write_safe_string(kAnimResTableEa + 0x18u, g_ld32(kSrcArea3Ea));
    write_safe_string(kAnimResTableEa + 0x20u, g_ld32(kSrcArea2Ea));
    write_safe_string(kAnimResTableEa + 0x28u, g_ld32(kSrcArea1Ea));
    write_safe_string(kAnimResTableEa + 0x30u, g_ld32(kSrcPointEa));
    write_safe_string(kAnimResTableEa + 0x38u, g_ld32(kSrcInOutAttentionEa));
    g_st32(kFlagAnimResEa, 1u);
    decomp::call<void>(kRegisterStaticDtor, guest_ptr(kDtorAnimResEa));
}

void register_anim_obj_names()
{
    g_st32(kFlagAnimObjNamesEa, 1u);
    write_safe_string(kAnimObjNameTableEa, kNamePaStarCoin00Ea);
    construct_safe_string_slot(kAnimObjNameTableEa + 8u, kNamePaCoin00Ea);
    decomp::call<void>(kRegisterStaticDtor, guest_ptr(kDtorAnimObjNamesEa));
}

void register_npane_names()
{
    g_st32(kFlagNPaneNamesEa, 1u);
    write_safe_string(kNPaneNameTableEa, kNameNBtn00Ea);
    construct_safe_string_slot(kNPaneNameTableEa + 0x08u, kNameNCameraGuide00Ea);
    construct_safe_string_slot(kNPaneNameTableEa + 0x10u, kNameNAreaGuide00Ea);
    construct_safe_string_slot(kNPaneNameTableEa + 0x18u, kNameNArea00Ea);
    construct_safe_string_slot(kNPaneNameTableEa + 0x20u, kNameNArea01Ea);
    construct_safe_string_slot(kNPaneNameTableEa + 0x28u, kNameNArea02Ea);
    construct_safe_string_slot(kNPaneNameTableEa + 0x30u, kNameNArea03Ea);
    construct_safe_string_slot(kNPaneNameTableEa + 0x38u, kNameNGoalArea00Ea);
    decomp::call<void>(kRegisterStaticDtor, guest_ptr(kDtorNPaneNamesEa));
}

void register_ppane_name()
{
    g_st32(kFlagPPaneNameEa, 1u);
    write_safe_string(kPPaneNameEa, kNamePArrow00Ea);
    decomp::call<void>(kRegisterStaticDtor, guest_ptr(kDtorPPaneNameEa));
}

void register_parts_names()
{
    g_st32(kFlagPartsNamesEa, 1u);
    write_safe_string(kPartsNameTableEa, kNamePaStarCoin00Ea);
    construct_safe_string_slot(kPartsNameTableEa + 8u, kNamePaCoin00Ea);
    decomp::call<void>(kRegisterStaticDtor, guest_ptr(kDtorPartsNamesEa));
}

void register_tnum_name()
{
    g_st32(kFlagTNumNameEa, 1u);
    write_safe_string(kTNumNameEa, kNameTNum00Ea);
    decomp::call<void>(kRegisterStaticDtor, guest_ptr(kDtorTNumNameEa));
}

void register_bbtn_name()
{
    g_st32(kFlagBBtnNameEa, 1u);
    write_safe_string(kBBtnNameEa, kNameBBtn00Ea);
    decomp::call<void>(kRegisterStaticDtor, guest_ptr(kDtorBBtnNameEa));
}

void register_onoff_cursor_name()
{
    write_safe_string(kOnOffCursorNameEa, g_ld32(kSrcOnOffCursorEa));
    g_st32(kFlagOnOffCursorEa, 1u);
    decomp::call<void>(kRegisterStaticDtor, guest_ptr(kDtorOnOffCursorEa));
}

}  // namespace

// Address: 0x02582BF8
void* sub_02582BF8(void* placement)
{
    u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(placement));
    if (self_ea == 0u)
    {
        self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(
            decomp::call<void*>(kOperatorNew, kObjectSize)));
        if (self_ea == 0u)
            return nullptr;
    }

    decomp::call<void>(kBaseCtor, guest_ptr(self_ea));

    g_st32(self_ea + 0x1F0u, 0u);
    g_st32(self_ea + 0x1E8u, kDerivedVtableEa);
    g_st32(self_ea + 0x1ECu, 0u);

    u32 state_ea = self_ea + kStateMemberOff;
    if (state_ea == 0u)
    {
        state_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(
            decomp::call<void*>(kOperatorNew, kStateMemberSize)));
        if (state_ea == 0u)
            goto construct_members;
    }

    g_st32(state_ea + 8u, self_ea);
    g_st32(state_ea + 0xCu, 0u);
    g_st32(state_ea + 4u, kStateFactoryVtableEa);
    g_st32(state_ea + 0u, kStateBaseVtableEa);
    g_st32(state_ea + 0x20u, kStateMethodBaseVtableEa);
    decomp::call<void>(
        kStateMethodCtor,
        guest_ptr(state_ea + 0x10u),
        guest_ptr(state_ea),
        guest_ptr(kStateIdEa));
    g_st32(state_ea + 0x20u, kStateMethodVtableEa);

construct_members:
    construct_empty_member(self_ea, 0x218u, 0x20u);
    construct_empty_member(self_ea, 0x238u, 0x4u);
    construct_empty_member(self_ea, 0x23Cu, 0x8u);
    construct_empty_member(self_ea, 0x244u, 0x8u);
    construct_empty_member(self_ea, 0x24Cu, 0x8u);

    u32 layouts_ea = self_ea + kLayoutArrayOff;
    if (layouts_ea == 0u)
    {
        layouts_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(
            decomp::call<void*>(kOperatorNew, kLayoutArrayBytes)));
        if (layouts_ea == 0u)
            goto clear_tail;
    }

    decomp::call<void>(
        kAnimBufferCtorBatch,
        guest_ptr(layouts_ea),
        kLayoutCount,
        kLayoutSize,
        guest_ptr(kLayoutCtor));

clear_tail:
    g_st8(self_ea + 0x1F8Cu, 0u);
    g_st32(self_ea + 0x1F9Cu, 0u);
    g_st8(self_ea + 0x1F94u, 1u);
    g_st32(self_ea + 0x1F98u, 0u);
    g_st32(self_ea + 0x1F90u, 0u);
    g_st8(self_ea + 0x1F95u, 0u);

    return guest_ptr(self_ea);
}

// Address: 0x02582D64
void sub_02582D64(void* hook)
{
    const u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(hook));
    const u32 frame_sp = decomp::guest_gpr(1) - kInitStackFrame;

    u32 layout_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(
        decomp::call<void*>(kOperatorNew, kCoinEditLayoutSize)));
    if (layout_ea != 0u)
    {
        decomp::call<void>(
            kAnimLayoutBaseCtor,
            guest_ptr(layout_ea),
            guest_ptr(layout_ea + kAnimBufOff),
            static_cast<s32>(kAnimCount));
        g_st32(layout_ea + 0xCu, kAnimLayoutVtableEa);
        decomp::call<void>(
            kAnimBufferCtorBatch,
            guest_ptr(layout_ea + kAnimBufOff),
            kAnimCount,
            kAnimSize,
            guest_ptr(kAnimationCtor));
    }

    g_st32(self_ea, layout_ea);
    decomp::call<void>(kCreateLayoutObj, guest_ptr(layout_ea), 0u);

    layout_ea = g_ld32(self_ea);
    write_stack_safe_string(frame_sp, kArchiveNameEa);
    decomp::call<void>(
        kReadResource, guest_ptr(layout_ea), guest_ptr(frame_sp + kStackSafeStringOff));

    layout_ea = g_ld32(self_ea);
    write_stack_safe_string(frame_sp, kLayoutFileNameEa);
    decomp::call<void>(
        kBuildLayout,
        guest_ptr(layout_ea),
        guest_ptr(frame_sp + kStackSafeStringOff),
        guest_ptr(self_ea + kCursorBtnMgrOff),
        0u,
        0u);

    if (g_ld32(kFlagAnimResEa) == 0u)
        register_anim_res_table();

    layout_ea = g_ld32(self_ea);
    g_st32(frame_sp + kStackCountOff, 8u);
    decomp::call<void>(
        kAnimResRegister,
        guest_ptr(layout_ea),
        guest_ptr(kAnimResTableEa),
        guest_ptr(frame_sp + kStackCountOff));

    u32 anim_objs_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(
        decomp::call<void*>(kHeapAlloc, 8u)));
    g_st32(self_ea + kAnimObjArrayOff, anim_objs_ea);

    if (g_ld32(kFlagAnimObjNamesEa) == 0u)
        register_anim_obj_names();

    decomp::call<void>(
        kBindCursorAnims,
        guest_ptr(self_ea + kCursorBtnMgrOff),
        guest_ptr(g_ld32(self_ea + kAnimObjArrayOff)),
        guest_ptr(kAnimObjNameTableEa),
        2u);

    for (u32 index = 0; index < 2u; ++index)
    {
        const u32 anim_obj_ea = g_ld32(g_ld32(self_ea + kAnimObjArrayOff) + index * 4u);
        g_st8(anim_obj_ea + kAnimObjFlagOff, 0u);
    }

    if (g_ld32(kFlagNPaneNamesEa) == 0u)
        register_npane_names();

    layout_ea = g_ld32(self_ea);
    g_st32(frame_sp + kStackCountOff, 8u);
    decomp::call<void>(
        kNPaneRegister,
        guest_ptr(layout_ea),
        guest_ptr(self_ea + kNPaneArrayOff),
        guest_ptr(kNPaneNameTableEa),
        guest_ptr(frame_sp + kStackCountOff));

    if (g_ld32(kFlagPPaneNameEa) == 0u)
        register_ppane_name();

    layout_ea = g_ld32(self_ea);
    g_st32(frame_sp + kStackCountOff, 1u);
    decomp::call<void>(
        kPPaneRegister,
        guest_ptr(layout_ea),
        guest_ptr(self_ea + kPPaneOff),
        guest_ptr(kPPaneNameEa),
        guest_ptr(frame_sp + kStackCountOff));

    if (g_ld32(kFlagPartsNamesEa) == 0u)
        register_parts_names();
    if (g_ld32(kFlagTNumNameEa) == 0u)
        register_tnum_name();

    layout_ea = g_ld32(self_ea);
    g_st32(frame_sp + kStackCountOff, 2u);
    decomp::call<void>(
        kPaPaneRegister,
        guest_ptr(layout_ea),
        guest_ptr(self_ea + kPartsPaneArrayOff),
        guest_ptr(kPartsNameTableEa),
        guest_ptr(frame_sp + kStackCountOff));

    for (u32 index = 0; index < 2u; ++index)
    {
        const u32 parts_ea = self_ea + kPartsLayoutOff + index * kPartsLayoutSize;
        decomp::call<void>(kCreateLayoutObj, guest_ptr(parts_ea), 0u);
        decomp::call<void>(
            kPartsCreateLayoutObj,
            guest_ptr(parts_ea),
            guest_ptr(g_ld32(self_ea)),
            guest_ptr(kPartsNameTableEa + index * 8u));
        if (g_ld32(kFlagOnOffCursorEa) == 0u)
            register_onoff_cursor_name();
        g_st32(frame_sp + kStackPartsCountOff, 1u);
        decomp::call<void>(
            kAnimResRegister,
            guest_ptr(parts_ea),
            guest_ptr(kOnOffCursorNameEa),
            guest_ptr(frame_sp + kStackPartsCountOff));
    }

    if (g_ld32(kFlagBBtnNameEa) == 0u)
        register_bbtn_name();

    layout_ea = g_ld32(self_ea);
    g_st32(frame_sp + kStackCountOff, 1u);
    decomp::call<void>(
        kPaBPaneRegister,
        guest_ptr(layout_ea),
        guest_ptr(self_ea + kBPaneArrayOff),
        guest_ptr(kPartsNameTableEa),
        guest_ptr(kBBtnNameEa),
        guest_ptr(frame_sp + kStackCountOff));
    decomp::call<void>(
        kPaBPaneRegister,
        guest_ptr(layout_ea),
        guest_ptr(self_ea + kBPaneArrayOff + 4u),
        guest_ptr(kPartsNameTableEa + 8u),
        guest_ptr(kBBtnNameEa),
        guest_ptr(frame_sp + kStackCountOff));
    decomp::call<void>(
        kPaTPaneRegister,
        guest_ptr(g_ld32(self_ea)),
        guest_ptr(self_ea + kTPaneArrayOff),
        guest_ptr(kPartsNameTableEa + 8u),
        guest_ptr(kTNumNameEa),
        guest_ptr(frame_sp + kStackCountOff));
    decomp::call<void>(
        kPaTPaneRegister,
        guest_ptr(g_ld32(self_ea)),
        guest_ptr(self_ea + kTPaneArrayOff + 4u),
        guest_ptr(kPartsNameTableEa),
        guest_ptr(kTNumNameEa),
        guest_ptr(frame_sp + kStackCountOff));
}

// Address: 0x02583E04
u32 sub_02583E04(void* hook)
{
    const u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(hook));
    const u32 exec_step = g_ld32(self_ea + kCursorExecStepOff);
    if (exec_step == 0u)
        return 1u;
    if (exec_step != 1u)
        return 0u;

    const u32 buttons_ea = g_ld32(self_ea + kAnimObjArrayOff);
    if (g_ld8(g_ld32(buttons_ea + 4u) + kCursorButtonFlagOff) != 0u)
        return 0u;
    if (g_ld8(g_ld32(buttons_ea) + kCursorButtonFlagOff) != 0u)
        return 0u;
    return 1u;
}
