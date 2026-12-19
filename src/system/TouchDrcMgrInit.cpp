#include <system/TouchDrcMgr.h>

namespace {

constexpr u32 kZeroFloatEa = 0x10157498u;
constexpr u32 kTouchScaleYEa = 0x1015762Cu;
constexpr u32 kTouchScaleXEa = 0x10157630u;

constexpr u32 kTouchVecXOff = 0x10u;
constexpr u32 kTouchVecYOff = 0x14u;
constexpr u32 kTouchWord28Off = 0x28u;
constexpr u32 kTouchFloat4COff = 0x4Cu;
constexpr u32 kTouchFloat50Off = 0x50u;
constexpr u32 kTouchFloat54Off = 0x54u;
constexpr u32 kTouchWord74Off = 0x74u;
constexpr u32 kTouchWord84Off = 0x84u;
constexpr u32 kTouchWord8COff = 0x8Cu;
constexpr u32 kTouchByte90Off = 0x90u;
constexpr u32 kTouchByte92Off = 0x92u;
constexpr u32 kTouchByte93Off = 0x93u;
constexpr u32 kTouchByte97Off = 0x97u;
constexpr u32 kTouchByte9EOff = 0x9Eu;
constexpr u32 kTouchByte9FOff = 0x9Fu;
constexpr u32 kTouchTable68COff = 0x68Cu;
constexpr u32 kTouchWord714Off = 0x714u;
constexpr u32 kTouchWord718Off = 0x718u;

constexpr u32 kTouchTable68CCount = 20u;
constexpr u32 kPlayerTouchSlotCount = 4u;
constexpr u32 kResetPlayerTouchSlot = 0x028938C0u;
constexpr u32 kTouchPlayerRecordOff = 0x61Cu;
constexpr u32 kTouchPlayerRecordStride = 0x1Cu;
constexpr u32 kTouchPlayerWordOff = 0x10u;
constexpr u32 kTouchPlayerFlagOff = 0x18u;
constexpr u32 kTouchPlayerRecordPairCount = 2u;

constexpr u32 kCourseTaskInstanceEa = 0x101D15F0u;
constexpr u32 kCourseTaskPlayerModeOff = 0x280u;
constexpr s32 kCourseTaskPlayerModeSpecial = 3;
constexpr u32 kTouchByte9DOff = 0x9Du;
constexpr u32 kTouchByteA0Off = 0xA0u;
constexpr u32 kSysControllerWrapperOff = 0x7A8u;
constexpr u32 kSub_025141B0 = 0x025141B0u;
constexpr u32 kSub_029F2AA8 = 0x029F2AA8u;
constexpr u32 kWrapperSetupArg = 4u;
constexpr u32 kWrapperMask = 0x3FFFFu;
constexpr u32 kWrapperByteA8 = 0x1Eu;
constexpr u32 kWrapperByteC8 = 5u;

constexpr u32 kControllerMgrInstanceEa = 0x101E7EFCu;
constexpr u32 kGetSysControllerByOrder = 0x0250EB70u;
constexpr u32 kControllerWrapperRegisterWith = 0x029F3F84u;
constexpr u32 kControllerWrapperSetPadConfig = 0x029F3C58u;
constexpr u32 kSysControllerPadConfigEa = 0x100BF690u;
constexpr u32 kSysControllerPadBitMax = 0x12u;
constexpr u32 kCopyRepeatSetting = 1u;
constexpr u32 kStickCrossEmulationOff = 0u;
constexpr u32 kPadRepeatDelaysOff = 0xA8u;
constexpr u32 kPadRepeatPulsesOff = 0xC8u;
constexpr u32 kPadRepeatBlockSize = 0x20u;
constexpr u32 kPadBitMaxOff = 0xF8u;

constexpr u32 kControllerMgrCountOff = 0xDCu;
constexpr u32 kControllerMgrPtrsOff = 0xE4u;
constexpr u32 kSysControllerTypeInfoGuardEa = 0x101E9D40u;
constexpr u32 kSysControllerTypeInfoEa = 0x101EAE78u;
constexpr u32 kSysControllerTypeInfoVtblEa = 0x100BEC54u;
constexpr u32 kControllerRttiVptrOff = 0x158u;
constexpr u32 kCheckDerivedRuntimeTypeInfoSlotOff = 0xCu;

constexpr u32 kControllerWrapperUnregister = 0x029F3DC0u;
constexpr u32 kUnlinkOffsetListNode = 0x029F1A70u;
constexpr u32 kInsertOffsetListNode = 0x029F1A50u;
constexpr u32 kControllerWrapperCopyRepeatSetting = 0x029F3F28u;
constexpr u32 kWrapperControllerOff = 0x140u;
constexpr u32 kControllerWrappersOff = 0x148u;
constexpr u32 kControllerWrapperCountOff = 0x150u;
constexpr u32 kControllerWrapperNodeOff = 0x154u;
constexpr u32 kOsBlockMoveImport = 0xC0D0F722u;
constexpr u32 kPadConfigOff = 0x174u;
constexpr u32 kLeftStickCrossStartBitOff = 0xFCu;
constexpr u32 kRightStickCrossStartBitOff = 0x100u;
constexpr u32 kTouchKeyBitOff = 0x104u;
constexpr u8 kPadIdxTouch = 0x0Fu;
constexpr u8 kPadIdxLeftStickUp = 0x14u;
constexpr u8 kPadIdxRightStickUp = 0x18u;

constexpr u32 kFindResDicNode = 0x02AB10B4u;
constexpr u32 kGetResDicBit = 0x02AB108Cu;
constexpr u32 kResDicNodesOff = 0x8u;
constexpr u32 kResDicRootIdxOff = 0xCu;
constexpr u32 kResDicNodeSize = 0x10u;
constexpr u32 kResDicNodeIdxLeftOff = 0x4u;
constexpr u32 kResDicNodeIdxRightOff = 0x6u;
constexpr u32 kResDicNodeNameOff = 0x8u;
constexpr u32 kResDicNodeDataOff = 0xCu;
constexpr u32 kResNameLenOff = 0x4u;

u32 selfEa(const TouchDrcMgr* self)
{
    return static_cast<u32>(reinterpret_cast<uintptr_t>(self));
}

void guestByte(u32 ea, u8 value)
{
    *reinterpret_cast<u8*>(static_cast<uintptr_t>(ea)) = value;
}

u8 guestLoadByte(u32 ea)
{
    return *reinterpret_cast<const u8*>(static_cast<uintptr_t>(ea));
}

void* guestPtr(u32 ea)
{
    return reinterpret_cast<void*>(static_cast<uintptr_t>(ea));
}

}  // namespace

// Address: 0x02893E64
void TouchDrcMgr::sub_02893E64()
{
    const u32 course_task_ea = decomp::be32(kCourseTaskInstanceEa);
    if (static_cast<s32>(decomp::be32(course_task_ea + kCourseTaskPlayerModeOff)) ==
        kCourseTaskPlayerModeSpecial)
    {
        const u32 self_ea = selfEa(this);
        void* const wrapper = reinterpret_cast<void*>(
            static_cast<uintptr_t>(self_ea + kSysControllerWrapperOff));
        decomp::call<void>(kSub_025141B0, wrapper, kWrapperSetupArg);
        decomp::call<void>(
            kSub_029F2AA8, wrapper, kWrapperMask, kWrapperByteA8, kWrapperByteC8);
        return;
    }

    const u32 self_ea = selfEa(this);
    guestByte(self_ea + kTouchByteA0Off, 0u);
    guestByte(self_ea + kTouchByte9DOff, 0u);
}

// Address: 0x02893EE4
void TouchDrcMgr::initialize()
{
    const u32 self_ea = selfEa(this);
    const f32 zero = decomp::bef32(kZeroFloatEa);

    decomp::bef32(self_ea + kTouchFloat54Off) = decomp::bef32(kTouchScaleXEa);
    decomp::bef32(self_ea + kTouchVecXOff) = zero;
    decomp::bef32(self_ea + kTouchFloat50Off) = decomp::bef32(kTouchScaleYEa);
    decomp::bef32(self_ea + kTouchVecYOff) = zero;

    guestByte(self_ea + kTouchByte9FOff, 0u);
    decomp::be32(self_ea + kTouchWord84Off) = 0u;
    decomp::be32(self_ea + kTouchWord8COff) = 0u;
    guestByte(self_ea + kTouchByte97Off, 0u);
    decomp::be32(self_ea + kTouchWord28Off) = 0u;
    guestByte(self_ea + kTouchByte93Off, 0u);
    guestByte(self_ea + kTouchByte92Off, 0u);
    guestByte(self_ea + kTouchByte9EOff, 0u);
    decomp::be32(self_ea + kTouchWord714Off) = 0u;
    guestByte(self_ea + kTouchByte90Off, 0u);
    decomp::be32(self_ea + kTouchWord718Off) = 0u;
    decomp::be32(self_ea + kTouchWord74Off) = 0u;
    decomp::bef32(self_ea + kTouchFloat4COff) = zero;

    for (u32 slot = 0u; slot < kPlayerTouchSlotCount; ++slot)
        decomp::call<void>(kResetPlayerTouchSlot, this, slot);

    for (u32 index = 0u; index < kTouchTable68CCount; ++index)
        decomp::be32(self_ea + kTouchTable68COff + index * 4u) = 0xFFFFFFFFu;
}

// Address: 0x028938C0
void TouchDrcMgr::sub_028938C0(u32 slot)
{
    const u32 self_ea = selfEa(this);
    const f32 zero = decomp::bef32(kZeroFloatEa);
    const u32 records_ea = self_ea + kTouchPlayerRecordOff;
    const u32 record_ea =
        (slot < kPlayerTouchSlotCount)
            ? records_ea + slot * kTouchPlayerRecordStride
            : records_ea;

    for (u32 index = 0u; index < kTouchPlayerRecordPairCount; ++index)
    {
        guestByte(record_ea + kTouchPlayerFlagOff + index, 0u);
        decomp::be32(record_ea + kTouchPlayerWordOff + index * 4u) = 0xFFFFFFFFu;
        decomp::bef32(record_ea + index * 8u) = zero;
        decomp::bef32(record_ea + index * 8u + 4u) = zero;
    }
}

// Address: 0x025141B0
void sub_025141B0(void* wrapper, u32 controller_id)
{
    const u32 mgr_ea = decomp::be32(kControllerMgrInstanceEa);
    void* const controller = decomp::call<void*>(
        kGetSysControllerByOrder, guestPtr(mgr_ea), controller_id);
    decomp::call<void>(
        kControllerWrapperRegisterWith, wrapper, controller, kCopyRepeatSetting);
    decomp::call<void>(
        kControllerWrapperSetPadConfig, wrapper, kSysControllerPadBitMax,
        guestPtr(kSysControllerPadConfigEa), kStickCrossEmulationOff);
}

// Address: 0x029F2AA8
void sub_029F2AA8(void* wrapper, u32 mask, u8 delay_frame, u8 pulse_frame)
{
    const u32 wrapper_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(wrapper));
    s32 pad_bit_max = static_cast<s32>(decomp::be32(wrapper_ea + kPadBitMaxOff));

    for (s32 bit = 0; bit < pad_bit_max; ++bit)
    {
        if ((mask & (1u << bit)) != 0u)
        {
            guestByte(
                wrapper_ea + kPadRepeatDelaysOff + static_cast<u32>(bit),
                delay_frame);
            guestByte(
                wrapper_ea + kPadRepeatPulsesOff + static_cast<u32>(bit),
                pulse_frame);
            pad_bit_max = static_cast<s32>(decomp::be32(wrapper_ea + kPadBitMaxOff));
        }
    }
}

// Address: 0x0250EB70
void* sub_0250EB70(void* mgr, s32 order)
{
    const u32 mgr_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(mgr));
    u32 controllers_ea = decomp::be32(mgr_ea + kControllerMgrPtrsOff);
    const u32 count = decomp::be32(mgr_ea + kControllerMgrCountOff);
    if (controllers_ea == controllers_ea + count * 4u)
        return nullptr;

    s32 remaining = order;
    for (;;)
    {
        if (decomp::be32(kSysControllerTypeInfoGuardEa) == 0u)
        {
            decomp::be32(kSysControllerTypeInfoGuardEa) = 1u;
            decomp::be32(kSysControllerTypeInfoEa) = kSysControllerTypeInfoVtblEa;
        }

        const u32 controller_ea = decomp::be32(controllers_ea);
        u8 is_sys_controller = 0u;
        if (controller_ea != 0u)
        {
            const u32 vtable_ea = decomp::be32(controller_ea + kControllerRttiVptrOff);
            const u32 check_ea =
                decomp::be32(vtable_ea + kCheckDerivedRuntimeTypeInfoSlotOff);
            if (decomp::call<u32>(
                    check_ea, guestPtr(controller_ea),
                    guestPtr(kSysControllerTypeInfoEa)) != 0u)
            {
                is_sys_controller = 1u;
            }
        }

        is_sys_controller = static_cast<u8>(is_sys_controller & 0xFFu);
        void* matched = nullptr;
        if (is_sys_controller != 0u)
            matched = guestPtr(controller_ea);

        if (matched != nullptr)
        {
            if (remaining == 0)
                return matched;
            remaining -= 1;
        }

        controllers_ea += 4u;
        const u32 live_count = decomp::be32(mgr_ea + kControllerMgrCountOff);
        const u32 live_ptrs = decomp::be32(mgr_ea + kControllerMgrPtrsOff);
        if (controllers_ea == live_ptrs + live_count * 4u)
            break;
    }

    return nullptr;
}

// Address: 0x029F3DC0
void sub_029F3DC0(void* wrapper)
{
    const u32 wrapper_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(wrapper));
    const u32 controller_ea = decomp::be32(wrapper_ea + kWrapperControllerOff);
    if (controller_ea == 0u)
        return;

    const u32 node_off = decomp::be32(controller_ea + kControllerWrapperNodeOff);
    decomp::call<void>(kUnlinkOffsetListNode, guestPtr(wrapper_ea + node_off));
    decomp::be32(controller_ea + kControllerWrapperCountOff) =
        decomp::be32(controller_ea + kControllerWrapperCountOff) - 1u;
    decomp::be32(wrapper_ea + kWrapperControllerOff) = 0u;
}

// Address: 0x029F3F84
void sub_029F3F84(void* wrapper, void* controller, u32 copy_repeat_setting)
{
    decomp::call<void>(kControllerWrapperUnregister, wrapper);

    const u32 wrapper_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(wrapper));
    const u32 controller_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(controller));
    const u32 node_off = decomp::be32(controller_ea + kControllerWrapperNodeOff);
    decomp::call<void>(
        kInsertOffsetListNode, guestPtr(controller_ea + kControllerWrappersOff),
        guestPtr(wrapper_ea + node_off));
    decomp::be32(controller_ea + kControllerWrapperCountOff) =
        decomp::be32(controller_ea + kControllerWrapperCountOff) + 1u;
    decomp::be32(wrapper_ea + kWrapperControllerOff) = controller_ea;

    if (copy_repeat_setting != 0u)
        decomp::call<void>(kControllerWrapperCopyRepeatSetting, wrapper, controller);
}

// Address: 0x029F3F28
void sub_029F3F28(void* wrapper, void* controller)
{
    const u32 wrapper_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(wrapper));
    const u32 controller_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(controller));

    decomp::call<void>(
        kOsBlockMoveImport, guestPtr(wrapper_ea + kPadRepeatDelaysOff),
        guestPtr(controller_ea + kPadRepeatDelaysOff), kPadRepeatBlockSize, 0u);
    decomp::call<void>(
        kOsBlockMoveImport, guestPtr(wrapper_ea + kPadRepeatPulsesOff),
        guestPtr(controller_ea + kPadRepeatPulsesOff), kPadRepeatBlockSize, 0u);
}

// Address: 0x029F3C58
void sub_029F3C58(void* wrapper, s32 pad_bit_max, void* pad_config, u32 enable_stickcross_emulation)
{
    const u32 wrapper_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(wrapper));
    const u32 pad_config_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(pad_config));

    decomp::be32(wrapper_ea + kPadBitMaxOff) = static_cast<u32>(pad_bit_max);
    decomp::call<void>(
        kOsBlockMoveImport, guestPtr(wrapper_ea + kPadConfigOff), guestPtr(pad_config_ea),
        static_cast<u32>(pad_bit_max), 0u);

    decomp::be32(wrapper_ea + kLeftStickCrossStartBitOff) = 0xFFFFFFFFu;
    decomp::be32(wrapper_ea + kRightStickCrossStartBitOff) = 0xFFFFFFFFu;

    if (enable_stickcross_emulation != 0u && pad_bit_max > 0)
    {
        for (s32 index = 0; index < pad_bit_max; ++index)
        {
            const u8 pad_idx = guestLoadByte(pad_config_ea + static_cast<u32>(index));
            if (pad_idx == kPadIdxLeftStickUp)
            {
                decomp::be32(wrapper_ea + kLeftStickCrossStartBitOff) =
                    static_cast<u32>(index);
            }
            else if (pad_idx == kPadIdxRightStickUp)
            {
                decomp::be32(wrapper_ea + kRightStickCrossStartBitOff) =
                    static_cast<u32>(index);
            }
        }
    }

    decomp::be32(wrapper_ea + kTouchKeyBitOff) = 0xFFFFFFFFu;
    if (pad_bit_max > 0)
    {
        for (s32 index = 0; index < pad_bit_max; ++index)
        {
            if (guestLoadByte(pad_config_ea + static_cast<u32>(index)) == kPadIdxTouch)
            {
                decomp::be32(wrapper_ea + kTouchKeyBitOff) = static_cast<u32>(index);
                return;
            }
        }
    }
}

// Address: 0x02AB10B4
void* sub_02AB10B4(void* dic, const void* name, u32 name_len)
{
    const u32 dic_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(dic));
    const u32 name_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(name));
    const u32 nodes_ea = dic_ea + kResDicNodesOff;

    u32 child_idx = decomp::be16(dic_ea + kResDicRootIdxOff);
    u32 parent_ref = decomp::be32(nodes_ea);
    u32 child_ea = nodes_ea + child_idx * kResDicNodeSize;
    u32 child_ref = decomp::be32(child_ea);

    while (parent_ref > child_ref)
    {
        const u32 bit = decomp::call<u32>(kGetResDicBit, name, name_len, child_ref);
        parent_ref = child_ref;
        if (bit != 0u)
            child_idx = decomp::be16(child_ea + kResDicNodeIdxRightOff);
        else
            child_idx = decomp::be16(child_ea + kResDicNodeIdxLeftOff);
        child_ea = nodes_ea + child_idx * kResDicNodeSize;
        child_ref = decomp::be32(child_ea);
    }

    const u32 name_rel = decomp::be32(child_ea + kResDicNodeNameOff);
    if (name_rel == 0u)
        return nullptr;

    const u32 stored_name_ea = child_ea + kResDicNodeNameOff + name_rel;
    if (decomp::be32(stored_name_ea - kResNameLenOff) != name_len)
        return nullptr;

    u32 stored_cursor = stored_name_ea;
    u32 query_cursor = name_ea;
    for (;;)
    {
        const u8 stored_byte = guestLoadByte(stored_cursor);
        const u8 query_byte = guestLoadByte(query_cursor);
        if (stored_byte != query_byte)
            return nullptr;
        if (stored_byte == 0u)
            return guestPtr(child_ea);
        stored_cursor += 1u;
        query_cursor += 1u;
    }
}

// Address: 0x02AB1194
void* sub_02AB1194(void* dic, const void* name)
{
    const u32 dic_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(dic));
    if (dic_ea == 0u)
        return nullptr;

    const u32 name_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(name));
    u32 cursor = name_ea;
    while (guestLoadByte(cursor) != 0u)
        cursor += 1u;
    const u32 name_len = cursor - name_ea;

    const u32 node_ea = decomp::call<u32>(kFindResDicNode, dic, name, name_len);
    if (node_ea == 0u)
        return nullptr;

    const u32 data_off_ea = node_ea + kResDicNodeDataOff;
    const s32 data_rel = static_cast<s32>(decomp::be32(data_off_ea));
    if (data_rel == 0)
        return nullptr;
    return guestPtr(data_off_ea + static_cast<u32>(data_rel));
}
