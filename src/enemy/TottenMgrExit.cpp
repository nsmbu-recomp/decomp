#include <enemy/TottenMgr.h>

namespace {

constexpr u32 kMainGameInstanceEa = 0x101E7D7Cu;
constexpr u32 kCourseTaskInstanceEa = 0x101D15F0u;
constexpr u32 kCourseInfoInstanceEa = 0x101D18ECu;
constexpr u32 kCourseDataInstanceEa = 0x101DB048u;
constexpr u32 kActorMgrInstanceEa = 0x101C30C8u;
constexpr u32 kNabbitProfileIdEa = 0x10004480u;
constexpr u32 kInputMgrInstanceEa = 0x101D2DF8u;
constexpr u32 kApplyFlagObjectEa = 0x101E7D9Cu;
constexpr u32 kBgScrollMgrInstanceEa = 0x101E7C54u;
constexpr u32 kHeapMgrInstanceEa = 0x101E8040u;

constexpr u32 kMainGameSaveByteOff = 0x21DFAu;
constexpr u32 kMainGameSaveByteBOff = 0x21DFBu;
constexpr u32 kCourseTaskPlayerModeOff = 0x280u;
constexpr u32 kCourseInfoWorldNoOff = 0x10u;
constexpr u32 kCourseInfoFileNoOff = 0x12u;
constexpr u32 kCourseInfoNextGotoOff = 0x13u;
constexpr u32 kCourseInfoAreaOff = 0x14u;
constexpr u32 kInputMgrRandomOff = 0x52Cu;
constexpr u32 kApplyFlagByteOff = 0x11u;

constexpr u32 kTottenSlotBaseOff = 0x10u;
constexpr u32 kTottenSlotStride = 8u;
constexpr u32 kTottenSlotMax = 10u;
constexpr u32 kTottenSlotPtrOff = 4u;
constexpr u32 kTottenCountOff = 0x60u;
constexpr u32 kTottenReadyOff = 0x64u;
constexpr u32 kTottenActorOff = 0x68u;
constexpr u32 kTottenField70Off = 0x70u;
constexpr u32 kTottenField74Off = 0x74u;
constexpr u32 kTottenMaskOff = 0x78u;
constexpr u32 kTottenFileOff = 0x7Cu;
constexpr u32 kHeapVtblOff = 0x0Cu;
constexpr u32 kHeapTryAllocSlot = 0x34u;
constexpr u32 kHeapFreeSlot = 0x3Cu;

constexpr u32 kActorPosXOff = 0x6Cu;
constexpr u32 kActorPosYOff = 0x70u;
constexpr u32 kActorPosZOff = 0x74u;

constexpr u32 kScrollScreenWidthOff = 0x68u;
constexpr u32 kScrollScreenHeightOff = 0x6Cu;
constexpr u32 kScrollPlaceScaleOff = 0x100u;
constexpr u32 kScrollNabbitZOff = 0x104u;
constexpr u32 kScrollNabbitXOff = 0x108u;
constexpr u32 kScrollNabbitYOff = 0x10Cu;

constexpr u32 kPlaceFrameSize = 0x20u;
constexpr u32 kRailFillFrameSize = 0x28u;
constexpr u32 kRailFillPointsOff = 0x08u;
constexpr u32 kRailFillCountOff = 0x0Cu;
constexpr u32 kRailFillIdOff = 0x10u;
constexpr u32 kRailRecordPointsOff = 0x00u;
constexpr u32 kRailRecordCountOff = 0x04u;
constexpr u32 kRailPointStride = 0x14u;
constexpr u32 kRailPointXOff = 0x00u;
constexpr u32 kRailPointYOff = 0x02u;
constexpr u32 kRailPointKindOff = 0x0Cu;
constexpr u32 kRailPointFieldEOff = 0x0Eu;
constexpr u32 kRailPointField10Off = 0x10u;
constexpr u32 kRailPointField11Off = 0x11u;
constexpr u32 kRailPointPackedOff = 0x12u;
constexpr u32 kTottenPointStride = 0x2Cu;
constexpr u32 kTottenPointKindOff = 0x00u;
constexpr u32 kTottenPointField10Off = 0x04u;
constexpr u32 kTottenPointPackedLoOff = 0x06u;
constexpr u32 kTottenPointFieldEOff = 0x08u;
constexpr u32 kTottenPointField11Off = 0x0Cu;
constexpr u32 kTottenPointPackedHiOff = 0x0Eu;
constexpr u32 kTottenPointXOff = 0x10u;
constexpr u32 kTottenPointYOff = 0x14u;
constexpr u32 kTottenPointFlagOff = 0x18u;
constexpr u32 kTottenPointCopyXOff = 0x1Cu;
constexpr u32 kTottenPointCopyYOff = 0x20u;
constexpr u32 kTottenPointCopyFlagOff = 0x24u;
constexpr u32 kTottenPointTailOff = 0x28u;
constexpr u32 kRailInfoPointNumOff = 0x04u;
constexpr u32 kPlaceXyOff = 0x08u;
constexpr u32 kPlaceZOff = 0x10u;
constexpr u32 kPlaceActorPosOff = 0x14u;
constexpr u32 kSpawnFrameSize = 0x28u;
constexpr u32 kSpawnRecordOff = 0x08u;
constexpr u32 kSpawnCreateFrameSize = 0x78u;
constexpr u32 kSpawnCreateParamOff = 0x10u;
constexpr u32 kActorCreateParamSize = 0x2Cu;
constexpr u32 kActorCreateParamProfileOff = 0x0Cu;
constexpr u32 kActorCreateParamXOff = 0x10u;
constexpr u32 kActorCreateParamYOff = 0x14u;
constexpr u32 kActorCreateParamZOff = 0x18u;
constexpr u32 kCourseFileMapActorTableOff = 0xB8u;
constexpr u32 kCourseFileMapActorCountOff = 0x1B8u;
constexpr u32 kMapActorAreaMax = 0x40u;
constexpr u32 kMapActorRecordSize = 0x18u;
constexpr u32 kMapActorTypeOff = 0x00u;
constexpr u32 kMapActorOffsetXOff = 0x02u;
constexpr u32 kMapActorOffsetYOff = 0x04u;
constexpr u32 kMapActorParam0Off = 0x08u;
constexpr u16 kNabbitMapActorType = 0x1C3u;
constexpr u32 kNextGotoInnerGapOff = 0x0Bu;

constexpr u32 kSub_02422C20 = 0x02422C20u;
constexpr u32 kSub_02422CE0 = 0x02422CE0u;
constexpr u32 kSub_02422F74 = 0x02422F74u;
constexpr u32 kSub_02423018 = 0x02423018u;
constexpr u32 kSub_0242310C = 0x0242310Cu;
constexpr u32 kSub_02423228 = 0x02423228u;
constexpr u32 kSub_024233FC = 0x024233FCu;
constexpr u32 kSub_024235AC = 0x024235ACu;
constexpr u32 kSub_024236F0 = 0x024236F0u;
constexpr u32 kSub_024237EC = 0x024237ECu;
constexpr u32 kFindContainHeap = 0x02A0D45Cu;
constexpr u32 kGetCurrentHeap = 0x02A0D554u;
constexpr u32 kOperatorNew = 0x029F1594u;
constexpr u32 kRandomGetU32 = 0x02A13780u;
constexpr u32 kCourseDataGetFile = 0x0269A2DCu;
constexpr u32 kCourseDataFileGetRailInfo = 0x0269A0A8u;
constexpr u32 kCourseDataFileGetRailPoint = 0x0269A0F4u;
constexpr u32 kCourseDataFileGetNextGoto = 0x02699BD8u;
constexpr u32 kMapActorParam0HighByte = 0x029DCCD4u;
constexpr u32 kMapActorParam0MidByte = 0x029DCCDCu;
constexpr u32 kMapActorParam0LowByte = 0x029DCCE4u;
constexpr u32 kMapActorParam0Bit16 = 0x029DCCECu;
constexpr u32 kOsBlockSet = 0xF0D46869u;
constexpr u32 kProfileGet = 0x02019774u;
constexpr u32 kActorMgrCreateImmediately = 0x02009A58u;

constexpr f32 kRandomUnitScale = 2.3283064365386963e-10f;
constexpr f32 kTottenFlagChance = 0.25f;
constexpr u32 kTottenRailIdStart = 90u;
constexpr f32 kPlaceZ = 0.95f;
constexpr f32 kDefaultPlaceX = 64.0f;
constexpr f32 kDefaultPlaceY = 32.0f;
constexpr f32 kNabbitSpawnXBias = 8.0f;
constexpr f32 kNabbitSpawnYBias = -16.0f;
constexpr f32 kNabbitSpawnZ = 0.0f;

u32 selfEa(const TottenMgr* self)
{
    return static_cast<u32>(reinterpret_cast<uintptr_t>(self));
}

u8 guestByte(u32 ea)
{
    return *reinterpret_cast<const u8*>(static_cast<uintptr_t>(ea));
}

void* guestPtr(u32 ea)
{
    return reinterpret_cast<void*>(static_cast<uintptr_t>(ea));
}

void guestStoreByte(u32 ea, u8 value)
{
    *reinterpret_cast<u8*>(static_cast<uintptr_t>(ea)) = value;
}

void constructTottenSlotPoint(u32 elem_ea)
{
    if (elem_ea == 0u)
        return;
    if (elem_ea == 0u)
        (void)decomp::call<void*>(kOperatorNew, 0x10u);
    if (elem_ea + 0x10u == 0u)
        (void)decomp::call<void*>(kOperatorNew, 8u);
    if (elem_ea + 0x1Cu == 0u)
        (void)decomp::call<void*>(kOperatorNew, 8u);
    decomp::be32(elem_ea + kTottenPointTailOff) = 0;
}

}  // namespace

// Address: 0x02423F4C
void TottenMgr::sub_02423F4C()
{
}

// Address: 0x024233FC
u32 TottenMgr::sub_024233FC()
{
    const u32 frame_sp = decomp::guest_gpr(1) - kSpawnFrameSize;
    const u32 record_ea = frame_sp + kSpawnRecordOff;
    u32 result = 2;
    const u32 found = decomp::call<u32>(
        kSub_0242310C, this, guestPtr(record_ea));
    if (found != 0)
    {
        result = decomp::call<u32>(
            kSub_02423228, this, guestPtr(record_ea));
    }
    return result;
}

// Address: 0x02423454
void TottenMgr::initialize()
{
    const u32 main_game_ea = decomp::be32(kMainGameInstanceEa);
    if (guestByte(main_game_ea + kMainGameSaveByteOff) == 0)
        return;

    const u32 course_task_ea = decomp::be32(kCourseTaskInstanceEa);
    if (decomp::be32(course_task_ea + kCourseTaskPlayerModeOff) != 0)
        return;

    const u32 self_ea = selfEa(this);
    const u32 course_info_ea = decomp::be32(kCourseInfoInstanceEa);
    const u32 file_no = guestByte(course_info_ea + kCourseInfoFileNoOff);
    if (decomp::be32(self_ea + kTottenFileOff) != file_no)
    {
        decomp::call<void>(kSub_02422C20, this);
        decomp::call<void>(kSub_02423018, this);
        decomp::be32(self_ea + kTottenFileOff) = file_no;
    }

    if (static_cast<s32>(decomp::be32(self_ea + kTottenCountOff)) <= 0)
        return;

    decomp::call<void>(kSub_024233FC, this);

    s32 index = 0;
    while (index < static_cast<s32>(decomp::be32(self_ea + kTottenCountOff)))
    {
        const u32 input_ea = decomp::be32(kInputMgrInstanceEa);
        const u32 roll = decomp::call<u32>(kRandomGetU32, input_ea + kInputMgrRandomOff);
        const f32 unit = static_cast<f32>(static_cast<f64>(roll)) * kRandomUnitScale;
        if (unit < kTottenFlagChance)
        {
            decomp::be32(self_ea + kTottenMaskOff) =
                decomp::be32(self_ea + kTottenMaskOff) | (1u << index);
        }
        ++index;
    }
}

// Address: 0x024238C8
void TottenMgr::sub_024238C8()
{
    const u32 main_game_ea = decomp::be32(kMainGameInstanceEa);
    if (guestByte(main_game_ea + kMainGameSaveByteOff) == 0)
        return;

    const u32 course_task_ea = decomp::be32(kCourseTaskInstanceEa);
    if (decomp::be32(course_task_ea + kCourseTaskPlayerModeOff) != 0)
        return;

    decomp::call<void>(kSub_024237EC, this);
}

// Address: 0x024237EC
void TottenMgr::sub_024237EC()
{
    const u32 self_ea = selfEa(this);
    const u32 actor_ea = decomp::be32(self_ea + kTottenActorOff);
    const u32 frame_sp = decomp::guest_gpr(1) - kPlaceFrameSize;
    const u32 xy_ea = frame_sp + kPlaceXyOff;
    const u32 z_ea = frame_sp + kPlaceZOff;
    const u32 actor_pos_ea = frame_sp + kPlaceActorPosOff;

    decomp::bef32(actor_pos_ea) = decomp::bef32(actor_ea + kActorPosXOff);
    decomp::bef32(actor_pos_ea + 4u) = decomp::bef32(actor_ea + kActorPosYOff);
    decomp::bef32(actor_pos_ea + 8u) = decomp::bef32(actor_ea + kActorPosZOff);
    decomp::bef32(xy_ea) = decomp::bef32(actor_pos_ea);
    decomp::bef32(xy_ea + 4u) = decomp::bef32(actor_pos_ea + 4u);
    decomp::bef32(z_ea) = 1.0f;

    const u32 apply_ea = decomp::be32(kApplyFlagObjectEa);
    if (guestByte(apply_ea + kApplyFlagByteOff) != 0)
    {
        decomp::call<void>(
            kSub_024235AC,
            this,
            guestPtr(xy_ea),
            guestPtr(z_ea),
            guestPtr(actor_pos_ea));
    }
    else
    {
        decomp::call<void>(
            kSub_024236F0,
            this,
            guestPtr(xy_ea),
            guestPtr(z_ea),
            guestPtr(actor_pos_ea));
    }

    const u32 scroll_ea = decomp::be32(kBgScrollMgrInstanceEa);
    decomp::bef32(scroll_ea + kScrollNabbitXOff) = decomp::bef32(xy_ea);
    decomp::bef32(scroll_ea + kScrollNabbitYOff) = decomp::bef32(xy_ea + 4u);
    decomp::bef32(scroll_ea + kScrollNabbitZOff) = decomp::bef32(z_ea);
}

// Address: 0x024235AC
void TottenMgr::sub_024235AC(void* xy, void* z, void* actor_pos)
{
    const u32 xy_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(xy));
    const u32 z_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(z));
    const u32 actor_pos_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(actor_pos));
    const f32 actor_x = decomp::bef32(actor_pos_ea);
    const f32 actor_y = decomp::bef32(actor_pos_ea + 4u);

    f32 place_x = actor_x + kDefaultPlaceX;
    f32 place_y = actor_y - kDefaultPlaceY;

    const u32 course_info_ea = decomp::be32(kCourseInfoInstanceEa);
    switch (guestByte(course_info_ea + kCourseInfoWorldNoOff))
    {
    case 0:
        place_x = actor_x + 48.0f;
        place_y = actor_y - 24.0f;
        break;
    case 1:
        place_x = actor_x + 192.0f;
        place_y = actor_y - 84.0f;
        break;
    case 2:
        place_x = actor_x + 44.0f;
        place_y = actor_y - 52.0f;
        break;
    case 3:
        place_x = actor_x + 80.0f;
        place_y = actor_y - 68.0f;
        break;
    case 4:
        place_x = actor_x + 160.0f;
        place_y = actor_y - 64.0f;
        break;
    case 5:
        place_y = actor_y - 80.0f;
        break;
    case 6:
        place_x = actor_x + 72.0f;
        break;
    default:
        break;
    }

    const u32 scroll_ea = decomp::be32(kBgScrollMgrInstanceEa);
    const f32 scale = kPlaceZ / decomp::bef32(scroll_ea + kScrollPlaceScaleOff);
    place_x = place_x - scale * decomp::bef32(scroll_ea + kScrollScreenWidthOff);
    place_y = place_y + scale * decomp::bef32(scroll_ea + kScrollScreenHeightOff);

    decomp::bef32(xy_ea) = place_x;
    decomp::bef32(xy_ea + 4u) = place_y;
    decomp::bef32(z_ea) = kPlaceZ;
}

// Address: 0x024236F0
void TottenMgr::sub_024236F0(void* xy, void* z, void* actor_pos)
{
    const u32 xy_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(xy));
    const u32 z_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(z));
    const u32 actor_pos_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(actor_pos));
    const f32 actor_x = decomp::bef32(actor_pos_ea);
    const f32 actor_y = decomp::bef32(actor_pos_ea + 4u);

    f32 place_x = actor_x + kDefaultPlaceX;
    f32 place_y = actor_y - kDefaultPlaceY;

    const u32 course_info_ea = decomp::be32(kCourseInfoInstanceEa);
    switch (guestByte(course_info_ea + kCourseInfoWorldNoOff))
    {
    case 0:
        place_x = actor_x + 128.0f;
        break;
    case 2:
        place_y = actor_y - 96.0f;
        break;
    case 5:
        place_x = actor_x + 80.0f;
        place_y = actor_y - 40.0f;
        break;
    default:
        break;
    }

    const u32 scroll_ea = decomp::be32(kBgScrollMgrInstanceEa);
    const f32 scale = kPlaceZ / decomp::bef32(scroll_ea + kScrollPlaceScaleOff);
    place_x = place_x - scale * decomp::bef32(scroll_ea + kScrollScreenWidthOff);
    place_y = place_y + scale * decomp::bef32(scroll_ea + kScrollScreenHeightOff);

    decomp::bef32(xy_ea) = place_x;
    decomp::bef32(xy_ea + 4u) = place_y;
    decomp::bef32(z_ea) = kPlaceZ;
}

// Address: 0x02422C20
void TottenMgr::sub_02422C20()
{
    const u32 self_ea = selfEa(this);
    const s32 count = static_cast<s32>(decomp::be32(self_ea + kTottenCountOff));
    if (count <= 0)
        return;

    u32 walk = static_cast<u32>(count);
    if (walk > kTottenSlotMax)
        walk = kTottenSlotMax;

    u32 slot_ea = self_ea + kTottenSlotBaseOff;
    const u32 end_ea = slot_ea + walk * kTottenSlotStride;
    while (slot_ea != end_ea)
    {
        const u32 block_ea = decomp::be32(slot_ea + kTottenSlotPtrOff);
        if (block_ea != 0u)
        {
            (void)decomp::be32(slot_ea);
            const u32 heap_mgr_ea = decomp::be32(kHeapMgrInstanceEa);
            const u32 heap_ea = decomp::call<u32>(
                kFindContainHeap, guestPtr(heap_mgr_ea), guestPtr(block_ea));
            const u32 vtbl_ea = decomp::be32(heap_ea + kHeapVtblOff);
            const u32 free_fn = decomp::be32(vtbl_ea + kHeapFreeSlot);
            const u32 free_block_ea = decomp::be32(slot_ea + kTottenSlotPtrOff);
            decomp::call<void>(free_fn, guestPtr(heap_ea), guestPtr(free_block_ea));
            decomp::be32(slot_ea) = 0;
            decomp::be32(slot_ea + kTottenSlotPtrOff) = 0;
        }
        slot_ea += kTottenSlotStride;
    }

    decomp::be32(self_ea + kTottenCountOff) = 0;
}

// Address: 0x02422CE0
void TottenMgr::sub_02422CE0(u32 slot_index, void* rail_record)
{
    const u32 self_ea = selfEa(this);
    const u32 record_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(rail_record));
    u32 slot_ea = self_ea + kTottenSlotBaseOff;
    if (slot_index < kTottenSlotMax)
        slot_ea += slot_index * kTottenSlotStride;

    const u32 count_word = decomp::be32(record_ea + kRailRecordCountOff);
    const s32 point_count = static_cast<s32>(count_word);
    u32 block_ea = 0;
    if (point_count > 0)
    {
        const u32 heap_mgr_ea = decomp::be32(kHeapMgrInstanceEa);
        const u32 heap_ea = decomp::call<u32>(kGetCurrentHeap, guestPtr(heap_mgr_ea));
        const u32 vtbl_ea = decomp::be32(heap_ea + kHeapVtblOff);
        const u32 alloc_fn = decomp::be32(vtbl_ea + kHeapTryAllocSlot);
        block_ea = decomp::call<u32>(
            alloc_fn,
            guestPtr(heap_ea),
            count_word * kTottenPointStride,
            4u);

        s32 remaining = point_count;
        if (remaining <= 0)
            remaining = 1;
        u32 elem_ea = block_ea;
        while (remaining != 0)
        {
            constructTottenSlotPoint(elem_ea);
            elem_ea += kTottenPointStride;
            remaining -= 1;
        }
    }

    u32 element_count = 0;
    if (point_count > 0 && block_ea != 0u)
    {
        decomp::be32(slot_ea + kTottenSlotPtrOff) = block_ea;
        decomp::be32(slot_ea) = count_word;
        element_count = count_word;
    }
    else
    {
        block_ea = decomp::be32(slot_ea + kTottenSlotPtrOff);
        element_count = decomp::be32(slot_ea);
    }

    const u32 points_ea = decomp::be32(record_ea + kRailRecordPointsOff);
    const u32 elem_end_ea = block_ea + element_count * kTottenPointStride;
    const u32 first_point_ea = points_ea;
    const u32 last_point_ea = points_ea + count_word * kRailPointStride - kRailPointStride;
    if (block_ea == elem_end_ea)
        return;

    u32 follow_type6 = 0;
    u32 point_ea = points_ea;
    u32 elem_ea = block_ea;
    while (elem_ea != elem_end_ea)
    {
        const f32 point_x = static_cast<f32>(
            static_cast<s16>(decomp::be16(point_ea + kRailPointXOff)));
        const f32 point_y = static_cast<f32>(
            static_cast<s16>(decomp::be16(point_ea + kRailPointYOff)));
        decomp::bef32(elem_ea + kTottenPointXOff) = point_x;
        decomp::bef32(elem_ea + kTottenPointYOff) = -point_y;

        u32 kind = decomp::be16(point_ea + kRailPointKindOff);
        u32 field_e = decomp::be16(point_ea + kRailPointFieldEOff);
        const u16 field_10 = guestByte(point_ea + kRailPointField10Off);
        const u16 field_11 = guestByte(point_ea + kRailPointField11Off);
        const u8 packed = guestByte(point_ea + kRailPointPackedOff);
        const u16 packed_hi = static_cast<u16>(packed >> 4);
        const u16 packed_lo = static_cast<u16>(packed & 0x0Fu);
        u32 keep_flag = 1;

        if (follow_type6 != 0u)
        {
            field_e = 6;
            keep_flag = 0;
            kind = 7;
            follow_type6 = 0;
        }
        else if (kind == 6u)
        {
            follow_type6 = 1;
            keep_flag = 0;
            field_e = 7;
            kind = 6;
        }

        if (static_cast<s32>(slot_index) == 0)
        {
            if (point_ea == first_point_ea)
                field_e = 4;
            else if (point_ea == last_point_ea)
                kind = 3;
        }

        decomp::be32(elem_ea + kTottenPointKindOff) = kind;
        decomp::be16(elem_ea + kTottenPointField10Off) = field_10;
        decomp::be16(elem_ea + kTottenPointPackedLoOff) = packed_lo;
        decomp::be32(elem_ea + kTottenPointFieldEOff) = field_e;
        decomp::be16(elem_ea + kTottenPointField11Off) = field_11;
        decomp::be16(elem_ea + kTottenPointPackedHiOff) = packed_hi;
        guestStoreByte(elem_ea + kTottenPointFlagOff, 1);
        if (keep_flag == 0u)
            guestStoreByte(elem_ea + kTottenPointFlagOff, 0);

        const u8 flag = guestByte(elem_ea + kTottenPointFlagOff);
        decomp::bef32(elem_ea + kTottenPointCopyYOff) =
            decomp::bef32(elem_ea + kTottenPointYOff);
        guestStoreByte(elem_ea + kTottenPointCopyFlagOff, flag);
        decomp::bef32(elem_ea + kTottenPointCopyXOff) =
            decomp::bef32(elem_ea + kTottenPointXOff);

        point_ea += kRailPointStride;
        elem_ea += kTottenPointStride;
    }
}

// Address: 0x02422F74
u32 TottenMgr::sub_02422F74(u32 rail_id, u32 slot_index)
{
    const u32 course_info_ea = decomp::be32(kCourseInfoInstanceEa);
    const u32 file_no = guestByte(course_info_ea + kCourseInfoFileNoOff);
    const u32 course_data_ea = decomp::be32(kCourseDataInstanceEa);
    const u32 file_ea = decomp::call<u32>(
        kCourseDataGetFile, guestPtr(course_data_ea), file_no);
    const u32 rail_info_ea = decomp::call<u32>(
        kCourseDataFileGetRailInfo, guestPtr(file_ea), rail_id);
    if (rail_info_ea == 0u)
        return 0;

    const u32 frame_sp = decomp::guest_gpr(1) - kRailFillFrameSize;
    decomp::be32(frame_sp + kRailFillIdOff) = rail_id;
    const u32 points_ea = decomp::call<u32>(
        kCourseDataFileGetRailPoint, guestPtr(file_ea), rail_id);
    decomp::be32(frame_sp + kRailFillPointsOff) = points_ea;
    decomp::be32(frame_sp + kRailFillCountOff) =
        decomp::be16(rail_info_ea + kRailInfoPointNumOff);
    decomp::call<void>(
        kSub_02422CE0, this, slot_index, guestPtr(frame_sp + kRailFillPointsOff));
    return 1;
}

// Address: 0x02423018
void TottenMgr::sub_02423018()
{
    const u32 self_ea = selfEa(this);
    u32 rail_id = kTottenRailIdStart;
    u32 remaining = kTottenSlotMax;
    u32 slot_index = 0;
    s32 count = 0;

    for (;;)
    {
        const u32 filled = decomp::call<u32>(
            kSub_02422F74, this, rail_id, slot_index);
        count = static_cast<s32>(decomp::be32(self_ea + kTottenCountOff));
        if (filled == 0)
            break;

        count += 1;
        remaining -= 1;
        rail_id += 1;
        decomp::be32(self_ea + kTottenCountOff) = static_cast<u32>(count);
        slot_index += 1;
        if (remaining == 0)
            break;
    }

    if (count > 0)
        decomp::be32(self_ea + kTottenReadyOff) = 1;
}

// Address: 0x0242310C
u32 TottenMgr::sub_0242310C(void* record)
{
    const u32 record_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(record));
    const u32 course_info_ea = decomp::be32(kCourseInfoInstanceEa);
    const u32 area_no = guestByte(course_info_ea + kCourseInfoAreaOff);
    const u32 file_no = guestByte(course_info_ea + kCourseInfoFileNoOff);
    const u32 next_goto = guestByte(course_info_ea + kCourseInfoNextGotoOff);
    const u32 course_data_ea = decomp::be32(kCourseDataInstanceEa);
    const u32 file_ea = decomp::call<u32>(
        kCourseDataGetFile, guestPtr(course_data_ea), file_no);

    u32 table_index = 0;
    if (area_no < kMapActorAreaMax)
        table_index = area_no;

    u32 actor_ea = decomp::be32(
        file_ea + kCourseFileMapActorTableOff + table_index * 4u);
    s32 remaining = static_cast<s32>(decomp::be32(
        file_ea + kCourseFileMapActorCountOff + table_index * 4u));
    if (remaining <= 0)
        return 0;

    while (remaining != 0)
    {
        if (decomp::be16(actor_ea + kMapActorTypeOff) == kNabbitMapActorType)
        {
            const u32 param_0 = decomp::be32(actor_ea + kMapActorParam0Off);
            const u32 param_goto = decomp::call<u32>(
                kMapActorParam0HighByte, param_0);
            if (param_goto == next_goto)
            {
                decomp::be32(record_ea) = decomp::be32(actor_ea);
                decomp::be32(record_ea + 4u) = decomp::be32(actor_ea + 4u);
                decomp::be32(record_ea + 8u) = decomp::be32(actor_ea + 8u);
                decomp::be32(record_ea + 0xCu) = decomp::be32(actor_ea + 0xCu);
                decomp::be32(record_ea + 0x10u) = decomp::be32(actor_ea + 0x10u);
                decomp::be32(record_ea + 0x14u) = decomp::be32(actor_ea + 0x14u);
                return 1;
            }
        }
        remaining -= 1;
        actor_ea += kMapActorRecordSize;
    }

    return 0;
}

// Address: 0x02423228
u32 TottenMgr::sub_02423228(void* record)
{
    const u32 self_ea = selfEa(this);
    const u32 record_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(record));
    const u32 course_info_ea = decomp::be32(kCourseInfoInstanceEa);
    const u32 file_no = guestByte(course_info_ea + kCourseInfoFileNoOff);
    const u32 next_goto = guestByte(course_info_ea + kCourseInfoNextGotoOff);
    const u32 course_data_ea = decomp::be32(kCourseDataInstanceEa);
    const u32 file_ea = decomp::call<u32>(
        kCourseDataGetFile, guestPtr(course_data_ea), file_no);

    const f32 spawn_x =
        static_cast<f32>(decomp::be16(record_ea + kMapActorOffsetXOff)) +
        kNabbitSpawnXBias;
    const f32 spawn_y =
        kNabbitSpawnYBias -
        static_cast<f32>(decomp::be16(record_ea + kMapActorOffsetYOff));

    const u32 param_lo = decomp::call<u32>(
        kMapActorParam0LowByte, decomp::be32(record_ea + kMapActorParam0Off));
    const u32 param_mid = decomp::call<u32>(
        kMapActorParam0MidByte, decomp::be32(record_ea + kMapActorParam0Off));
    const u32 field_74 = decomp::be32(self_ea + kTottenField74Off);
    const u32 field_70 = guestByte(self_ea + kTottenField70Off);
    const u32 param_bit = decomp::call<u32>(
        kMapActorParam0Bit16, decomp::be32(record_ea + kMapActorParam0Off));

    const u32 goto_ea = decomp::call<u32>(
        kCourseDataFileGetNextGoto, guestPtr(file_ea), next_goto);
    u32 gap_flag = 0;
    if (guestByte(goto_ea + kNextGotoInnerGapOff) == 0)
        gap_flag = 1;

    const u32 main_game_ea = decomp::be32(kMainGameInstanceEa);
    u32 save_flag = 0;
    if (guestByte(main_game_ea + kMainGameSaveByteOff) != 0 &&
        guestByte(main_game_ea + kMainGameSaveByteBOff) != 0)
    {
        save_flag = 1;
    }

    const u32 packed =
        param_lo |
        (param_mid << 8) |
        (field_74 << 16) |
        (field_70 << 20) |
        (gap_flag << 21) |
        (param_bit << 22) |
        (save_flag << 24);

    const u32 frame_sp = decomp::guest_gpr(1) - kSpawnCreateFrameSize;
    const u32 param_ea = frame_sp + kSpawnCreateParamOff;
    decomp::call<void>(
        kOsBlockSet, guestPtr(param_ea), static_cast<u32>(0), kActorCreateParamSize);
    decomp::be32(param_ea) = packed;

    const u32 profile_id = decomp::be32(kNabbitProfileIdEa);
    const u32 profile_ea = decomp::call<u32>(kProfileGet, profile_id);
    decomp::bef32(param_ea + kActorCreateParamYOff) = spawn_y;
    decomp::be32(param_ea + kActorCreateParamProfileOff) = profile_ea;
    decomp::bef32(param_ea + kActorCreateParamZOff) = kNabbitSpawnZ;
    decomp::bef32(param_ea + kActorCreateParamXOff) = spawn_x;

    const u32 actor_mgr_ea = decomp::be32(kActorMgrInstanceEa);
    const u32 actor_ea = decomp::call<u32>(
        kActorMgrCreateImmediately,
        guestPtr(actor_mgr_ea),
        guestPtr(param_ea),
        static_cast<u32>(0));
    if (actor_ea != 0)
        return 1;
    return 0;
}

// Address: 0x029DCCD4
u32 sub_029DCCD4(u32 param_0)
{
    return param_0 >> 24;
}

// Address: 0x029DCCDC
u32 sub_029DCCDC(u32 param_0)
{
    return (param_0 >> 8) & 0xFFu;
}

// Address: 0x029DCCE4
u32 sub_029DCCE4(u32 param_0)
{
    return param_0 & 0xFFu;
}

// Address: 0x029DCCEC
u32 sub_029DCCEC(u32 param_0)
{
    return (param_0 >> 16) & 1u;
}

namespace {

constexpr u32 kAutoScrollOperatorNew = 0x029F1594u;
constexpr u32 kAutoScrollBytes = 0xFCu;
constexpr u32 kAutoScrollIDisposerCtor = 0x02A0A2FCu;
constexpr u32 kAutoScrollVtbl = 0x1018B3D8u;
constexpr u32 kAutoScrollMemberCtor = 0x029A380Cu;
constexpr u32 kAutoScrollMemberBytes = 0x0Cu;
constexpr u32 kAutoScrollCreateNested24 = 0x029A40A4u;
constexpr u32 kAutoScrollCreateNested28 = 0x029A55D4u;
constexpr u32 kAutoScrollEffectObjCtor = 0x022AB868u;
constexpr u32 kAutoScrollEffectVtbl = 0x1018B3B8u;
constexpr u32 kAutoScrollVtblOff = 0x0Cu;
constexpr u32 kAutoScrollMemberOff = 0x10u;
constexpr u32 kAutoScrollFlag1COff = 0x1Cu;
constexpr u32 kAutoScrollFlag1DOff = 0x1Du;
constexpr u32 kAutoScrollFlag1EOff = 0x1Eu;
constexpr u32 kAutoScrollModeFlagOff = 0x1Fu;
constexpr u32 kAutoScrollEnterFlagOff = 0x20u;
constexpr u32 kAutoScrollFlag21Off = 0x21u;
constexpr u32 kAutoScrollNested24Off = 0x24u;
constexpr u32 kAutoScrollNested28Off = 0x28u;
constexpr u32 kAutoScrollEffect0Off = 0x2Cu;
constexpr u32 kAutoScrollEffect0VtblOff = 0x38u;
constexpr u32 kAutoScrollEffect1Off = 0x94u;
constexpr u32 kAutoScrollEffect1VtblOff = 0xA0u;
constexpr u32 kCourseInfoSceneEnterOff = 0x18u;
constexpr u32 kCourseTaskPlayerModeOne = 1u;

}  // namespace

// Address: 0x029A3A4C
void* sub_029A3A4C(void* self, void* file, void* next_goto, void* scroll_mgr)
{
    (void)scroll_mgr;

    uintptr_t obj = reinterpret_cast<uintptr_t>(self);
    if (obj == 0)
    {
        obj = reinterpret_cast<uintptr_t>(
            decomp::call<void*>(kAutoScrollOperatorNew, kAutoScrollBytes));
        if (obj == 0)
        {
            decomp::set_guest_gpr(3, 0u);
            return nullptr;
        }
    }

    const u32 self_ea = static_cast<u32>(obj);

    decomp::call<void>(kAutoScrollIDisposerCtor, guestPtr(self_ea));
    decomp::be32(self_ea + kAutoScrollVtblOff) = kAutoScrollVtbl;
    decomp::call<void>(kAutoScrollMemberCtor, guestPtr(self_ea + kAutoScrollMemberOff));

    guestStoreByte(self_ea + kAutoScrollFlag1COff, 0);
    guestStoreByte(self_ea + kAutoScrollFlag1DOff, 0);
    guestStoreByte(self_ea + kAutoScrollFlag1EOff, 0);

    const u32 course_task_ea = decomp::be32(kCourseTaskInstanceEa);
    const u32 player_mode = decomp::be32(course_task_ea + kCourseTaskPlayerModeOff);
    guestStoreByte(self_ea + kAutoScrollFlag21Off, 0);
    guestStoreByte(self_ea + kAutoScrollEnterFlagOff, 0);
    guestStoreByte(
        self_ea + kAutoScrollModeFlagOff,
        player_mode == kCourseTaskPlayerModeOne ? 1 : 0);

    decomp::be32(self_ea + kAutoScrollNested24Off) =
        decomp::call<u32>(kAutoScrollCreateNested24, 0u);
    decomp::be32(self_ea + kAutoScrollNested28Off) = decomp::call<u32>(
        kAutoScrollCreateNested28, 0u, file, next_goto, guestPtr(self_ea));

    decomp::call<void>(kAutoScrollEffectObjCtor, guestPtr(self_ea + kAutoScrollEffect0Off));
    decomp::be32(self_ea + kAutoScrollEffect0VtblOff) = kAutoScrollEffectVtbl;
    decomp::call<void>(kAutoScrollEffectObjCtor, guestPtr(self_ea + kAutoScrollEffect1Off));

    const u8 mode_flag = guestByte(self_ea + kAutoScrollModeFlagOff);
    decomp::be32(self_ea + kAutoScrollEffect1VtblOff) = kAutoScrollEffectVtbl;
    if (mode_flag != 0)
    {
        const u32 course_info_ea = decomp::be32(kCourseInfoInstanceEa);
        const u32 scene_enter = decomp::be32(course_info_ea + kCourseInfoSceneEnterOff);
        if (scene_enter >= 1u && scene_enter <= 2u)
            guestStoreByte(self_ea + kAutoScrollEnterFlagOff, 1);
    }

    decomp::set_guest_gpr(3, self_ea);
    return guestPtr(self_ea);
}

// Address: 0x029A380C
void* sub_029A380C(void* self)
{
    uintptr_t obj = reinterpret_cast<uintptr_t>(self);
    if (obj == 0)
    {
        obj = reinterpret_cast<uintptr_t>(
            decomp::call<void*>(kAutoScrollOperatorNew, kAutoScrollMemberBytes));
        if (obj == 0)
        {
            decomp::set_guest_gpr(3, 0u);
            return nullptr;
        }
    }

    const u32 self_ea = static_cast<u32>(obj);
    guestStoreByte(self_ea + 0u, 0);
    guestStoreByte(self_ea + 1u, 0);
    guestStoreByte(self_ea + 2u, 0);
    guestStoreByte(self_ea + 3u, 0);
    guestStoreByte(self_ea + 4u, 0);
    guestStoreByte(self_ea + 5u, 0);
    guestStoreByte(self_ea + 6u, 0);
    guestStoreByte(self_ea + 7u, 0);
    guestStoreByte(self_ea + 8u, 0);

    decomp::set_guest_gpr(3, self_ea);
    return guestPtr(self_ea);
}
