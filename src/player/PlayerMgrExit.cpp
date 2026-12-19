#include <player/PlayerMgr.h>

#include <map/CourseData.h>
#include <map/NextGotoType.h>
#include <player/PlayerEnum.h>

namespace {

constexpr u32 kGetCtrlPlayer = 0x02917D58u;
constexpr u32 kCtrlPlayerReplace = 0x02959D5Cu;
constexpr u32 kPlayerVtableOff = 0x4Cu;
constexpr u32 kCheckDerivedSlotOff = 0x0Cu;
constexpr u32 kPlayerStatusOff = 0x49Cu;
constexpr u32 kRideYoshiStatusBit = 14u;
constexpr u32 kRideActorIdOff = 0x21D4u;
constexpr u32 kActorMgrInstanceEa = 0x101C30C8u;
constexpr u32 kActorPtrCacheOff = 0x6A20u;
constexpr u32 kActorPtrCacheGetActorPtr = 0x0200A5C8u;
constexpr u32 kYoshiTypeInfoGuardEa = 0x101E9ECCu;
constexpr u32 kYoshiTypeInfoEa = 0x101E9ED0u;
constexpr u32 kYoshiTypeInfoVtblEa = 0x101706F8u;
constexpr u32 kRideYoshiFrameSize = 0x10u;
constexpr u32 kRideYoshiIdSlotOff = 0x08u;
constexpr u32 kResetSlotOff = 0x1ECu;
constexpr u32 kPlayerDemoMgrInstanceEa = 0x101E2238u;
constexpr u32 kCourseOutPlayerNoOff = 0x1B8u;

constexpr u32 kCountOnBit = 0x02A0EF58u;
constexpr u32 kPlayerDemoMgrReset = 0x0290C9ECu;
constexpr u32 kDemoStateApply = 0x0290C688u;
constexpr u32 kChangeStateMethod = 0x029C4AF0u;
constexpr u32 kDemoStateMethodOff = 0x20u;
constexpr u32 kDemoStateSubIndexOff = 0x34u;
constexpr u32 kDemoStateWord38Off = 0x38u;
constexpr u32 kDemoIdleStateNameEa = 0x1022A80Cu;
constexpr u32 kDemoListUnlink = 0x029F1A70u;
constexpr u32 kDemoListAOff = 0x40u;
constexpr u32 kDemoListBOff = 0x88u;
constexpr u32 kDemoListNextOff = 0x4u;
constexpr u32 kDemoListCountOff = 0x8u;
constexpr u32 kDemoListFreeHeadOff = 0xCu;
constexpr u32 kDemoListOwnerBack = 0x4u;
constexpr u32 kDemoWord3COff = 0x3Cu;
constexpr u32 kDemoClearRingBuffers = 0x0290C6D0u;
constexpr u32 kPlayerMgrInstanceEa = 0x101E6994u;
constexpr u32 kRandomGetU32 = 0x02A13780u;
constexpr u32 kGuestMemcpy = 0x02B082A8u;
constexpr u32 kCourseOutListOff = 0x158u;
constexpr u32 kDemoNoRingOff = 0x178u;
constexpr u32 kDemoNoRingCopyOff = 0x198u;
constexpr u32 kRingBufferOff = 0x0u;
constexpr u32 kRingCapacityOff = 0x4u;
constexpr u32 kRingHeadOff = 0x8u;
constexpr u32 kRingCountOff = 0xCu;
constexpr u32 kRingWorkOff = 0x10u;
constexpr u32 kRingWorkBytes = 0x10u;
constexpr u32 kDemoStopEventOff = 0x1D4u;
constexpr u32 kDemoStopEventReset = 0x024AA838u;
constexpr u32 kGuestMgr2264InstanceEa = 0x101E2264u;
constexpr u32 kGuestMgr2264Reset = 0x029110B8u;
constexpr u32 kPlacePlayers = 0x029176D4u;
constexpr u32 kActPlayerInfoOff = 0x42u;
constexpr u32 kCreateBalloonFlagOff = 0x98u;
constexpr u32 kAllBalloonOff = 0x9Cu;
constexpr u32 kCannonJumpFlagOff = 0x9Du;
constexpr u32 kCannonJumpTimerOff = 0xA0u;
constexpr u32 kUnkB1Off = 0xB1u;
constexpr u32 kHpDpSpecialTypeOff = 0xB4u;
constexpr u32 kNextGotoBlockInfoOff = 0xC8u;
constexpr u32 kNextGotoMaskOff = 0xCAu;

constexpr u32 kCourseDataInstanceEa = 0x101DB048u;
constexpr u32 kCourseInfoInstanceEa = 0x101D18ECu;
constexpr u32 kInputMgrInstanceEa = 0x101D2DF8u;
constexpr u32 kInputMgrRandomOff = 0x52Cu;
constexpr u32 kMainGameInstanceEa = 0x101E7D7Cu;
constexpr u32 kMainGameFlagOff = 0x21DFAu;

constexpr u32 kCourseDataGetFile = 0x0269A2DCu;
constexpr u32 kCourseDataFileGetNextGoto = 0x02699BD8u;
constexpr u32 kCourseInfoIsStaffCredit = 0x024D3928u;
constexpr u32 kCourseInfoIsTitle = 0x024D3940u;
constexpr u32 kCourseInfoSpecialCourse = 0x024D38F8u;
constexpr u32 kNextGotoToPos = 0x02917190u;
constexpr u32 kStaffCreditPlace = 0x0291721Cu;
constexpr u32 kApplyFlagObjectEa = 0x101E7D9Cu;
constexpr u32 kApplyFlagOff = 0x11u;
constexpr u32 kPlayerCharacterOff = 0x4FCu;
constexpr u32 kStaffCreditTypeTableEa = 0x1016B01Cu;
constexpr u32 kStaffCreditTypeApplyTableEa = 0x1016B038u;
constexpr u32 kCourseDataFileNextGotoOff = 0x1Cu;
constexpr u32 kCourseDataFileNextGotoCountOff = 0x94u;
constexpr u32 kNextGotoSize = 0x18u;
constexpr u32 kAmbushPlaceCheck = 0x02917350u;
constexpr u32 kAmbushPlayerPos = 0x02917624u;
constexpr u32 kCreditsAltPlace = 0x0291762Cu;
constexpr u32 kSafeArraySetBuffer = 0x029F1E88u;
constexpr u32 kSafeArrayShuffle = 0x029F1FD4u;

constexpr u32 kPlayerObjectOff = 0x20u;
constexpr u32 kCreateFlagOff = 0x40u;
constexpr u32 kPlayerSetPosOff = 0xBCu;
constexpr u32 kActorPlayerNoOff = 0x54u;
constexpr u32 kSetCreateSlotOff = 0x1E4u;
constexpr u32 kNextGotoTypeOff = 0x0Bu;
constexpr u32 kNextGotoMpSpawnFlagOff = 0x0Cu;
constexpr u32 kNextGotoInnerGapOff = 0x0Fu;
constexpr u32 kNextGotoFlagOff = 0x10u;
constexpr f32 kInnerGapSpacing[3] = { 16.0f, 24.0f, 32.0f };

constexpr u32 kPlaceFrameSize = 0x90u;
constexpr u32 kPlaceFlagOff = 0x08u;
constexpr u32 kPlacePosOff = 0x0Cu;
constexpr u32 kNormalListOff = 0x18u;
constexpr u32 kNormalListBufOff = 0x24u;
constexpr u32 kBalloonListOff = 0x34u;
constexpr u32 kBalloonListBufOff = 0x40u;
constexpr u32 kPlayerDirOff = 0x50u;
constexpr u32 kPlayerPosOff = 0x54u;
constexpr u32 kPlaceListCapacity = 4u;

constexpr u32 kNextGotoNormal = 0u;
constexpr u32 kNextGotoCheckPoint = 1u;
constexpr u32 kNextGotoFall = 7u;
constexpr u32 kNextGotoAmbush = 0x19u;
constexpr u32 kNextGotoNormal26 = 0x1Au;
constexpr u32 kNextGoto27 = 0x1Bu;
constexpr u32 kNextGotoTitle = 0x21u;
constexpr u32 kNextGotoAmbushChibiYoshi = 0x22u;
constexpr u32 kNextGotoFaceLeft = 1u;

inline u32 guest_word(u32 ea)
{
    return decomp::be32(ea);
}

inline void guest_word(u32 ea, u32 value)
{
    decomp::be32(ea) = value;
}

inline u16 guest_half(u32 ea)
{
    return decomp::be16(ea);
}

inline void guest_half(u32 ea, u16 value)
{
    decomp::be16(ea) = value;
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

inline u32 ptr_ea(void* ptr)
{
    return static_cast<u32>(reinterpret_cast<uintptr_t>(ptr));
}

inline void* guest_object(u32 instance_ea)
{
    return guest_ptr(guest_word(instance_ea));
}

u32 player_object_ea(u32 self_ea, s32 player_no)
{
    return guest_word(self_ea + kPlayerObjectOff + static_cast<u32>(player_no) * 4u);
}

void call_set_create(u32 player_ea, u32 pos_ea, u32 next_goto_type, u32 dir)
{
    const u32 vtable_ea = guest_word(player_ea + kPlayerVtableOff);
    const u32 set_create_ea = guest_word(vtable_ea + kSetCreateSlotOff);
    decomp::call<void>(
        set_create_ea, guest_ptr(player_ea), guest_ptr(pos_ea), next_goto_type, dir);
}

void init_place_list(u32 list_ea, u32 buf_ea)
{
    guest_word(list_ea, 0u);
    guest_word(list_ea + 4u, 0u);
    guest_word(list_ea + 8u, 0u);
    decomp::call<void>(
        kSafeArraySetBuffer, guest_ptr(list_ea), kPlaceListCapacity, guest_ptr(buf_ea));
    guest_word(list_ea, 0u);
    guest_word(list_ea + 4u, kPlaceListCapacity);
    guest_word(list_ea + 8u, buf_ea);
}

void push_place_list(u32 list_ea, u32 player_ea)
{
    const u32 count = guest_word(list_ea);
    const u32 capacity = guest_word(list_ea + 4u);
    if (static_cast<s32>(count) >= static_cast<s32>(capacity))
        return;
    guest_word(guest_word(list_ea + 8u) + count * 4u, player_ea);
    guest_word(list_ea, count + 1u);
}

u32 place_list_player(u32 list_ea, u32 index)
{
    if (index >= guest_word(list_ea))
        return 0u;
    return guest_word(guest_word(list_ea + 8u) + index * 4u);
}

bool uses_spread_place(u32 next_goto_type)
{
    return next_goto_type <= kNextGotoCheckPoint
        || next_goto_type == kNextGotoFall
        || next_goto_type == kNextGotoAmbush
        || next_goto_type == kNextGoto27;
}

u8 player_spawn_bit(s32 player_no)
{
    const u32 shift = static_cast<u32>(player_no) & 63u;
    if (shift >= 32u)
        return 0;
    return static_cast<u8>(1u << shift);
}

s32 ring_capacity(u32 ring_ea)
{
    return static_cast<s32>(guest_word(ring_ea + kRingCapacityOff));
}

s32 ring_count(u32 ring_ea)
{
    return static_cast<s32>(guest_word(ring_ea + kRingCountOff));
}

s32 ring_head(u32 ring_ea)
{
    return static_cast<s32>(guest_word(ring_ea + kRingHeadOff));
}

u32 ring_buffer_ea(u32 ring_ea)
{
    return guest_word(ring_ea + kRingBufferOff);
}

s32 ring_real_index(u32 ring_ea, s32 index)
{
    const s32 capacity = ring_capacity(ring_ea);
    if (index >= capacity)
        index -= capacity;
    return index;
}

s32 ring_slot(u32 ring_ea, s32 index)
{
    return static_cast<s32>(
        guest_word(ring_buffer_ea(ring_ea) + static_cast<u32>(index) * 4u));
}

void ring_slot(u32 ring_ea, s32 index, s32 value)
{
    guest_word(
        ring_buffer_ea(ring_ea) + static_cast<u32>(index) * 4u,
        static_cast<u32>(value));
}

bool ring_pop_front(u32 ring_ea, s32* value)
{
    if (ring_count(ring_ea) <= 0)
        return false;

    const s32 index = ring_real_index(ring_ea, ring_head(ring_ea));
    *value = ring_slot(ring_ea, index);

    s32 head = ring_head(ring_ea) + 1;
    if (head >= ring_capacity(ring_ea))
        head = 0;
    guest_word(ring_ea + kRingHeadOff, static_cast<u32>(head));
    guest_word(
        ring_ea + kRingCountOff, static_cast<u32>(ring_count(ring_ea) - 1));
    return true;
}

void ring_push_back(u32 ring_ea, s32 value)
{
    if (ring_count(ring_ea) >= ring_capacity(ring_ea))
        return;

    const s32 index = ring_real_index(ring_ea, ring_head(ring_ea) + ring_count(ring_ea));
    guest_word(
        ring_ea + kRingCountOff, static_cast<u32>(ring_count(ring_ea) + 1));
    ring_slot(ring_ea, index, value);
}

s32 shuffle_slot(s32* slots, s32 index)
{
    if (static_cast<u32>(index) >= static_cast<u32>(cPlayerNum))
        return slots[0];
    return slots[index];
}

void shuffle_slot(s32* slots, s32 index, s32 value)
{
    if (static_cast<u32>(index) >= static_cast<u32>(cPlayerNum))
        slots[0] = value;
    else
        slots[index] = value;
}

void drain_demo_list(u32 list_ea)
{
    u32 node_ea = guest_word(list_ea + kDemoListNextOff);
    if (node_ea == list_ea)
        return;

    do
    {
        const u32 next_ea = guest_word(node_ea + kDemoListNextOff);
        decomp::call<void>(kDemoListUnlink, guest_ptr(node_ea));

        const u32 owner_ea = node_ea - kDemoListOwnerBack;
        guest_word(list_ea + kDemoListCountOff, guest_word(list_ea + kDemoListCountOff) - 1u);
        guest_word(owner_ea, guest_word(list_ea + kDemoListFreeHeadOff));
        guest_word(list_ea + kDemoListFreeHeadOff, owner_ea);
        node_ea = next_ea;
    } while (node_ea != list_ea);
}

// Per-type spawn offset filled into BSS at 0x1022A978 by the static initializer at 0x02919FD8.
constexpr sead::Vector2f kNextGotoTypeOffset[cNextGotoType_Num] = {
    {  8.0f, -16.0f },  // cNextGotoType_Normal
    {  8.0f, -16.0f },  // cNextGotoType_CheckPoint
    { 16.0f, -16.0f },  // cNextGotoType_Door
    { 16.0f, -32.0f },  // cNextGotoType_DokanD
    { 16.0f, -16.0f },  // cNextGotoType_DokanU
    { 16.0f, -32.0f },  // cNextGotoType_DokanR
    {  0.0f, -32.0f },  // cNextGotoType_DokanL
    {  8.0f,   0.0f },  // cNextGotoType_Fall
    {  8.0f,   0.0f },  // cNextGotoType_HipAttack
    {  8.0f,   0.0f },  // cNextGotoType_Slip
    {  8.0f,   0.0f },  // cNextGotoType_10
    {  0.0f,   0.0f },  // cNextGotoType_Normal_11
    {  0.0f,   0.0f },  // cNextGotoType_Normal_12
    {  8.0f,   0.0f },  // cNextGotoType_Normal_13
    {  8.0f, -16.0f },  // cNextGotoType_Door_14
    {  8.0f, -16.0f },  // cNextGotoType_DoorBoss
    {  8.0f, -16.0f },  // cNextGotoType_DokanD_Mame
    {  8.0f, -16.0f },  // cNextGotoType_DokanU_Mame
    {  8.0f, -16.0f },  // cNextGotoType_DokanR_Mame
    {  8.0f, -16.0f },  // cNextGotoType_DokanL_Mame
    {  8.0f,   0.0f },  // cNextGotoType_JumpL
    {  8.0f,   0.0f },  // cNextGotoType_Vine
    {  8.0f,   0.0f },  // cNextGotoType_JumpR
    {  8.0f, -16.0f },  // cNextGotoType_ShiroBoss
    {  8.0f, -16.0f },  // cNextGotoType_FinalBoss
    {  8.0f, -16.0f },  // cNextGotoType_Ambush
    {  8.0f, -16.0f },  // cNextGotoType_Normal_26
    {  8.0f, -16.0f },  // cNextGotoType_27
    {  8.0f,  -8.0f },  // cNextGotoType_BoxingKoopaJr
    {  8.0f, -16.0f },  // cNextGotoType_Credits_P1
    {  8.0f, -16.0f },  // cNextGotoType_Credits_P2
    {  8.0f, -16.0f },  // cNextGotoType_Credits_P3
    {  8.0f, -16.0f },  // cNextGotoType_Credits_P4
    {  8.0f, -16.0f },  // cNextGotoType_Title
    {  8.0f, -16.0f },  // cNextGotoType_Ambush_ChibiYoshi
};
static_assert(
    sizeof(kNextGotoTypeOffset) / sizeof(kNextGotoTypeOffset[0]) == cNextGotoType_Num,
    "NextGoto type offset table size mismatch");

u8 collect_next_goto_spawn_bits(void* file, u32 sought_type)
{
    const u32 file_ea = ptr_ea(file);
    s32 remaining = static_cast<s32>(guest_word(file_ea + kCourseDataFileNextGotoCountOff));
    u8 spawn_bits = 0;
    u32 index = 0;
    if (remaining == 0)
        return spawn_bits;

    do
    {
        void* const next_goto = decomp::call<void*>(
            kCourseDataFileGetNextGoto, file, static_cast<u8>(index));
        if (next_goto != nullptr)
        {
            const u32 next_goto_ea = ptr_ea(next_goto);
            if (guest_byte(next_goto_ea + kNextGotoTypeOff) == sought_type)
            {
                spawn_bits = static_cast<u8>(
                    spawn_bits | guest_byte(next_goto_ea + kNextGotoMpSpawnFlagOff));
            }
        }
        remaining -= 1;
        index += 1;
    } while (remaining != 0);

    return spawn_bits;
}

}  // namespace

// Address: 0x024D38BC
bool sub_024D38BC(u32 course_no)
{
    if (course_no - 0x1fu < 3u)
        return true;
    if (course_no - 0x36u < 3u)
        return true;
    return false;
}

// Address: 0x02917D58
PlayerBase* PlayerMgr::getCtrlPlayer(s32 player_no)
{
    const u32 self_ea = ptr_ea(this);
    u32 slot_ea = self_ea + kPlayerObjectOff;
    if (static_cast<u32>(player_no) < static_cast<u32>(cPlayerNum))
        slot_ea += static_cast<u32>(player_no) * 4u;

    const u32 player_ea = guest_word(slot_ea);
    if (player_ea == 0u)
        return nullptr;

    void* const replaced = decomp::call<void*>(kCtrlPlayerReplace, guest_ptr(player_ea));
    if (replaced != nullptr)
        return static_cast<PlayerBase*>(replaced);
    return static_cast<PlayerBase*>(guest_ptr(player_ea));
}

// Address: 0x02959D5C
Yoshi* sub_02959D5C(PlayerBase* player)
{
    const u32 player_ea = ptr_ea(player);
    if ((guest_word(player_ea + kPlayerStatusOff) & (1u << kRideYoshiStatusBit)) == 0u)
        return nullptr;

    const u32 actor_mgr_ea = guest_word(kActorMgrInstanceEa);
    const u32 ride_id = guest_word(player_ea + kRideActorIdOff);
    const u32 frame_sp = decomp::guest_gpr(1) - kRideYoshiFrameSize;
    const u32 id_ea = frame_sp + kRideYoshiIdSlotOff;
    guest_word(id_ea, ride_id);

    void* const actor = decomp::call<void*>(
        kActorPtrCacheGetActorPtr,
        guest_ptr(actor_mgr_ea + kActorPtrCacheOff),
        guest_ptr(id_ea));

    if (guest_word(kYoshiTypeInfoGuardEa) == 0u)
    {
        guest_word(kYoshiTypeInfoGuardEa, 1u);
        guest_word(kYoshiTypeInfoEa, kYoshiTypeInfoVtblEa);
    }

    if (actor == nullptr)
        return nullptr;

    const u32 actor_ea = ptr_ea(actor);
    const u32 vtable_ea = guest_word(actor_ea + kPlayerVtableOff);
    const u32 check_ea = guest_word(vtable_ea + kCheckDerivedSlotOff);
    if (decomp::call<s32>(check_ea, actor, guest_ptr(kYoshiTypeInfoEa)) == 0)
        return nullptr;

    return static_cast<Yoshi*>(actor);
}

// Address: 0x0290C688
void sub_0290C688(void* demo_mgr, void* state_id, u32 sub_index)
{
    const u32 self_ea = ptr_ea(demo_mgr);

    decomp::call<void>(
        kChangeStateMethod, guest_ptr(self_ea + kDemoStateMethodOff), state_id);

    guest_word(self_ea + kDemoStateSubIndexOff, sub_index);
    guest_word(self_ea + kDemoStateWord38Off, 0u);
}

// Address: 0x0290C6D0
void sub_0290C6D0(void* demo_mgr)
{
    const u32 self_ea = ptr_ea(demo_mgr);
    const u32 course_out_ea = self_ea + kCourseOutListOff;
    const u32 demo_ring_ea = self_ea + kDemoNoRingOff;
    const u32 demo_copy_ea = self_ea + kDemoNoRingCopyOff;

    const u32 course_out_count = guest_word(course_out_ea + kRingCountOff);
    u32 popped = 0;
    u32 seen_bits = 0;
    s32 player_no = 0;
    while (popped != course_out_count)
    {
        ring_pop_front(course_out_ea, &player_no);
        ring_push_back(demo_ring_ea, player_no);
        seen_bits |= 1u << player_no;
        popped += 1u;
    }

    s32 shuffle[cPlayerNum];
    for (s32 slot = 0; slot < cPlayerNum; slot++)
        shuffle[slot] = -1;

    s32 insert_count = 0;
    for (s32 extra_no = 0; extra_no < cPlayerNum; extra_no++)
    {
        const u32 bit = 1u << extra_no;
        if ((seen_bits & bit) != 0u)
            continue;

        const u32 player_mgr_ea = guest_word(kPlayerMgrInstanceEa);
        if ((guest_half(player_mgr_ea + kActPlayerInfoOff) & static_cast<u16>(bit)) == 0u)
            continue;

        insert_count += 1;
        const u32 input_ea = guest_word(kInputMgrInstanceEa);
        const u32 roll = decomp::call<u32>(
            kRandomGetU32, guest_ptr(input_ea + kInputMgrRandomOff));
        const s32 index = static_cast<s32>(
            (static_cast<u64>(roll) * static_cast<u64>(insert_count)) >> 32);

        for (s32 slot = cPlayerNum - 1; slot > index; slot--)
            shuffle_slot(shuffle, slot, shuffle_slot(shuffle, slot - 1));
        shuffle_slot(shuffle, index, extra_no);
    }

    if (insert_count > 0)
    {
        for (s32 slot = 0; slot < insert_count; slot++)
            ring_push_back(demo_ring_ea, shuffle_slot(shuffle, slot));
    }

    if (demo_copy_ea != demo_ring_ea)
    {
        s32 copy_count = ring_count(demo_ring_ea);
        if (copy_count >= ring_capacity(demo_copy_ea))
            copy_count = ring_capacity(demo_copy_ea);

        guest_word(demo_copy_ea + kRingCountOff, 0u);
        guest_word(demo_copy_ea + kRingHeadOff, 0u);
        if (copy_count > 0)
        {
            for (s32 slot = 0; slot < copy_count; slot++)
            {
                const s32 src = ring_real_index(
                    demo_ring_ea, ring_head(demo_ring_ea) + slot);
                ring_slot(demo_copy_ea, slot, ring_slot(demo_ring_ea, src));
            }
        }
        guest_word(demo_copy_ea + kRingCountOff, static_cast<u32>(copy_count));
    }

    decomp::call<void>(
        kGuestMemcpy,
        guest_ptr(demo_copy_ea + kRingWorkOff),
        guest_ptr(demo_ring_ea + kRingWorkOff),
        kRingWorkBytes);

    guest_word(course_out_ea + kRingCountOff, 0u);
    guest_word(course_out_ea + kRingHeadOff, 0u);

    if (ring_count(demo_ring_ea) != 0)
    {
        const s32 front = ring_real_index(demo_ring_ea, ring_head(demo_ring_ea));
        guest_word(
            self_ea + kCourseOutPlayerNoOff,
            static_cast<u32>(ring_slot(demo_ring_ea, front)));
    }
    else
    {
        guest_word(
            self_ea + kCourseOutPlayerNoOff,
            static_cast<u32>(ring_slot(demo_ring_ea, 0)));
    }
}

// Address: 0x024AA838
void sub_024AA838(void* event)
{
    guest_byte(ptr_ea(event) + 0x19u, 1u);
}

// Address: 0x029110B8
void sub_029110B8(void* mgr)
{
    const u32 self_ea = ptr_ea(mgr);
    guest_word(self_ea + 0x18u, 0u);
    guest_word(self_ea + 0x14u, 0u);
}

// Address: 0x0290C9EC
void sub_0290C9EC(void* demo_mgr)
{
    const u32 self_ea = ptr_ea(demo_mgr);

    decomp::call<void>(
        kDemoStateApply, demo_mgr, guest_ptr(kDemoIdleStateNameEa), 0u);

    guest_word(self_ea + kDemoWord3COff, 0u);
    drain_demo_list(self_ea + kDemoListAOff);
    drain_demo_list(self_ea + kDemoListBOff);

    guest_byte(self_ea + 0x110u, 0u);
    guest_word(self_ea + 0x124u, 0u);
    guest_byte(self_ea + 0x111u, 0u);
    decomp::bef32(self_ea + 0x104u) = 0.0f;
    decomp::bef32(self_ea + 0xFCu) = 0.0f;
    decomp::bef32(self_ea + 0x100u) = 0.0f;
    decomp::bef32(self_ea + 0xF0u) = 0.0f;
    decomp::bef32(self_ea + 0xE8u) = 0.0f;
    decomp::bef32(self_ea + 0x10Cu) = 0.0f;
    decomp::bef32(self_ea + 0xF4u) = 0.0f;
    decomp::bef32(self_ea + 0xECu) = 0.0f;
    decomp::bef32(self_ea + 0xE4u) = 0.0f;
    decomp::bef32(self_ea + 0x108u) = 0.0f;
    guest_word(self_ea + 0x118u, 0u);
    guest_word(self_ea + 0x1A4u, 0u);
    guest_word(self_ea + 0x114u, 0u);
    guest_word(self_ea + 0xD4u, 0u);
    guest_byte(self_ea + 0xF8u, 0u);
    guest_word(self_ea + 0x1BCu, 0u);
    guest_word(self_ea + 0x184u, 0u);
    guest_word(self_ea + 0x180u, 0u);
    guest_word(self_ea + 0xE0u, 0u);
    guest_word(self_ea + 0x1C4u, 0u);
    guest_word(self_ea + 0x1C8u, 0u);
    guest_word(self_ea + 0x1A0u, 0u);
    guest_byte(self_ea + 0x1CCu, 0u);
    guest_byte(self_ea + 0xD8u, 0u);
    guest_byte(self_ea + 0x154u, 0u);
    guest_byte(self_ea + 0x1C0u, 0u);

    decomp::call<void>(kDemoClearRingBuffers, demo_mgr);
    decomp::call<void>(kDemoStopEventReset, guest_ptr(guest_word(self_ea + kDemoStopEventOff)));
}

// Address: 0x02917190
void sub_02917190(sead::Vector3f* pos, const NextGoto* next_goto)
{
    const sead::Vector2f& offset = kNextGotoTypeOffset[next_goto->type];
    pos->x = static_cast<f32>(next_goto->offset.x) + offset.x;
    pos->y = -static_cast<f32>(next_goto->offset.y) + offset.y;
    pos->z = 0.0f;
}

// Address: 0x0291721C
void PlayerMgr::sub_0291721C(sead::Vector3f* pos, u32* dir, s32 file_no, s32 player_no)
{
    void* const course_info = guest_object(kCourseInfoInstanceEa);
    if (decomp::call<s32>(kCourseInfoIsStaffCredit, course_info) == 0)
        return;

    const u32 self_ea = ptr_ea(this);
    u32 slot_ea = self_ea + kPlayerObjectOff;
    if (static_cast<u32>(player_no) < static_cast<u32>(cPlayerNum))
        slot_ea += static_cast<u32>(player_no) * 4u;

    const u32 player_ea = guest_word(slot_ea);
    if (player_ea == 0u)
        return;

    const u32 apply_obj_ea = guest_word(kApplyFlagObjectEa);
    const u32 character = guest_word(player_ea + kPlayerCharacterOff);
    const u32 table_ea = guest_byte(apply_obj_ea + kApplyFlagOff) != 0u
        ? kStaffCreditTypeApplyTableEa
        : kStaffCreditTypeTableEa;
    const u32 sought_type = guest_word(table_ea + character * 4u);

    void* const file = decomp::call<void*>(
        kCourseDataGetFile, guest_object(kCourseDataInstanceEa), file_no);
    const u32 file_ea = ptr_ea(file);
    s32 remaining = static_cast<s32>(guest_word(file_ea + kCourseDataFileNextGotoCountOff));
    u32 next_goto_ea = guest_word(file_ea + kCourseDataFileNextGotoOff);
    if (remaining <= 0)
        return;

    while (remaining > 0)
    {
        if (guest_byte(next_goto_ea + kNextGotoTypeOff) == sought_type)
        {
            decomp::call<void>(kNextGotoToPos, pos, guest_ptr(next_goto_ea));
            guest_word(ptr_ea(dir), 0u);
            if ((guest_half(next_goto_ea + kNextGotoFlagOff) & kNextGotoFaceLeft) != 0u)
                guest_word(ptr_ea(dir), 1u);
            return;
        }
        remaining -= 1;
        next_goto_ea += kNextGotoSize;
    }
}

// Address: 0x02917350
s32 PlayerMgr::sub_02917350(s32 file_no)
{
    void* const course_info = guest_object(kCourseInfoInstanceEa);
    if (decomp::call<s32>(kCourseInfoSpecialCourse, course_info) == 0)
        return 0;

    void* file = decomp::call<void*>(
        kCourseDataGetFile, guest_object(kCourseDataInstanceEa), file_no);
    const u8 ambush_bits = collect_next_goto_spawn_bits(file, kNextGotoAmbush);
    if (decomp::call<s32>(kCountOnBit, ambush_bits) < 4)
        return 0;

    file = decomp::call<void*>(
        kCourseDataGetFile, guest_object(kCourseDataInstanceEa), file_no);
    const u8 chibi_bits = collect_next_goto_spawn_bits(file, kNextGotoAmbushChibiYoshi);
    if (decomp::call<s32>(kCountOnBit, chibi_bits) < 4)
        return 0;

    return 1;
}

// Address: 0x02917484
s32 PlayerMgr::sub_02917484(
    sead::Vector3f* pos, u32* dir, s32 file_no, s32 player_no, u32 type)
{
    void* const file = decomp::call<void*>(
        kCourseDataGetFile, guest_object(kCourseDataInstanceEa), file_no);
    const u32 file_ea = ptr_ea(file);
    s32 remaining = static_cast<s32>(guest_word(file_ea + kCourseDataFileNextGotoCountOff));
    u32 next_goto_ea = guest_word(file_ea + kCourseDataFileNextGotoOff);
    if (remaining <= 0)
        return 0;

    const u32 spawn_bit = player_spawn_bit(player_no);
    const u32 self_ea = ptr_ea(this);

    while (remaining > 0)
    {
        if (static_cast<u32>(guest_byte(next_goto_ea + kNextGotoTypeOff)) == type
            && (guest_byte(next_goto_ea + kNextGotoMpSpawnFlagOff) & spawn_bit) != 0u)
        {
            const u16 flag = guest_half(next_goto_ea + kNextGotoFlagOff);
            const bool face_left = (flag & kNextGotoFaceLeft) != 0u;
            guest_word(ptr_ea(dir), face_left ? 1u : 0u);
            decomp::call<void>(kNextGotoToPos, pos, guest_ptr(next_goto_ea));

            const u8 spawn_flags = guest_byte(next_goto_ea + kNextGotoMpSpawnFlagOff);
            const u8 create_flags = guest_byte(self_ea + kCreateFlagOff);
            s32 match_count = 0;
            s32 rank = 0;
            for (s32 slot = 0; slot < cPlayerNum; slot++)
            {
                const u8 bit = static_cast<u8>(1u << slot);
                if ((spawn_flags & bit) == 0u || (create_flags & bit) == 0u)
                    continue;
                match_count += 1;
                if (slot < player_no)
                    rank += 1;
            }

            u32 gap = guest_byte(next_goto_ea + kNextGotoInnerGapOff);
            if (static_cast<s32>(gap) > 2)
                gap = 2u;
            const f32 spacing = kInnerGapSpacing[gap];
            const f32 dir_sign = face_left ? -1.0f : 1.0f;
            const f32 offset =
                spacing * 0.5f * static_cast<f32>(match_count - 1)
                - spacing * static_cast<f32>(rank);
            const u32 pos_ea = ptr_ea(pos);
            decomp::bef32(pos_ea) = decomp::bef32(pos_ea) + offset * dir_sign;
            return 1;
        }
        remaining -= 1;
        next_goto_ea += kNextGotoSize;
    }

    return 0;
}

// Address: 0x0291762C
void PlayerMgr::sub_0291762C(sead::Vector3f* pos, u32* dir, s32 file_no)
{
    void* const file = decomp::call<void*>(
        kCourseDataGetFile, guest_object(kCourseDataInstanceEa), file_no);
    const u32 file_ea = ptr_ea(file);
    s32 remaining = static_cast<s32>(guest_word(file_ea + kCourseDataFileNextGotoCountOff));
    u32 next_goto_ea = guest_word(file_ea + kCourseDataFileNextGotoOff);
    if (remaining <= 0)
        return;

    while (remaining > 0)
    {
        if (static_cast<u32>(guest_byte(next_goto_ea + kNextGotoTypeOff)) == kNextGotoNormal26)
        {
            decomp::call<void>(kNextGotoToPos, pos, guest_ptr(next_goto_ea));
            guest_word(ptr_ea(dir), 0u);
            if ((guest_half(next_goto_ea + kNextGotoFlagOff) & kNextGotoFaceLeft) != 0u)
                guest_word(ptr_ea(dir), 1u);
            return;
        }
        remaining -= 1;
        next_goto_ea += kNextGotoSize;
    }
}

// Address: 0x02917DCC
void PlayerMgr::sub_02917DCC()
{
    for (s32 player_no = 0; player_no < cPlayerNum; player_no++)
    {
        void* const player = decomp::call<void*>(kGetCtrlPlayer, this, player_no);
        if (player == nullptr)
            continue;

        const u32 player_ea = ptr_ea(player);
        const u32 vtable_ea = guest_word(player_ea + kPlayerVtableOff);
        const u32 reset_ea = guest_word(vtable_ea + kResetSlotOff);
        decomp::call<void>(reset_ea, player);
    }

    const u32 demo_mgr_ea = guest_word(kPlayerDemoMgrInstanceEa);
    guest_word(demo_mgr_ea + kCourseOutPlayerNoOff, 0xFFFFFFFFu);
}

// Address: 0x02917C94
void PlayerMgr::sub_02917C94(s32 file_no, s32 next_goto)
{
    const u32 self_ea = ptr_ea(this);

    guest_half(self_ea + kNextGotoMaskOff, 0xFFFFu);

    const u16 act_bits = guest_half(self_ea + kActPlayerInfoOff);
    if (decomp::call<s32>(kCountOnBit, act_bits) == 1)
    {
        const u16 next_goto_bits = guest_half(self_ea + kNextGotoBlockInfoOff);
        if (decomp::call<s32>(kCountOnBit, next_goto_bits) == 0)
            guest_half(self_ea + kNextGotoMaskOff, 0u);
    }

    guest_half(self_ea + kNextGotoBlockInfoOff, 0u);

    decomp::call<void>(kPlayerDemoMgrReset, guest_ptr(guest_word(kPlayerDemoMgrInstanceEa)));
    decomp::call<void>(kGuestMgr2264Reset, guest_ptr(guest_word(kGuestMgr2264InstanceEa)));
    decomp::call<void>(kPlacePlayers, this, file_no, next_goto);

    guest_word(self_ea + kHpDpSpecialTypeOff, 0u);
    guest_word(self_ea + kCreateBalloonFlagOff, 0u);
    guest_byte(self_ea + kCannonJumpFlagOff, 0u);
    guest_byte(self_ea + kUnkB1Off, 0u);
    guest_word(self_ea + kCannonJumpTimerOff, 0u);
    guest_byte(self_ea + kAllBalloonOff, 0u);
}

// Address: 0x029176D4
void PlayerMgr::sub_029176D4(s32 file_no, s32 next_goto)
{
    const u32 self_ea = ptr_ea(this);
    const u32 frame_sp = decomp::guest_gpr(1) - kPlaceFrameSize;
    const u32 flag_ea = frame_sp + kPlaceFlagOff;
    const u32 pos_ea = frame_sp + kPlacePosOff;
    const u32 normal_list_ea = frame_sp + kNormalListOff;
    const u32 balloon_list_ea = frame_sp + kBalloonListOff;
    const u32 player_dir_ea = frame_sp + kPlayerDirOff;
    const u32 player_pos_ea = frame_sp + kPlayerPosOff;

    void* const file = decomp::call<void*>(
        kCourseDataGetFile, guest_object(kCourseDataInstanceEa), file_no);
    void* const next_goto_rec = decomp::call<void*>(
        kCourseDataFileGetNextGoto, file, next_goto);
    const u32 next_goto_ea = ptr_ea(next_goto_rec);

    decomp::call<void>(kNextGotoToPos, guest_ptr(pos_ea), next_goto_rec);
    decomp::bef32(self_ea + kPlayerSetPosOff) = decomp::bef32(pos_ea);
    decomp::bef32(self_ea + kPlayerSetPosOff + 4u) = decomp::bef32(pos_ea + 4u);
    decomp::bef32(self_ea + kPlayerSetPosOff + 8u) = decomp::bef32(pos_ea + 8u);

    guest_word(flag_ea, 0u);
    if ((guest_half(next_goto_ea + kNextGotoFlagOff) & kNextGotoFaceLeft) != 0u)
        guest_word(flag_ea, 1u);

    const u32 next_goto_type = guest_byte(next_goto_ea + kNextGotoTypeOff);
    void* const course_info = guest_object(kCourseInfoInstanceEa);

    if (decomp::call<s32>(kCourseInfoIsStaffCredit, course_info) != 0)
    {
        for (s32 player_no = 0; player_no < cPlayerNum; player_no++)
        {
            const u32 player_ea = player_object_ea(self_ea, player_no);
            if (player_ea == 0u)
                continue;
            decomp::call<void>(
                kStaffCreditPlace,
                this,
                guest_ptr(pos_ea),
                guest_ptr(flag_ea),
                file_no,
                player_no);
            call_set_create(player_ea, pos_ea, kNextGotoNormal, guest_word(flag_ea));
        }
        return;
    }

    if (decomp::call<s32>(kCourseInfoIsTitle, course_info) != 0)
    {
        for (s32 player_no = 0; player_no < cPlayerNum; player_no++)
        {
            const u32 player_ea = player_object_ea(self_ea, player_no);
            if (player_ea == 0u)
                continue;
            call_set_create(player_ea, pos_ea, kNextGotoTitle, guest_word(flag_ea));
        }
        return;
    }

    if (!uses_spread_place(next_goto_type))
    {
        for (s32 player_no = 0; player_no < cPlayerNum; player_no++)
        {
            const u32 player_ea = player_object_ea(self_ea, player_no);
            if (player_ea == 0u)
                continue;
            call_set_create(player_ea, pos_ea, next_goto_type, guest_word(flag_ea));
        }
        return;
    }

    guest_byte(self_ea + kCreateFlagOff, 0u);
    init_place_list(normal_list_ea, frame_sp + kNormalListBufOff);
    init_place_list(balloon_list_ea, frame_sp + kBalloonListBufOff);

    const u32 balloon_bits = guest_word(self_ea + kCreateBalloonFlagOff);
    for (s32 player_no = 0; player_no < cPlayerNum; player_no++)
    {
        const u32 player_ea = player_object_ea(self_ea, player_no);
        if (player_ea == 0u)
            continue;

        const u32 bit = 1u << player_no;
        if ((balloon_bits & bit) != 0u)
        {
            push_place_list(balloon_list_ea, player_ea);
            continue;
        }

        push_place_list(normal_list_ea, player_ea);
        guest_byte(
            self_ea + kCreateFlagOff,
            static_cast<u8>(guest_byte(self_ea + kCreateFlagOff) | bit));
    }

    const u32 normal_count = guest_word(normal_list_ea);
    if (decomp::call<s32>(kAmbushPlaceCheck, this, file_no) != 0)
    {
        for (u32 index = 0; index < normal_count; index++)
        {
            const u32 player_ea = place_list_player(normal_list_ea, index);
            const s32 player_no = static_cast<s8>(guest_byte(player_ea + kActorPlayerNoOff));
            decomp::call<void>(
                kAmbushPlayerPos,
                this,
                guest_ptr(player_pos_ea),
                guest_ptr(player_dir_ea),
                file_no,
                player_no);
            call_set_create(
                player_ea, player_pos_ea, next_goto_type, guest_word(player_dir_ea));
        }

        const u32 balloon_count = guest_word(balloon_list_ea);
        for (u32 index = 0; index < balloon_count; index++)
        {
            call_set_create(
                place_list_player(balloon_list_ea, index),
                pos_ea,
                next_goto_type,
                guest_word(flag_ea));
        }
        return;
    }

    if (next_goto_type != kNextGoto27)
    {
        decomp::call<void>(
            kSafeArrayShuffle,
            guest_ptr(normal_list_ea),
            guest_ptr(guest_word(kInputMgrInstanceEa) + kInputMgrRandomOff));
    }

    if (guest_byte(guest_word(kMainGameInstanceEa) + kMainGameFlagOff) != 0u)
    {
        decomp::call<void>(
            kCreditsAltPlace, this, guest_ptr(pos_ea), guest_ptr(flag_ea), file_no);
    }

    const f32 dir_sign = guest_word(flag_ea) == 1u ? -1.0f : 1.0f;
    const f32 step = next_goto_type == kNextGoto27 ? 40.0f : 24.0f;
    decomp::bef32(pos_ea) = decomp::bef32(pos_ea)
        + static_cast<f32>(static_cast<s32>(normal_count) - 1) * step * 0.5f * dir_sign;

    for (u32 index = 0; index < normal_count; index++)
    {
        call_set_create(
            place_list_player(normal_list_ea, index),
            pos_ea,
            next_goto_type,
            guest_word(flag_ea));
        decomp::bef32(pos_ea) = decomp::bef32(pos_ea) - step * dir_sign;
    }

    const u32 balloon_count = guest_word(balloon_list_ea);
    for (u32 index = 0; index < balloon_count; index++)
    {
        call_set_create(
            place_list_player(balloon_list_ea, index),
            pos_ea,
            next_goto_type,
            guest_word(flag_ea));
    }
}
