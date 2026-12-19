#include <game/GuestMgrDc398.h>

namespace {

constexpr u32 kCourseInfoInstanceEa = 0x101D18ECu;
constexpr u32 kCourseDataInstanceEa = 0x101DB048u;
constexpr u32 kInputMgrInstanceEa = 0x101D2DF8u;
constexpr u32 kPlayerMgrInstanceEa = 0x101E6994u;
constexpr u32 kInputMgrRandomOff = 0x52Cu;

constexpr u32 kStateIdEa = 0x10221580u;
constexpr u32 kSpecialPlaceOffsetEa = 0x10109C54u;
constexpr u32 kEnterOffsetRightEa = 0x10109C60u;
constexpr u32 kEnterOffsetLeftEa = 0x10109C64u;
constexpr u32 kSpreadHalfEa = 0x10109C68u;
constexpr u32 kSpreadStepEa = 0x10109C6Cu;

constexpr u32 kChangeStateMethod = 0x029C4AF0u;
constexpr u32 kCourseDataGetFile = 0x0269A2DCu;
constexpr u32 kCourseDataFileGetNextGoto = 0x02699BD8u;
constexpr u32 kCourseInfoSpecialCourse = 0x024D38F8u;
constexpr u32 kSpecialCoursePlace = 0x02743368u;
constexpr u32 kNextGotoToPos = 0x02917190u;
constexpr u32 kSafeArraySetBuffer = 0x029F1E88u;
constexpr u32 kSafeArrayShuffle = 0x029F1FD4u;
constexpr u32 kYoshiKeepState = 0x02739D90u;
constexpr u32 kSpreadEnterType = 0x02743534u;
constexpr u32 kPushPlacedYoshi = 0x027435ACu;
constexpr u32 kPlayerSlotActive = 0x02918780u;
constexpr u32 kPlayerMgrCountActive = 0x02919064u;
constexpr u32 kPlayerMgrAnySpecial = 0x029190B4u;
constexpr u32 kPlayerSlotSpecial = 0x02919194u;
constexpr u32 kPlayerSpecialPlacePos = 0x02919D84u;
constexpr u32 kPlayerObjectForPos = 0x0291807Cu;

constexpr u32 kFrameSize = 0x128u;
constexpr u32 kPosOff = 0x14u;
constexpr u32 kSpreadPosOff = 0x08u;
constexpr u32 kListAOff = 0x20u;
constexpr u32 kListABufOff = 0x2Cu;
constexpr u32 kListBOff = 0x5Cu;
constexpr u32 kListBBufOff = 0x68u;
constexpr u32 kListCOff = 0x98u;
constexpr u32 kListCBufOff = 0xA4u;
constexpr u32 kListCapacity = 0x0Cu;

constexpr u32 kSpecialFrameSize = 0x50u;
constexpr u32 kSpecialFaceOff = 0x08u;
constexpr u32 kSpecialPosOff = 0x18u;
constexpr u32 kPlayerSlotCount = 4u;
constexpr u32 kSpecialEnterType = 0x22u;
constexpr u32 kActorDirOff = 0x50u;
constexpr u32 kActorPosOff = 0x6Cu;

constexpr u32 kRingOff = 0x18u;
constexpr u32 kRingCountOff = 0x24u;
constexpr u32 kStateMethodOff = 0x148u;
constexpr u32 kEnterTypeOff = 0x128u;
constexpr u32 kActorVtableOff = 0x4Cu;
constexpr u32 kActorEnterSlotOff = 0x39Cu;
constexpr u32 kActorExitSlotOff = 0x3A4u;
constexpr u32 kYoshiStateOff = 0x1A78u;
constexpr u32 kYoshiAreaOff = 0x20Cu;
constexpr u32 kYoshiFileOff = 0x1A7Cu;
constexpr u32 kNextGotoTypeOff = 0x0Bu;
constexpr u32 kNextGotoFlagOff = 0x10u;
constexpr u32 kNextGotoChibiOff = 0x12u;
constexpr u32 kCourseInfoAreaOff = 0x14u;

constexpr u32 kYoshiStateReady = 1u;
constexpr u32 kYoshiStatePlace = 2u;
constexpr u32 kYoshiStateArea = 3u;
constexpr u32 kNextGotoVine = 0x15u;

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

inline u16 guest_half(u32 ea)
{
    return decomp::be16(ea);
}

inline void* guest_ptr(u32 ea)
{
    return reinterpret_cast<void*>(static_cast<uintptr_t>(ea));
}

inline u32 ptr_ea(const void* ptr)
{
    return static_cast<u32>(reinterpret_cast<uintptr_t>(ptr));
}

u32 ring_actor(u32 ring_ea, u32 index)
{
    const u32 head = guest_word(ring_ea + 8u);
    const u32 max_count = guest_word(ring_ea + 4u);
    u32 slot = head + index;
    if (static_cast<s32>(slot) >= static_cast<s32>(max_count))
        slot -= max_count;
    return guest_word(guest_word(ring_ea) + slot * 4u);
}

void push_actor(u32 list_ea, u32 actor_ea)
{
    const u32 count = guest_word(list_ea);
    const u32 capacity = guest_word(list_ea + 4u);
    if (static_cast<s32>(count) >= static_cast<s32>(capacity))
        return;
    guest_word(guest_word(list_ea + 8u) + count * 4u, actor_ea);
    guest_word(list_ea, count + 1u);
}

void call_yoshi_enter(
    u32 actor_ea, u32 pos_ea, u32 enter_type, u32 face_left, u32 enter_fresh, u32 vine)
{
    const u32 vtable_ea = guest_word(actor_ea + kActorVtableOff);
    const u32 function_ea = guest_word(vtable_ea + kActorEnterSlotOff);
    decomp::call<void>(
        function_ea,
        guest_ptr(actor_ea),
        guest_ptr(pos_ea),
        enter_type,
        face_left,
        enter_fresh,
        vine);
}

void enter_list(
    u32 list_ea, u32 pos_ea, u32 enter_type, u32 face_left, u32 enter_fresh, u32 vine)
{
    const u32 count = guest_word(list_ea);
    u32 cursor = guest_word(list_ea + 8u);
    const u32 end = cursor + count * 4u;
    while (cursor != end)
    {
        call_yoshi_enter(
            guest_word(cursor), pos_ea, enter_type, face_left, enter_fresh, vine);
        cursor += 4u;
    }
}

bool skip_enter_offset(u32 enter_type)
{
    return enter_type == 2u || enter_type == 3u || enter_type == 4u || enter_type == 5u
        || enter_type == 6u || enter_type == 0xEu;
}

}  // namespace

// Address: 0x027435B4
void sub_027435B4(void* mgr, u32 file_no, u32 next_goto, u32 enter_fresh)
{
    const u32 mgr_ea = ptr_ea(mgr);
    if (static_cast<s32>(guest_word(mgr_ea + kRingCountOff)) <= 0)
        return;

    guest_word(mgr_ea + 0xE4u, 0u);
    guest_word(mgr_ea + 0xE0u, 0u);
    guest_word(mgr_ea + 0x118u, 0u);
    guest_word(mgr_ea + 0x11Cu, 0u);
    guest_word(mgr_ea + 0x64u, 0u);
    guest_word(mgr_ea + 0xA4u, 0u);
    guest_word(mgr_ea + 0x60u, 0u);
    guest_word(mgr_ea + 0xA0u, 0u);
    decomp::call<void>(
        kChangeStateMethod, guest_ptr(mgr_ea + kStateMethodOff), guest_ptr(kStateIdEa));

    const u32 file_ea = ptr_ea(decomp::call<void*>(
        kCourseDataGetFile, guest_ptr(guest_word(kCourseDataInstanceEa)), file_no));
    const u32 goto_ea = ptr_ea(decomp::call<void*>(
        kCourseDataFileGetNextGoto, guest_ptr(file_ea), next_goto));

    u32 alt_ea = 0u;
    const u8 chibi_goto = guest_byte(goto_ea + kNextGotoChibiOff);
    if (chibi_goto != 0u)
    {
        alt_ea = ptr_ea(decomp::call<void*>(
            kCourseDataFileGetNextGoto, guest_ptr(file_ea), static_cast<u32>(chibi_goto)));
    }

    const u32 chosen_ea = alt_ea != 0u ? alt_ea : goto_ea;
    const u32 enter_type = guest_byte(chosen_ea + kNextGotoTypeOff);
    guest_byte(mgr_ea + kEnterTypeOff, static_cast<u8>(enter_type));

    if (decomp::call<u32>(
            kCourseInfoSpecialCourse, guest_ptr(guest_word(kCourseInfoInstanceEa)))
        != 0u)
    {
        decomp::call<void>(kSpecialCoursePlace, mgr, file_no);
        return;
    }

    const u32 face_left = guest_half(chosen_ea + kNextGotoFlagOff) & 1u;
    const u32 frame_sp = decomp::guest_gpr(1) - kFrameSize;
    const u32 pos_ea = frame_sp + kPosOff;
    decomp::call<void>(kNextGotoToPos, guest_ptr(pos_ea), guest_ptr(chosen_ea));

    if (enter_fresh != 0u && alt_ea == 0u && !skip_enter_offset(enter_type))
    {
        const u32 offset_ea = face_left != 0u ? kEnterOffsetLeftEa : kEnterOffsetRightEa;
        decomp::bef32(pos_ea) = decomp::bef32(pos_ea) + decomp::bef32(offset_ea);
    }

    const u32 vine = guest_byte(goto_ea + kNextGotoTypeOff) == kNextGotoVine ? 1u : 0u;
    const u32 area_id = guest_byte(guest_word(kCourseInfoInstanceEa) + kCourseInfoAreaOff);

    const u32 list_a = frame_sp + kListAOff;
    const u32 list_b = frame_sp + kListBOff;
    const u32 list_c = frame_sp + kListCOff;
    decomp::call<void>(
        kSafeArraySetBuffer, guest_ptr(list_a), kListCapacity, guest_ptr(frame_sp + kListABufOff));
    decomp::call<void>(
        kSafeArraySetBuffer, guest_ptr(list_b), kListCapacity, guest_ptr(frame_sp + kListBBufOff));
    decomp::call<void>(
        kSafeArraySetBuffer, guest_ptr(list_c), kListCapacity, guest_ptr(frame_sp + kListCBufOff));

    const u32 ring_ea = mgr_ea + kRingOff;
    const u32 ring_count = guest_word(ring_ea + 0xCu);
    const u32 force_place = (enter_fresh | vine) != 0u ? 1u : 0u;
    for (u32 index = 0; index < ring_count; ++index)
    {
        const u32 actor_ea = ring_actor(ring_ea, index);
        u32 state = guest_word(actor_ea + kYoshiStateOff);
        if (state == kYoshiStateArea)
        {
            if (area_id == guest_byte(actor_ea + kYoshiAreaOff)
                && file_no == guest_byte(actor_ea + kYoshiFileOff))
            {
                push_actor(list_c, actor_ea);
            }
            continue;
        }

        if (force_place != 0u
            || decomp::call<u32>(kYoshiKeepState, guest_ptr(actor_ea)) != 0u)
        {
            state = kYoshiStatePlace;
        }

        if (state == kYoshiStateReady)
            push_actor(list_b, actor_ea);
        else if (state == kYoshiStatePlace)
            push_actor(list_a, actor_ea);
    }

    const u32 list_a_count = guest_word(list_a);
    if (list_a_count != 0u)
    {
        if (decomp::call<u32>(kSpreadEnterType, enter_type) != 0u)
        {
            decomp::call<void>(
                kSafeArrayShuffle,
                guest_ptr(list_a),
                guest_ptr(guest_word(kInputMgrInstanceEa) + kInputMgrRandomOff));

            const u32 spread_ea = frame_sp + kSpreadPosOff;
            guest_word(spread_ea + 0u, guest_word(pos_ea + 0u));
            guest_word(spread_ea + 4u, guest_word(pos_ea + 4u));
            guest_word(spread_ea + 8u, guest_word(pos_ea + 8u));

            const f32 half = decomp::bef32(kSpreadHalfEa);
            const f32 start_x = decomp::bef32(pos_ea)
                - half * static_cast<f32>(list_a_count - 1u) + half;
            decomp::bef32(spread_ea) = start_x;

            u32 cursor = guest_word(list_a + 8u);
            const u32 end = cursor + list_a_count * 4u;
            const f32 step = decomp::bef32(kSpreadStepEa);
            while (cursor != end)
            {
                call_yoshi_enter(
                    guest_word(cursor),
                    spread_ea,
                    enter_type,
                    face_left,
                    enter_fresh,
                    vine);
                decomp::bef32(spread_ea) = decomp::bef32(spread_ea) + step;
                cursor += 4u;
            }
        }
        else
        {
            u32 cursor = guest_word(list_a + 8u);
            const u32 end = cursor + list_a_count * 4u;
            while (cursor != end)
            {
                const u32 actor_ea = guest_word(cursor);
                call_yoshi_enter(
                    actor_ea, pos_ea, enter_type, face_left, enter_fresh, vine);
                decomp::call<void>(kPushPlacedYoshi, mgr, guest_ptr(actor_ea));
                cursor += 4u;
            }
        }
    }

    if (guest_word(list_b) != 0u)
        enter_list(list_b, pos_ea, enter_type, face_left, enter_fresh, vine);
    if (guest_word(list_c) != 0u)
        enter_list(list_c, pos_ea, enter_type, face_left, enter_fresh, vine);
}

// Address: 0x02743AEC
void sub_02743AEC(void* mgr)
{
    const u32 mgr_ea = ptr_ea(mgr);
    decomp::call<void>(
        kChangeStateMethod, guest_ptr(mgr_ea + kStateMethodOff), guest_ptr(kStateIdEa));

    const u32 ring_ea = mgr_ea + kRingOff;
    const u32 ring_count = guest_word(mgr_ea + kRingCountOff);
    for (u32 index = 0; index != ring_count; ++index)
    {
        const u32 actor_ea = ring_actor(ring_ea, index);
        const u32 vtable_ea = guest_word(actor_ea + kActorVtableOff);
        const u32 function_ea = guest_word(vtable_ea + kActorExitSlotOff);
        decomp::call<void>(function_ea, guest_ptr(actor_ea));
    }
}

// Address: 0x02743368
void sub_02743368(void* mgr, u32 file_no)
{
    const u32 mgr_ea = ptr_ea(mgr);
    const u32 player_mgr_ea = guest_word(kPlayerMgrInstanceEa);
    decomp::call<void>(kPlayerMgrCountActive, guest_ptr(player_mgr_ea));
    decomp::call<void>(
        kPlayerMgrAnySpecial, guest_ptr(guest_word(kPlayerMgrInstanceEa)));

    const u32 frame_sp = decomp::guest_gpr(1) - kSpecialFrameSize;
    const u32 face_ea = frame_sp + kSpecialFaceOff;
    const u32 pos_ea = frame_sp + kSpecialPosOff;
    const f32 offset = decomp::bef32(kSpecialPlaceOffsetEa);

    u32 placed = 0u;
    for (u32 player_no = 0; player_no < kPlayerSlotCount; ++player_no)
    {
        if (decomp::call<u32>(
                kPlayerSlotActive, guest_ptr(player_mgr_ea), player_no)
            == 0u)
        {
            continue;
        }
        if (decomp::call<u32>(
                kPlayerSlotSpecial, guest_ptr(player_mgr_ea), player_no)
            != 0u)
        {
            continue;
        }

        const u32 filled = decomp::call<u32>(
            kPlayerSpecialPlacePos,
            guest_ptr(player_mgr_ea),
            guest_ptr(pos_ea),
            guest_ptr(face_ea),
            file_no,
            player_no);
        if (filled == 0u)
        {
            const u32 actor_ea = ptr_ea(decomp::call<void*>(
                kPlayerObjectForPos, guest_ptr(player_mgr_ea), player_no));
            if (actor_ea != 0u)
            {
                const u32 dir = guest_word(actor_ea + kActorDirOff);
                guest_word(face_ea, dir);
                guest_word(pos_ea + 0u, guest_word(actor_ea + kActorPosOff + 0u));
                guest_word(pos_ea + 4u, guest_word(actor_ea + kActorPosOff + 4u));
                guest_word(pos_ea + 8u, guest_word(actor_ea + kActorPosOff + 8u));
                const f32 sign = dir == 1u ? -1.0f : 1.0f;
                decomp::bef32(pos_ea) = decomp::bef32(pos_ea) + offset * sign;
            }
        }

        const u32 face = guest_word(face_ea);
        const u32 yoshi_ea = placed < guest_word(mgr_ea + kRingCountOff)
            ? ring_actor(mgr_ea + kRingOff, placed)
            : guest_word(guest_word(mgr_ea + kRingOff));
        call_yoshi_enter(yoshi_ea, pos_ea, kSpecialEnterType, face, 1u, 0u);
        placed += 1u;
    }
}
