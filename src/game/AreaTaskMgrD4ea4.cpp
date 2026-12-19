#include <game/AreaTaskMgrD4ea4.h>

namespace {

constexpr u32 kSInstanceEa = 0x101D4EA4u;
constexpr u32 kStaticDisposerEa = 0x101D4EA8u;
constexpr u32 kOperatorNewHeap = 0x029F18DCu;
constexpr u32 kIDisposerCtor = 0x02A0A2FCu;
constexpr u32 kMgrCtor = 0x0257FD40u;
constexpr u32 kSingletonDisposerVtbl = 0x100CB944u;
constexpr u32 kObjectSize = 0x9490u;
constexpr u32 kDisposerOff = 0x1ECu;

constexpr u32 kBaseCtor = 0x025BE0A0u;
constexpr u32 kStateMethodCtor = 0x029C4A08u;
constexpr u32 kLayoutCtor = 0x02582780u;
constexpr u32 kDerivedVtableEa = 0x100CB954u;
constexpr u32 kStateFactoryVtableEa = 0x100CB6FCu;
constexpr u32 kStateBaseVtableEa = 0x100CB6DCu;
constexpr u32 kStateMethodBaseVtableEa = 0x100CB684u;
constexpr u32 kStateMethodVtableEa = 0x100CB694u;
constexpr u32 kStateIdEa = 0x1020F7D8u;
constexpr u32 kStateMemberOff = 0x1FCu;
constexpr u32 kStateMemberSize = 0x24u;
constexpr u32 kLayoutArrayBytes = 0x9218u;
constexpr u32 kLayoutCount = 10u;

constexpr u32 kCourseTaskInstanceEa = 0x101D15F0u;
constexpr u32 kCourseTaskPlayerModeOff = 0x280u;
constexpr u32 kCourseTaskPlayerModeSpecial = 3u;
constexpr u32 kSkipByteOff = 0x1E4u;

constexpr u32 kOperatorNew = 0x029F1594u;
constexpr u32 kHeapAlloc = 0x029F1630u;
constexpr u32 kAnimLayoutBaseCtor = 0x02672F04u;
constexpr u32 kAnimBufferCtorBatch = 0x02AFA350u;
constexpr u32 kAnimationCtor = 0x02582660u;
constexpr u32 kCreateLayoutObj = 0x026711C8u;
constexpr u32 kReadResource = 0x02673008u;
constexpr u32 kBuildLayout = 0x02673050u;
constexpr u32 kAnimResRegister = 0x02671C54u;
constexpr u32 kRegisterStaticDtor = 0x02AFA52Cu;
constexpr u32 kBindCursorAnims = 0x02682ABCu;
constexpr u32 kNPaneRegister = 0x02671D3Cu;
constexpr u32 kPPaneRegister = 0x02671E90u;
constexpr u32 kPaPaneRegister = 0x02672828u;
constexpr u32 kPaBPaneRegister = 0x026725B8u;
constexpr u32 kPartsCreateLayoutObj = 0x026731A0u;

constexpr u32 kSafeStringVtableEa = 0x100CB5DCu;
constexpr u32 kAnimLayoutVtableEa = 0x100CB6A4u;
constexpr u32 kArchiveNameEa = 0x100CB734u;
constexpr u32 kLayoutFileNameEa = 0x100CB780u;
constexpr u32 kNamePaReset00Ea = 0x100CB73Cu;
constexpr u32 kNamePScreen00Ea = 0x100CB748u;
constexpr u32 kNamePScreen01Ea = 0x100CB754u;
constexpr u32 kNamePaMenuOpenBtn00Ea = 0x100CB760u;
constexpr u32 kNamePaEnd00Ea = 0x100CB774u;
constexpr u32 kNamePaArea00Ea = 0x100CB794u;
constexpr u32 kNamePaArea01Ea = 0x100CB7A0u;
constexpr u32 kNamePaArea02Ea = 0x100CB7ACu;
constexpr u32 kNamePaArea03Ea = 0x100CB7B8u;
constexpr u32 kNamePaGoalArea00Ea = 0x100CB7C4u;
constexpr u32 kNamePaMenuCloseBtn00Ea = 0x100CB7D4u;
constexpr u32 kNamePaSave00Ea = 0x100CB7E8u;
constexpr u32 kNameNAll00Ea = 0x100CB7F4u;
constexpr u32 kNameNBar00Ea = 0x100CB800u;
constexpr u32 kNameNBtn00Ea = 0x100CB80Cu;
constexpr u32 kNameBBtn00Ea = 0x100CB818u;

constexpr u32 kBBtnNameEa = 0x1020F6A0u;
constexpr u32 kLoopAnimNameEa = 0x1020F6A8u;
constexpr u32 kAnimResTableEa = 0x1020F6B0u;
constexpr u32 kNPaneNameTableEa = 0x1020F6E8u;
constexpr u32 kPPaneNameTableEa = 0x1020F700u;
constexpr u32 kAnimObjNameTableEa = 0x1020F71Cu;
constexpr u32 kPartsNameTableEa = 0x1020F76Cu;

constexpr u32 kFlagAnimResEa = 0x1020F7BCu;
constexpr u32 kFlagAnimObjNamesEa = 0x1020F7C0u;
constexpr u32 kFlagNPaneNamesEa = 0x1020F7C4u;
constexpr u32 kFlagPPaneNamesEa = 0x1020F7C8u;
constexpr u32 kFlagPartsNamesEa = 0x1020F7CCu;
constexpr u32 kFlagBBtnNameEa = 0x1020F7D0u;
constexpr u32 kFlagLoopAnimNameEa = 0x1020F7D4u;

constexpr u32 kSrcOpenEa = 0x1020F918u;
constexpr u32 kSrcCloseEa = 0x1020F920u;
constexpr u32 kSrcArea1Ea = 0x1020F928u;
constexpr u32 kSrcArea2Ea = 0x1020F930u;
constexpr u32 kSrcArea3Ea = 0x1020F938u;
constexpr u32 kSrcArea4Ea = 0x1020F940u;
constexpr u32 kSrcArea5Ea = 0x1020F948u;
constexpr u32 kSrcLoopEa = 0x1020F950u;

constexpr u32 kDtorAnimResEa = 0x101D4D78u;
constexpr u32 kDtorAnimObjNamesEa = 0x101D4D84u;
constexpr u32 kDtorNPaneNamesEa = 0x101D4D90u;
constexpr u32 kDtorPPaneNamesEa = 0x101D4D9Cu;
constexpr u32 kDtorPartsNamesEa = 0x101D4DA8u;
constexpr u32 kDtorBBtnNameEa = 0x101D4DB4u;
constexpr u32 kDtorLoopAnimNameEa = 0x101D4DC0u;

constexpr u32 kMenuLayoutSize = 0xEB4u;
constexpr u32 kAnimBufOff = 0xE8Cu;
constexpr u32 kAnimCount = 2u;
constexpr u32 kAnimSize = 0x14u;
constexpr u32 kCursorBtnMgrOff = 0x14u;
constexpr u32 kAnimObjArrayOff = 0x0Cu;
constexpr u32 kAnimObjCount = 10u;
constexpr u32 kAnimObjBytes = 0x28u;
constexpr u32 kAnimObjFlagOff = 0xACu;
constexpr u32 kNPaneArrayOff = 0x220u;
constexpr u32 kPPaneArrayOff = 0x22Cu;
constexpr u32 kPartsPaneArrayOff = 0x234u;
constexpr u32 kBPaneOff = 0x25Cu;
constexpr u32 kPartsLayoutOff = 0x274u;
constexpr u32 kPartsLayoutSize = 0xE9Cu;
constexpr u32 kPartsLayoutInitCount = 5u;
constexpr u32 kInitStackFrame = 0x48u;
constexpr u32 kStackPartsCountOff = 0x08u;
constexpr u32 kStackCountOff = 0x0Cu;
constexpr u32 kStackSafeStringOff = 0x10u;

constexpr u32 kAreaTaskInstanceEa = 0x101D1598u;
constexpr u32 kAreaTaskHookBdcOff = 0xBDCu;
constexpr u32 kCourseTaskFlagsOff = 0x590u;
constexpr u32 kCourseTaskFlagBit2 = 4u;
constexpr u32 kCourseTaskFlagBits23 = 0xCu;
constexpr u32 kStateMethodOff = 0x20Cu;
constexpr u32 kActiveFlagOff = 0x260u;
constexpr u32 kBusyFlagOff = 0x262u;
constexpr u32 kTailFlagOff = 0x948Du;
constexpr u32 kHookReadyFlagOff = 0x1F94u;
constexpr u32 kLayoutAnimLayer = 0xEu;
constexpr u32 kStateIdVtableOff = 4u;
constexpr u32 kStateIdNumberSlotOff = 0x14u;

constexpr u32 kExecuteStateMethod = 0x029C4A80u;
constexpr u32 kAnimPlay = 0x02672A4Cu;
constexpr u32 kHookReady = 0x02583E04u;
constexpr u32 kBaseCalcHelper = 0x025BE30Cu;
constexpr u32 kGetStateID = 0x029C4B88u;
constexpr u32 kMenuCalcTail = 0x02580A64u;
constexpr u32 kTouchDrcMgrInstanceEa = 0x101E10C0u;
constexpr u32 kTouchDrcSetHit = 0x028975B4u;
constexpr u32 kPartsPaneMenuOpenOff = 0x248u;
constexpr u32 kPaneSizeOff = 0x3Cu;
constexpr u32 kPaneGlbMtxOff = 0x48u;
constexpr u32 kGlbMtxBytes = 0x30u;
constexpr u32 kMenuCalcTailFrame = 0x48u;
constexpr u32 kStackTransOff = 0x08u;
constexpr u32 kStackSizeOff = 0x10u;
constexpr u32 kStackMtxOff = 0x18u;
constexpr u32 kMtxTransXOff = 0x0Cu;
constexpr u32 kMtxTransYOff = 0x1Cu;

inline u32 g_ld32(u32 ea)
{
    return decomp::be32(ea);
}

inline void g_st32(u32 ea, u32 value)
{
    decomp::be32(ea) = value;
}

inline u8 g_ld8(u32 ea)
{
    return *reinterpret_cast<const u8*>(static_cast<uintptr_t>(ea));
}

inline void g_st8(u32 ea, u8 value)
{
    *reinterpret_cast<u8*>(static_cast<uintptr_t>(ea)) = value;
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

u32 state_id_number(u32 state_id_ea)
{
    const u32 vtable_ea = g_ld32(state_id_ea + kStateIdVtableOff);
    const u32 number_fn = g_ld32(vtable_ea + kStateIdNumberSlotOff);
    return decomp::call<u32>(number_fn, guest_ptr(state_id_ea));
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
    write_safe_string(kAnimResTableEa + 0x00u, g_ld32(kSrcOpenEa));
    write_safe_string(kAnimResTableEa + 0x08u, g_ld32(kSrcCloseEa));
    write_safe_string(kAnimResTableEa + 0x10u, g_ld32(kSrcArea1Ea));
    write_safe_string(kAnimResTableEa + 0x18u, g_ld32(kSrcArea2Ea));
    write_safe_string(kAnimResTableEa + 0x20u, g_ld32(kSrcArea3Ea));
    write_safe_string(kAnimResTableEa + 0x28u, g_ld32(kSrcArea4Ea));
    write_safe_string(kAnimResTableEa + 0x30u, g_ld32(kSrcArea5Ea));
    g_st32(kFlagAnimResEa, 1u);
    decomp::call<void>(kRegisterStaticDtor, guest_ptr(kDtorAnimResEa));
}

void register_area_part_names(u32 table_ea, u32 dtor_ea, u32 flag_ea)
{
    g_st32(flag_ea, 1u);
    write_safe_string(table_ea, kNamePaArea00Ea);
    construct_safe_string_slot(table_ea + 0x08u, kNamePaArea01Ea);
    construct_safe_string_slot(table_ea + 0x10u, kNamePaArea02Ea);
    construct_safe_string_slot(table_ea + 0x18u, kNamePaArea03Ea);
    construct_safe_string_slot(table_ea + 0x20u, kNamePaGoalArea00Ea);
    construct_safe_string_slot(table_ea + 0x28u, kNamePaMenuOpenBtn00Ea);
    construct_safe_string_slot(table_ea + 0x30u, kNamePaMenuCloseBtn00Ea);
    construct_safe_string_slot(table_ea + 0x38u, kNamePaReset00Ea);
    construct_safe_string_slot(table_ea + 0x40u, kNamePaSave00Ea);
    construct_safe_string_slot(table_ea + 0x48u, kNamePaEnd00Ea);
    decomp::call<void>(kRegisterStaticDtor, guest_ptr(dtor_ea));
}

void register_npane_names()
{
    g_st32(kFlagNPaneNamesEa, 1u);
    write_safe_string(kNPaneNameTableEa, kNameNAll00Ea);
    construct_safe_string_slot(kNPaneNameTableEa + 0x08u, kNameNBar00Ea);
    construct_safe_string_slot(kNPaneNameTableEa + 0x10u, kNameNBtn00Ea);
    decomp::call<void>(kRegisterStaticDtor, guest_ptr(kDtorNPaneNamesEa));
}

void register_ppane_names()
{
    g_st32(kFlagPPaneNamesEa, 1u);
    write_safe_string(kPPaneNameTableEa, kNamePScreen00Ea);
    construct_safe_string_slot(kPPaneNameTableEa + 0x08u, kNamePScreen01Ea);
    decomp::call<void>(kRegisterStaticDtor, guest_ptr(kDtorPPaneNamesEa));
}

void register_bbtn_name()
{
    write_safe_string(kBBtnNameEa, kNameBBtn00Ea);
    g_st32(kFlagBBtnNameEa, 1u);
    decomp::call<void>(kRegisterStaticDtor, guest_ptr(kDtorBBtnNameEa));
}

void register_loop_anim_name()
{
    write_safe_string(kLoopAnimNameEa, g_ld32(kSrcLoopEa));
    g_st32(kFlagLoopAnimNameEa, 1u);
    decomp::call<void>(kRegisterStaticDtor, guest_ptr(kDtorLoopAnimNameEa));
}

}  // namespace

// Address: 0x0257FD40
void* sub_0257FD40(void* placement)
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
    g_st32(self_ea + 0x1E8u, kDerivedVtableEa);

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
    g_st32(state_ea + 4u, kStateBaseVtableEa);
    g_st32(state_ea + 0u, kStateFactoryVtableEa);
    g_st32(state_ea + 0x20u, kStateMethodBaseVtableEa);
    decomp::call<void>(
        kStateMethodCtor,
        guest_ptr(state_ea + 0x10u),
        guest_ptr(state_ea),
        guest_ptr(kStateIdEa));
    g_st32(state_ea + 0x20u, kStateMethodVtableEa);

construct_members:
    construct_empty_member(self_ea, 0x220u, 0x0Cu);
    construct_empty_member(self_ea, 0x22Cu, 0x08u);
    construct_empty_member(self_ea, 0x234u, 0x28u);
    construct_empty_member(self_ea, 0x25Cu, 0x04u);

    g_st8(self_ea + 0x267u, 0u);
    g_st8(self_ea + 0x262u, 0u);
    g_st8(self_ea + 0x260u, 1u);
    g_st8(self_ea + 0x265u, 0u);

    u32 layouts_ea = self_ea + kPartsLayoutOff;
    g_st8(self_ea + 0x270u, 0u);
    g_st8(self_ea + 0x266u, 0u);
    g_st8(self_ea + 0x264u, 0u);
    g_st8(self_ea + 0x261u, 0u);
    g_st8(self_ea + 0x263u, 0u);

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
        kPartsLayoutSize,
        guest_ptr(kLayoutCtor));

clear_tail:
    g_st8(self_ea + kLayoutArrayBytes + 0x275u, 0u);
    g_st8(self_ea + kLayoutArrayBytes + 0x274u, 0u);
    return guest_ptr(self_ea);
}

// Address: 0x0257FEBC
void* sub_0257FEBC(void* heap)
{
    const u32 existing = decomp::be32(kSInstanceEa);
    if (existing != 0)
        return guest_ptr(existing);

    void* const allocated =
        decomp::call<void*>(kOperatorNewHeap, kObjectSize, heap, 4u);
    const u32 allocated_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(allocated));
    const u32 disposer_ea = allocated_ea + kDisposerOff;

    if (disposer_ea != 0)
    {
        decomp::call<void>(kIDisposerCtor, guest_ptr(disposer_ea));
        decomp::be32(disposer_ea + 0xCu) = kSingletonDisposerVtbl;
    }

    decomp::be32(kStaticDisposerEa) = disposer_ea;

    u32 constructed_ea = allocated_ea;
    if (allocated_ea != 0)
        constructed_ea = static_cast<u32>(
            reinterpret_cast<uintptr_t>(decomp::call<void*>(kMgrCtor, allocated)));

    decomp::be32(kSInstanceEa) = constructed_ea;
    return guest_ptr(constructed_ea);
}

// Address: 0x0257FFC0
void sub_0257FFC0(void* mgr)
{
    const u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(mgr));
    const u32 course_task_ea = g_ld32(kCourseTaskInstanceEa);
    if (g_ld32(course_task_ea + kCourseTaskPlayerModeOff) != kCourseTaskPlayerModeSpecial)
    {
        g_st8(self_ea + kSkipByteOff, 1u);
        return;
    }

    g_st8(self_ea + kSkipByteOff, 0u);

    const u32 frame_sp = decomp::guest_gpr(1) - kInitStackFrame;

    u32 layout_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(
        decomp::call<void*>(kOperatorNew, kMenuLayoutSize)));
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
    g_st32(frame_sp + kStackCountOff, 7u);
    decomp::call<void>(
        kAnimResRegister,
        guest_ptr(layout_ea),
        guest_ptr(kAnimResTableEa),
        guest_ptr(frame_sp + kStackCountOff));

    const u32 anim_objs_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(
        decomp::call<void*>(kHeapAlloc, kAnimObjBytes)));
    g_st32(self_ea + kAnimObjArrayOff, anim_objs_ea);

    if (g_ld32(kFlagAnimObjNamesEa) == 0u)
        register_area_part_names(kAnimObjNameTableEa, kDtorAnimObjNamesEa, kFlagAnimObjNamesEa);

    decomp::call<void>(
        kBindCursorAnims,
        guest_ptr(self_ea + kCursorBtnMgrOff),
        guest_ptr(g_ld32(self_ea + kAnimObjArrayOff)),
        guest_ptr(kAnimObjNameTableEa),
        kAnimObjCount);

    for (u32 index = 0; index < kAnimObjCount; ++index)
    {
        const u32 anim_obj_ea = g_ld32(g_ld32(self_ea + kAnimObjArrayOff) + index * 4u);
        g_st8(anim_obj_ea + kAnimObjFlagOff, 0u);
    }

    if (g_ld32(kFlagNPaneNamesEa) == 0u)
        register_npane_names();

    layout_ea = g_ld32(self_ea);
    g_st32(frame_sp + kStackCountOff, 3u);
    decomp::call<void>(
        kNPaneRegister,
        guest_ptr(layout_ea),
        guest_ptr(self_ea + kNPaneArrayOff),
        guest_ptr(kNPaneNameTableEa),
        guest_ptr(frame_sp + kStackCountOff));

    if (g_ld32(kFlagPPaneNamesEa) == 0u)
        register_ppane_names();

    layout_ea = g_ld32(self_ea);
    g_st32(frame_sp + kStackCountOff, 2u);
    decomp::call<void>(
        kPPaneRegister,
        guest_ptr(layout_ea),
        guest_ptr(self_ea + kPPaneArrayOff),
        guest_ptr(kPPaneNameTableEa),
        guest_ptr(frame_sp + kStackCountOff));

    if (g_ld32(kFlagPartsNamesEa) == 0u)
        register_area_part_names(kPartsNameTableEa, kDtorPartsNamesEa, kFlagPartsNamesEa);

    layout_ea = g_ld32(self_ea);
    g_st32(frame_sp + kStackCountOff, 10u);
    decomp::call<void>(
        kPaPaneRegister,
        guest_ptr(layout_ea),
        guest_ptr(self_ea + kPartsPaneArrayOff),
        guest_ptr(kPartsNameTableEa),
        guest_ptr(frame_sp + kStackCountOff));

    if (g_ld32(kFlagBBtnNameEa) == 0u)
        register_bbtn_name();

    layout_ea = g_ld32(self_ea);
    g_st32(frame_sp + kStackCountOff, 1u);
    decomp::call<void>(
        kPaBPaneRegister,
        guest_ptr(layout_ea),
        guest_ptr(self_ea + kBPaneOff),
        guest_ptr(kPartsNameTableEa + 0x28u),
        guest_ptr(kBBtnNameEa),
        guest_ptr(frame_sp + kStackCountOff));

    for (u32 index = 0; index < kPartsLayoutInitCount; ++index)
    {
        const u32 parts_ea = self_ea + kPartsLayoutOff + index * kPartsLayoutSize;
        decomp::call<void>(kCreateLayoutObj, guest_ptr(parts_ea), 0u);
        decomp::call<void>(
            kPartsCreateLayoutObj,
            guest_ptr(parts_ea),
            guest_ptr(g_ld32(self_ea)),
            guest_ptr(kPartsNameTableEa + index * 8u));
        if (g_ld32(kFlagLoopAnimNameEa) == 0u)
            register_loop_anim_name();
        g_st32(frame_sp + kStackPartsCountOff, 1u);
        decomp::call<void>(
            kAnimResRegister,
            guest_ptr(parts_ea),
            guest_ptr(kLoopAnimNameEa),
            guest_ptr(frame_sp + kStackPartsCountOff));
    }
}

// Address: 0x02580A64
void sub_02580A64(void* mgr)
{
    const u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(mgr));
    const u32 frame_sp = decomp::guest_gpr(1) - kMenuCalcTailFrame;

    const u32 pane_ea = g_ld32(self_ea + kPartsPaneMenuOpenOff);
    const u32 mtx_src = pane_ea + kPaneGlbMtxOff;
    const u32 mtx_dst = frame_sp + kStackMtxOff;
    if (mtx_src != mtx_dst)
    {
        for (u32 offset = 0; offset < kGlbMtxBytes; offset += 4u)
            g_st32(mtx_dst + offset, g_ld32(mtx_src + offset));
    }

    decomp::bef32(frame_sp + kStackTransOff) = decomp::bef32(mtx_dst + kMtxTransXOff);
    decomp::bef32(frame_sp + kStackTransOff + 4u) = decomp::bef32(mtx_dst + kMtxTransYOff);

    const u32 b_pane_ea = g_ld32(self_ea + kBPaneOff);
    const u32 touch_mgr_ea = g_ld32(kTouchDrcMgrInstanceEa);
    decomp::bef32(frame_sp + kStackSizeOff) = decomp::bef32(b_pane_ea + kPaneSizeOff);
    decomp::bef32(frame_sp + kStackSizeOff + 4u) = decomp::bef32(b_pane_ea + kPaneSizeOff + 4u);

    decomp::call<void>(
        kTouchDrcSetHit,
        guest_ptr(touch_mgr_ea),
        guest_ptr(frame_sp + kStackTransOff),
        guest_ptr(frame_sp + kStackSizeOff),
        0u);
}

// Address: 0x02580B04
void sub_02580B04(void* mgr)
{
    const u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(mgr));
    if (g_ld8(self_ea + kSkipByteOff) != 0u)
        return;

    if (g_ld8(self_ea + kActiveFlagOff) != 0u)
    {
        decomp::call<void>(kExecuteStateMethod, guest_ptr(self_ea + kStateMethodOff));
        decomp::call<void>(
            kAnimPlay, guest_ptr(g_ld32(self_ea)), static_cast<s32>(kLayoutAnimLayer), nullptr);
    }

    const u32 course_task_ea = g_ld32(kCourseTaskInstanceEa);
    if ((g_ld32(course_task_ea + kCourseTaskFlagsOff) & kCourseTaskFlagBit2) == 0u)
    {
        const u32 area_task_ea = g_ld32(kAreaTaskInstanceEa);
        const u32 hook_ea = g_ld32(area_task_ea + kAreaTaskHookBdcOff);
        if (decomp::call<u32>(kHookReady, guest_ptr(hook_ea)) != 0u)
            decomp::call<void>(kBaseCalcHelper, guest_ptr(self_ea), 0u, 1u);
    }

    const u32 current_id_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(
        decomp::call<void*>(kGetStateID, guest_ptr(self_ea + kStateMethodOff))));
    const bool same_state =
        state_id_number(current_id_ea) == state_id_number(kStateIdEa);

    const u32 hook_ea = g_ld32(g_ld32(kAreaTaskInstanceEa) + kAreaTaskHookBdcOff);
    if (same_state && g_ld8(self_ea + kTailFlagOff) == 0u && g_ld8(self_ea + kBusyFlagOff) == 0u
        && (g_ld32(g_ld32(kCourseTaskInstanceEa) + kCourseTaskFlagsOff) & kCourseTaskFlagBits23)
            == 0u)
    {
        g_st8(hook_ea + kHookReadyFlagOff, 1u);
    }
    else
    {
        g_st8(hook_ea + kHookReadyFlagOff, 0u);
    }

    decomp::call<void>(kMenuCalcTail, guest_ptr(self_ea));
}
