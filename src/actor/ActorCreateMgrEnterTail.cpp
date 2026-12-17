#include <actor/ActorCreateMgrEnterTail.h>

#include <game_info/CourseInfo_guest_mem.h>
#include <map/CourseData.h>

#include <cstring>

extern "C" double vm_ldf64(uint32_t ea);

namespace {

constexpr u32 kCourseInfoInstanceEa = 0x101D18ECu;
constexpr u32 kCourseDataHolderEa = 0x101D15E0u;
constexpr u32 kTouchDrcMgrInstanceEa = 0x101E10C0u;

constexpr u32 kClampAreaEnterFileIndex = 0x0200595Cu;
constexpr u32 kCourseDataGetAreaEnterFile = 0x024BC2DCu;
constexpr u32 kAreaEnterTailSpawnFromRecord = 0x02893FB8u;

constexpr u32 kTouchCounterFirstTableOff = 0x2Cu;
constexpr u32 kTouchCounterSecondTableOff = 0x30u;
constexpr u32 kTouchFirstSpawnSlotBaseOff = 0x160u;
constexpr u32 kTouchSecondSpawnSlotBaseOff = 0x610u;

constexpr u32 kEmbeddedRecordSpanEnd = 0x960u;
constexpr u32 kEmbeddedFloatSliceEnd = 0x984u;
constexpr u32 kFirstTableSlotCap = 0x12Cu;
constexpr u32 kSecondTableSlotCap = 3u;
constexpr u32 kRecordStride8 = 8u;
constexpr u32 kRecordStride12 = 12u;

constexpr u32 kHalfwordWorldBiasEa = 0x10000AF0u;
constexpr u32 kSpawnRangeWordBiasEa = 0x10000B10u;

constexpr u8 kRecordUnusedMarker = 0xFFu;

f32 biasedHalfwordMinusAf0(u16 raw_halfword)
{
    const u64 bits =
        (static_cast<u64>(0x43300000u) << 32) | static_cast<u32>(raw_halfword);
    f64 biased = 0.0;
    std::memcpy(&biased, &bits, sizeof(biased));
    biased -= vm_ldf64(kHalfwordWorldBiasEa);
    return static_cast<f32>(biased);
}

f32 negatedHalfwordMinusB10(u16 raw_halfword)
{
    const u32 negated =
        static_cast<u32>(-static_cast<s32>(static_cast<u32>(raw_halfword)));
    const u64 bits = (static_cast<u64>(0x43300000u) << 32) | (negated ^ 0x80000000u);
    f64 biased = 0.0;
    std::memcpy(&biased, &bits, sizeof(biased));
    biased -= vm_ldf64(kSpawnRangeWordBiasEa);
    return static_cast<f32>(biased);
}

}  // namespace

// Address: 0x02005978
void ActorCreateMgr::spawnAreaEnterCourseTaskTail_(u32 enter_mode)
{
    (void)enter_mode;

    const u32 course_info_obj = decomp::be32(kCourseInfoInstanceEa);
    const u8 match_file = CourseInfo_guest_ld8(course_info_obj + 0x12u);
    const u8 match_area = CourseInfo_guest_ld8(course_info_obj + 0x14u);

    const u8 file_index =
        decomp::call<u8>(kClampAreaEnterFileIndex);

    const u32 touch_mgr_ea = decomp::be32(kTouchDrcMgrInstanceEa);
    decomp::be32(touch_mgr_ea + kTouchCounterFirstTableOff) = 0u;
    decomp::be32(touch_mgr_ea + kTouchCounterSecondTableOff) = 0u;

    void* const course_data =
        reinterpret_cast<void*>(static_cast<uintptr_t>(decomp::be32(kCourseDataHolderEa)));
    u8* course_file = decomp::call<u8*>(
        kCourseDataGetAreaEnterFile, course_data, static_cast<u32>(file_index));

    u8* const first_table_end = course_file + kEmbeddedRecordSpanEnd;
    u8* cursor = course_file;
    while (cursor < first_table_end) {
        const u8 record_file = cursor[0];
        if (record_file == kRecordUnusedMarker) {
            cursor += kRecordStride8;
            continue;
        }
        if (record_file != match_file || cursor[1] != match_area) {
            const u32 first_counter =
                decomp::be32(touch_mgr_ea + kTouchCounterFirstTableOff);
            decomp::be32(touch_mgr_ea + kTouchCounterFirstTableOff) = first_counter + 1u;
            cursor += kRecordStride8;
            continue;
        }

        const u32 cursor_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(cursor));
        const u16 raw_x = decomp::be16(cursor_ea + 4u);
        const u16 raw_y = decomp::be16(cursor_ea + 6u);

        struct SpawnPos
        {
            f32 y;
            f32 x;
        } pos{};
        pos.y = biasedHalfwordMinusAf0(raw_x);
        pos.x = negatedHalfwordMinusB10(raw_y);

        const u32 zero_parent = 0u;
        void* const actor = decomp::call<void*>(
            kAreaEnterTailSpawnFromRecord,
            reinterpret_cast<void*>(static_cast<uintptr_t>(touch_mgr_ea)),
            &pos,
            0u,
            zero_parent);

        if (actor != nullptr) {
            const u32 slot =
                static_cast<u32>(cursor - course_file) / kRecordStride8;
            const u32 capped_slot =
                (slot >= kFirstTableSlotCap) ? kFirstTableSlotCap : slot;
            const u32 actor_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(actor));
            decomp::be32(touch_mgr_ea + kTouchFirstSpawnSlotBaseOff + capped_slot * 4u) =
                decomp::be32(actor_ea + 4u);
        }

        const u32 first_counter = decomp::be32(touch_mgr_ea + kTouchCounterFirstTableOff);
        decomp::be32(touch_mgr_ea + kTouchCounterFirstTableOff) = first_counter + 1u;
        cursor += kRecordStride8;
    }

    course_file = decomp::call<u8*>(
        kCourseDataGetAreaEnterFile, course_data, static_cast<u32>(file_index));

    u8* const second_table_base = course_file + kEmbeddedRecordSpanEnd;
    u8* const second_table_end = course_file + kEmbeddedFloatSliceEnd;
    cursor = second_table_base;
    while (cursor < second_table_end) {
        const u8 record_file = cursor[0];
        if (record_file == kRecordUnusedMarker) {
            cursor += kRecordStride12;
            continue;
        }
        if (record_file != match_file || cursor[1] != match_area) {
            const u32 second_counter =
                decomp::be32(touch_mgr_ea + kTouchCounterSecondTableOff);
            decomp::be32(touch_mgr_ea + kTouchCounterSecondTableOff) = second_counter + 1u;
            cursor += kRecordStride12;
            continue;
        }

        const u32 cursor_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(cursor));

        struct SpawnPos
        {
            f32 y;
            f32 x;
        } pos{};
        pos.x = decomp::bef32(cursor_ea + 4u);
        pos.y = decomp::bef32(cursor_ea + 8u);

        const u32 zero_parent = 0u;
        void* const actor = decomp::call<void*>(
            kAreaEnterTailSpawnFromRecord,
            reinterpret_cast<void*>(static_cast<uintptr_t>(touch_mgr_ea)),
            &pos,
            1u,
            zero_parent);

        if (actor != nullptr) {
            const u32 slot =
                static_cast<u32>(cursor - second_table_base) / kRecordStride12;
            const u32 capped_slot =
                (slot >= kSecondTableSlotCap) ? kSecondTableSlotCap : slot;
            const u32 actor_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(actor));
            decomp::be32(touch_mgr_ea + kTouchSecondSpawnSlotBaseOff + capped_slot * 4u) =
                decomp::be32(actor_ea + 4u);
        }

        const u32 second_counter =
            decomp::be32(touch_mgr_ea + kTouchCounterSecondTableOff);
        decomp::be32(touch_mgr_ea + kTouchCounterSecondTableOff) = second_counter + 1u;
        cursor += kRecordStride12;
    }
}