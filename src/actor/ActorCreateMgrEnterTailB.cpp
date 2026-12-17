#include <actor/ActorCreateMgrEnterTailB.h>

#include <game_info/CourseInfo.h>
#include <map/Bg.h>
#include <map/CourseData.h>
#include <math/seadBoundBox.h>

#include <cstring>

extern "C" double vm_ldf32(uint32_t ea);
extern "C" double vm_ldf64(uint32_t ea);

namespace {

constexpr u32 kGuestClampCourseFileIndex = 0x0200595Cu;
constexpr u32 kGuestCourseDataFileFromIndex = 0x024BC2DCu;
constexpr u32 kGuestBgGetUnitLayer1 = 0x02685078u;
constexpr u32 kGuestBgSetUnitLayer4 = 0x02685378u;
constexpr u32 kGuestCourseDataFileGetLocation = 0x0269A020u;
constexpr u32 kGuestCourseDataGetFile = 0x0269A2DCu;
constexpr u32 kBgInstanceEa = 0x101DAB94u;

constexpr u32 kEmbeddedSpawnTableBytes = 0x960u;
constexpr u32 kEmbeddedSpawnRecordBytes = 8u;
constexpr u32 kDeferredQueueSlotCount = 0x12Cu;
constexpr u32 kPartitionTableBytes = 0x100u;

constexpr u32 kMgrDeferredQueueHeadOff = 0x420u;
constexpr u32 kMgrDeferredQueueRowBaseOff = 0x422u;
constexpr u32 kMgrDeferredRowFlagBaseOff = 0xD82u;
constexpr u32 kMgrPartitionTableOff = 0x1360u;

constexpr u32 kHalfwordWorldBiasEa = 0x10000AF0u;
constexpr u32 kEnterTailMarginLoEa = 0x10000AE0u;
constexpr u32 kEnterTailMarginHiEa = 0x10000AE4u;

constexpr u32 kCourseInfoMatchFileOff = 0x12u;
constexpr u32 kCourseInfoMatchAreaOff = 0x14u;

f32 biasedHalfwordToWorldFloat(u16 raw)
{
    const u64 bits =
        (static_cast<u64>(0x43300000u) << 32) | static_cast<u32>(raw);
    f64 biased = 0.0;
    std::memcpy(&biased, &bits, sizeof(biased));
    biased -= vm_ldf64(kHalfwordWorldBiasEa);
    return static_cast<f32>(biased);
}

bool partitionLocationOverlapsRecord(
    f32 margin_lo, f32 margin_hi, f32 record_x, f32 neg_record_y, f32 pos_x)
{
    if (pos_x > record_x)
        return false;
    if (record_x > margin_hi)
        return false;
    if (margin_lo > neg_record_y)
        return false;
    if (neg_record_y > margin_hi)
        return false;
    return true;
}

void appendDeferredEnterRow(u8* mgr_bytes, const u8* record)
{
    const u32 mgr_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(mgr_bytes));
    const u16 hw4 =
        decomp::be16(static_cast<u32>(reinterpret_cast<uintptr_t>(record) + 4u));
    const u16 hw6 =
        decomp::be16(static_cast<u32>(reinterpret_cast<uintptr_t>(record) + 6u));

    u16 row = decomp::be16(mgr_ea + kMgrDeferredQueueHeadOff);
    u8* const table = mgr_bytes + kMgrDeferredQueueRowBaseOff;

    if (row < kDeferredQueueSlotCount) {
        u8* const entry = table + static_cast<u32>(row) * kEmbeddedSpawnRecordBytes;
        entry[0] = record[0];
        entry[1] = record[1];
        decomp::be16(static_cast<u32>(reinterpret_cast<uintptr_t>(entry) + 4u)) = hw4;
        decomp::be16(static_cast<u32>(reinterpret_cast<uintptr_t>(entry) + 6u)) = hw6;
    } else {
        table[0] = record[0];
        table[1] = record[1];
        decomp::be16(static_cast<u32>(reinterpret_cast<uintptr_t>(table) + 4u)) = hw4;
        decomp::be16(static_cast<u32>(reinterpret_cast<uintptr_t>(table) + 6u)) = hw6;
    }

    decomp::be16(mgr_ea + kMgrDeferredQueueHeadOff) = static_cast<u16>(row + 1u);
}

void markDeferredRowProcessed(u8* mgr_bytes, u32 slot)
{
    u8* flags = mgr_bytes + kMgrDeferredRowFlagBaseOff;
    if (slot >= kDeferredQueueSlotCount)
        flags[0] = 1u;
    else
        flags[slot] = 1u;
}

u32 deferredRowSlotFromCursor(const u8* table_base, const u8* cursor)
{
    const u32 byte_offset = static_cast<u32>(cursor - table_base);
    u32 slot = byte_offset / kEmbeddedSpawnRecordBytes;
    if (slot >= kDeferredQueueSlotCount)
        slot = kDeferredQueueSlotCount;
    return slot;
}

}  // namespace

// Address: 0x02006B28
void ActorCreateMgr::spawnAreaEnterCourseTaskTailB_()
{
    u8* const mgr_bytes = reinterpret_cast<u8*>(this);

    CourseInfo* const course_info = CourseInfo::instance();
    const u32 info_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(course_info));
    const u8 match_file =
        *reinterpret_cast<const u8*>(static_cast<uintptr_t>(info_ea) + kCourseInfoMatchFileOff);
    const u8 match_area =
        *reinterpret_cast<const u8*>(static_cast<uintptr_t>(info_ea) + kCourseInfoMatchAreaOff);

    const u8 file_index =
        decomp::call<u8>(kGuestClampCourseFileIndex);
    CourseData* const course_data = CourseData::instance();
    u8* const table_base = reinterpret_cast<u8*>(decomp::call<CourseDataFile*>(
        kGuestCourseDataFileFromIndex, course_data, static_cast<u32>(file_index)));
    u8* const table_end = table_base + kEmbeddedSpawnTableBytes;

    Bg* const bg = reinterpret_cast<Bg*>(
        static_cast<uintptr_t>(decomp::be32(kBgInstanceEa)));
    const f32 margin_lo = static_cast<f32>(vm_ldf32(kEnterTailMarginLoEa));
    const f32 margin_hi = static_cast<f32>(vm_ldf32(kEnterTailMarginHiEa));

    for (u8* cursor = table_base; cursor < table_end; cursor += kEmbeddedSpawnRecordBytes) {
        if (cursor[0] == 0xFFu)
            continue;

        const u32 slot = deferredRowSlotFromCursor(table_base, cursor);
        u8* const flag_base = mgr_bytes + kMgrDeferredRowFlagBaseOff;
        const u8 processed =
            (slot >= kDeferredQueueSlotCount) ? flag_base[0] : flag_base[slot];
        if (processed != 0u)
            continue;

        if (cursor[0] != match_file || cursor[1] != match_area)
            continue;

        const u32 cursor_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(cursor));
        const u16 grid_x = decomp::be16(cursor_ea + 4u);
        const u16 grid_y = decomp::be16(cursor_ea + 6u);
        const f32 record_x = biasedHalfwordToWorldFloat(grid_x);
        const f32 neg_record_y = -biasedHalfwordToWorldFloat(grid_y);

        u32 visibility_miss = 1u;
        const u8 partition_head = mgr_bytes[kMgrPartitionTableOff];
        if (partition_head != 0xFFu) {
            const u8* const partition = mgr_bytes + kMgrPartitionTableOff;
            for (u32 part_index = 0; part_index < kPartitionTableBytes; ++part_index) {
                const u8* const part_ptr = partition + part_index;
                if (*part_ptr == 0xFFu)
                    break;

                CourseDataFile* const course_file = decomp::call<CourseDataFile*>(
                    kGuestCourseDataGetFile, course_data, static_cast<u32>(match_file));
                const u8 loc_id = *part_ptr;

                sead::BoundBox2f loc_scratch{};
                decomp::call<const Location*>(
                    kGuestCourseDataFileGetLocation,
                    course_file,
                    &loc_scratch,
                    static_cast<u32>(loc_id));

                const u32 scratch_ea =
                    static_cast<u32>(reinterpret_cast<uintptr_t>(&loc_scratch));
                const f32 pos_x = decomp::bef32(scratch_ea);
                if (partitionLocationOverlapsRecord(
                        margin_lo, margin_hi, record_x, neg_record_y, pos_x)) {
                    visibility_miss = 0u;
                    break;
                }
            }
        }

        void* const unit = decomp::call<void*>(
            kGuestBgGetUnitLayer1, bg, static_cast<u32>(grid_x), static_cast<u32>(grid_y),
            visibility_miss);
        if (unit != nullptr) {
            appendDeferredEnterRow(mgr_bytes, cursor);
            markDeferredRowProcessed(mgr_bytes, slot);
            continue;
        }

        if (visibility_miss != 0u) {
            decomp::call<void>(
                kGuestBgSetUnitLayer4, bg, static_cast<u32>(grid_x), static_cast<u32>(grid_y),
                static_cast<u32>(cursor[0]), 0u, 4u);
            markDeferredRowProcessed(mgr_bytes, slot);
            continue;
        }

        appendDeferredEnterRow(mgr_bytes, cursor);
        markDeferredRowProcessed(mgr_bytes, slot);
    }
}