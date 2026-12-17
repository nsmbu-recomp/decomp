#include <map/BgUnitTableMgr.h>

#include <map/CourseData.h>

extern "C" uint8_t vm_ld8(uint32_t ea);
extern "C" uint32_t vm_ld32(uint32_t ea);
extern "C" void vm_st8(uint32_t ea, uint8_t v);
extern "C" void vm_st32(uint32_t ea, uint32_t v);

namespace {

constexpr u32 kCourseDataInstanceEa = 0x101DB048u;
constexpr u32 kCourseDataGetFile = 0x0269A2DCu;
constexpr u32 kGridMetaPrepareNoop = 0x0268ED1Cu;
constexpr u32 kGridMetaFormatterObjEa = 0x100E52C4u;
constexpr u32 kOsBlockMoveImport = 0xC0D0F722u;

u32 guest_capped_str_len(u32 str_ea)
{
    if (vm_ld8(str_ea) == 0u)
        return 0u;

    u32 len = 0u;
    u32 cursor = str_ea;
    for (;;)
    {
        len += 1u;
        if (len > 0x40000u)
            return 0u;
        cursor += 1u;
        if (vm_ld8(cursor) == 0u)
            return len;
    }
}

u32 slot_ea_for_layer(u32 mgr_ea, u32 file_index, u32 layer_index)
{
    u32 slot = mgr_ea + 0xf0u;
    if (file_index < 4u)
        slot += file_index * 0xb0u;
    if (layer_index < 4u)
        slot += layer_index * 0x2cu;
    return slot;
}

} // namespace

// Address: 0x0268E224
void BgUnitTableMgr::loadCourseGridMeta_()
{
    CourseData* const course_data = reinterpret_cast<CourseData*>(
        static_cast<uintptr_t>(vm_ld32(kCourseDataInstanceEa)));
    const u32 mgr_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(this));
    const u32 entry_sp = decomp::guest_gpr(1);
    const u32 sp = entry_sp - 0x60u;

    u32 src_ptr_ea = sp + 0x10u;

    for (u32 file_index = 0; file_index < 4u; ++file_index)
    {
        CourseDataFile* const file = decomp::call<CourseDataFile*>(
            kCourseDataGetFile, course_data, static_cast<s32>(file_index));

        if (file != nullptr)
        {
            const u32 file_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(file));
            const u32 image_base = vm_ld32(file_ea + 4u);

            vm_st32(sp + 0x10u, image_base);
            vm_st32(sp + 0x14u, image_base + 0x20u);
            vm_st32(sp + 0x18u, image_base + 0x40u);
            vm_st32(sp + 0x1cu, image_base + 0x60u);

            u32 src_table_cursor = src_ptr_ea;

            for (u32 layer_index = 0; layer_index < 4u; ++layer_index)
            {
                const u32 slot_ea = slot_ea_for_layer(mgr_ea, file_index, layer_index);

                const u32 src_data_ea = vm_ld32(src_table_cursor);
                vm_st32(sp + 8u, src_data_ea);
                vm_st32(sp + 0xc, kGridMetaFormatterObjEa);

                void* const scratch = reinterpret_cast<void*>(static_cast<uintptr_t>(sp + 8u));
                void* const src_table_ptr =
                    reinterpret_cast<void*>(static_cast<uintptr_t>(src_table_cursor));
                decomp::call<void>(kGridMetaPrepareNoop, scratch, src_table_ptr);

                u32 copy_len = guest_capped_str_len(src_data_ea);

                const u32 max_len = vm_ld32(slot_ea + 8u);
                if (static_cast<s32>(copy_len) >= static_cast<s32>(max_len))
                    copy_len = max_len - 1u;

                const u32 prepare_fn = vm_ld32(kGridMetaFormatterObjEa + 0x14u);
                decomp::call<void>(prepare_fn, scratch, src_table_ptr);

                const u32 dest_ea = vm_ld32(slot_ea);
                const u32 src_ea = vm_ld32(sp + 8u);
                void* const dest = reinterpret_cast<void*>(static_cast<uintptr_t>(dest_ea));
                void* const src = reinterpret_cast<void*>(static_cast<uintptr_t>(src_ea));
                decomp::call<void>(kOsBlockMoveImport, dest, src, copy_len, 0);

                vm_st8(dest_ea + copy_len, 0u);

                src_table_cursor += 4u;
            }
        }
    }
}

// Address: 0x0268E944
void* BgUnitTableMgr::getBoundUnitArchive_(u32 file, u8 layer) const
{
    u32 offset = 0x10u;
    if (file < 4u)
        offset += file * 12u;
    if (layer < 3u)
        offset += static_cast<u32>(layer) * 4u;

    const u32 mgr_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(this));
    return reinterpret_cast<void*>(static_cast<uintptr_t>(decomp::be32(mgr_ea + offset)));
}