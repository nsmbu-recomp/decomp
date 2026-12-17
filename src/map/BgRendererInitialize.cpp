#include <map/BgRenderer.h>

extern "C" uint32_t vm_ld32(uint32_t ea);
extern "C" void vm_st16(uint32_t ea, uint16_t v);
extern "C" void vm_st32(uint32_t ea, uint32_t v);
extern "C" void vm_stf32(uint32_t ea, double d);
extern "C" double vm_ldf32(uint32_t ea);

namespace {

constexpr u32 kShaderHolderPtrEa = 0x101D2D9Cu;
constexpr u32 kDefaultHeapPtrEa = 0x101F8040u;
constexpr u32 kSafeStringBaseEa = 0x100E54ECu;
constexpr u32 kNameBgRendererEa = 0x100E5728u;

constexpr u32 kShaderBgRendererEa = 0x100E56BCu;
constexpr u32 kShaderLavaLineEa = 0x100E56C8u;
constexpr u32 kShaderNormalRotateEa = 0x100E56E0u;
constexpr u32 kShaderMaskEa = 0x100E5714u;
constexpr u32 kShaderDarkMaskEa = 0x100E56FCu;

constexpr u32 kGetShaderArchive = 0x024FE57Cu;
constexpr u32 kSearchShaderProgramIndex = 0x02A245A8u;
constexpr u32 kSub_02A1E2E0 = 0x02A1E2E0u;
constexpr u32 kSub_02A26F24 = 0x02A26F24u;
constexpr u32 kSub_02A26F88 = 0x02A26F88u;
constexpr u32 kSub_02A26880 = 0x02A26880u;
constexpr u32 kSub_02A26A80 = 0x02A26A80u;
constexpr u32 kSub_02A26B94 = 0x02A26B94u;
constexpr u32 kSub_02A270EC = 0x02A270ECu;
constexpr u32 kSub_0269A614 = 0x0269A614u;
constexpr u32 kSub_02A5069C = 0x02A5069Cu;
constexpr u32 kSub_02A0D554 = 0x02A0D554u;
constexpr u32 kSub_024DB718 = 0x024DB718u;
constexpr u32 kSub_029F1594 = 0x029F1594u;
constexpr u32 kSub_02A2587C = 0x02A2587Cu;

inline u32 obj_ea(const BgRenderer* self, u32 off)
{
    return static_cast<u32>(reinterpret_cast<uintptr_t>(self)) + off;
}

inline void g_st16(u32 ea, u16 v)
{
    vm_st16(ea, v);
}

inline void g_st32(u32 ea, u32 v)
{
    vm_st32(ea, v);
}

inline void g_stf32(u32 ea, f32 v)
{
    vm_stf32(ea, static_cast<double>(v));
}

inline f32 ro_f32(u32 ea)
{
    return static_cast<f32>(vm_ldf32(ea));
}

u32 shader_program_ptr(u32 archive_ea, s32 index)
{
    if (index < 0)
        return 0u;
    const u32 count = vm_ld32(archive_ea + 0x18u);
    if (static_cast<u32>(index) >= count)
        return 0u;
    const u32 array = vm_ld32(archive_ea + 0x1Cu);
    return array + static_cast<u32>(index) * 0x60u;
}

u32 lookup_shader_program(BgRenderer* self, u32 frame_sp, u32 archive_ea, u32 name_ea, u32 store_off)
{
    const u32 str_arg = frame_sp + 8u;
    g_st32(frame_sp + 0xCu, kSafeStringBaseEa);
    g_st32(str_arg, name_ea);
    const s32 index =
        static_cast<s32>(decomp::call<u32>(kSearchShaderProgramIndex, archive_ea, str_arg));
    g_st32(obj_ea(self, store_off), shader_program_ptr(archive_ea, index));
    return vm_ld32(obj_ea(self, 0x6300u));
}

void write_float_block_65fc(BgRenderer* self)
{
    const u32 base = obj_ea(self, 0x65FCu);
    const f32 f12 = ro_f32(0x100E56B0u);
    const f32 f11 = ro_f32(0x100E56ACu);
    const f32 f31 = ro_f32(0x100E5698u);
    const f32 f30 = ro_f32(0x100E569Cu);
    g_stf32(base + 0x30u, f12);
    g_stf32(base + 0xCu, f31);
    g_stf32(base + 0u, f11);
    g_stf32(base + 0x3Cu, f30);
    g_stf32(base + 0x20u, f30);
    g_stf32(base + 4u, f30);
    g_stf32(base + 0x10u, f30);
    g_stf32(base + 0x24u, f30);
    g_stf32(base + 0x40u, f11);
    g_stf32(base + 8u, f12);
    g_stf32(base + 0x18u, f30);
    g_stf32(base + 0x34u, f31);
    g_stf32(base + 0x38u, f31);
    g_stf32(base + 0x44u, f12);
    g_stf32(base + 0x28u, f11);
    g_stf32(base + 0x4Cu, f31);
    g_stf32(base + 0x1Cu, f12);
    g_stf32(base + 0x2Cu, f11);
    g_stf32(base + 0x48u, f30);
    g_stf32(base + 0x14u, f30);
}

void write_float_block_7990(BgRenderer* self)
{
    const u32 base = obj_ea(self, 0x7990u);
    const f32 f31 = ro_f32(0x100E5698u);
    const f32 f30 = ro_f32(0x100E569Cu);
    const f32 f0 = ro_f32(0x100E56B4u);
    const f32 f13 = ro_f32(0x100E56B8u);
    g_stf32(base + 0x38u, f31);
    g_stf32(base + 0x30u, f31);
    g_stf32(base + 8u, f31);
    g_stf32(base + 0x18u, f13);
    g_stf32(base + 0u, f0);
    g_stf32(base + 0x3Cu, f13);
    g_stf32(base + 4u, f13);
    g_stf32(base + 0x14u, f13);
    g_stf32(base + 0x10u, f30);
    g_stf32(base + 0x34u, f31);
    g_stf32(base + 0x24u, f30);
    g_stf32(base + 0x1Cu, f31);
    g_stf32(base + 0x28u, f0);
    g_stf32(base + 0xCu, f31);
    g_stf32(base + 0x40u, f0);
    g_stf32(base + 0x4Cu, f31);
    g_stf32(base + 0x44u, f31);
    g_stf32(base + 0x48u, f30);
    g_stf32(base + 0x20u, f30);
    g_stf32(base + 0x2Cu, f0);
}

u32 alloc_0x1a0_maybe_ctor()
{
    u32 p = decomp::call<u32>(kSub_029F1594, 0x1A0u, 3u);
    if (p != 0u)
        p = decomp::call<u32>(kSub_02A2587C, p, 3u);
    return p;
}

void heap_alloc_grid(BgRenderer* self, u32 heap)
{
    const u32 slot_base = obj_ea(self, 0x14u);
    for (s32 band = 0; band < 8; ++band)
    {
        u32 store = slot_base + static_cast<u32>(band) * 0x10u - 4u;
        for (s32 slot = 0; slot < 4; ++slot)
        {
            const u32 vtable = vm_ld32(heap + 0xCu);
            const u32 method = vm_ld32(vtable + 0x34u);
            const u32 alloc_ptr = decomp::call<u32>(method, heap, 0x28000u, 0x20u);
            store += 4u;
            g_st32(store, alloc_ptr);
        }
    }
}

} // namespace

// Address: 0x0268F7F0
void BgRenderer::initialize(u32 param)
{
    /* Retail prologue `stwu r1, -0x60(r1)` — stack locals live below the incoming SP. */
    const u32 frame_sp = decomp::guest_gpr(1) - 0x60u;
    const u32 str_arg = frame_sp + 8u;
    g_st32(frame_sp + 0xCu, kSafeStringBaseEa);
    g_st32(str_arg, kShaderBgRendererEa);

    const u32 shader_holder = vm_ld32(kShaderHolderPtrEa);
    u32 archive = decomp::call<u32>(kGetShaderArchive, shader_holder, str_arg);
    g_st32(obj_ea(this, 0x6300u), archive);

    archive = lookup_shader_program(this, frame_sp, archive, kShaderBgRendererEa, 0x6304u);
    archive = lookup_shader_program(this, frame_sp, archive, kShaderLavaLineEa, 0x6308u);
    archive = lookup_shader_program(this, frame_sp, archive, kShaderNormalRotateEa, 0x630Cu);
    archive = lookup_shader_program(this, frame_sp, archive, kShaderMaskEa, 0x65F4u);
    lookup_shader_program(this, frame_sp, archive, kShaderDarkMaskEa, 0x65F8u);

    {
        u32 index_cursor = obj_ea(this, 0x88u);
        for (u32 index_val = 0; index_val < 0x2000u; index_val += 4u)
        {
            index_cursor += 0xCu;
            g_st16(index_cursor, static_cast<u16>(index_val));
            const u16 v2 = static_cast<u16>(index_val + 2u);
            const u16 v1 = static_cast<u16>(index_val + 1u);
            const u16 v3 = static_cast<u16>(index_val + 3u);
            g_st16(index_cursor + 8u, v2);
            g_st16(index_cursor + 6u, v1);
            g_st16(index_cursor + 0xAu, v3);
            g_st16(index_cursor + 2u, v2);
            g_st16(index_cursor + 4u, v1);
        }
    }

    g_st16(obj_ea(this, 0x79E0u), 0u);
    g_st16(obj_ea(this, 0x664Eu), 2u);
    g_st16(obj_ea(this, 0x6656u), 3u);
    g_st16(obj_ea(this, 0x6654u), 2u);
    g_st16(obj_ea(this, 0x79E8u), 2u);
    g_st16(obj_ea(this, 0x79EAu), 3u);
    g_st16(obj_ea(this, 0x79E2u), 2u);
    g_st16(obj_ea(this, 0x6652u), 1u);
    g_st16(obj_ea(this, 0x79E4u), 1u);
    g_st16(obj_ea(this, 0x79E6u), 1u);
    g_st16(obj_ea(this, 0x664Cu), 0u);
    g_st16(obj_ea(this, 0x6650u), 1u);

    g_st32(obj_ea(this, 0x65DCu), 4u);
    decomp::call<void>(kSub_02A1E2E0, obj_ea(this, 0x65D8u), obj_ea(this, 0x94u), 4u, 0x3000u);
    decomp::call<void>(kSub_02A1E2E0, obj_ea(this, 0x6920u), obj_ea(this, 0x664Cu), 4u, 6u);
    g_st32(obj_ea(this, 0x6924u), 4u);
    decomp::call<void>(kSub_02A1E2E0, obj_ea(this, 0x7CB4u), obj_ea(this, 0x79E0u), 4u, 6u);
    g_st32(obj_ea(this, 0x7CB8u), 4u);

    u32 heap = param;
    if (param == 0u)
        heap = decomp::call<u32>(kSub_02A0D554, vm_ld32(kDefaultHeapPtrEa));

    heap_alloc_grid(this, heap);

    const u32 src14 = vm_ld32(obj_ea(this, 0x14u));
    decomp::call<void>(kSub_02A26F24, obj_ea(this, 0x6310u), src14, 0x14u, 0x2FFF8000u);
    decomp::call<void>(kSub_02A26F88, obj_ea(this, 0x6310u), 0u, 0x811u, 0u);
    decomp::call<void>(kSub_02A26F88, obj_ea(this, 0x6310u), 1u, 0x80Du, 0xCu);

    decomp::call<void>(kSub_02A26F24, obj_ea(this, 0x6658u), obj_ea(this, 0x65FCu), 0x14u, 0x50u);
    decomp::call<void>(kSub_02A26F88, obj_ea(this, 0x6658u), 0u, 0x811u, 0u);
    decomp::call<void>(kSub_02A26F88, obj_ea(this, 0x6658u), 1u, 0x80Du, 0xCu);

    decomp::call<void>(kSub_02A26F24, obj_ea(this, 0x79ECu), obj_ea(this, 0x7990u), 0x14u, 0x50u);
    decomp::call<void>(kSub_02A26F88, obj_ea(this, 0x79ECu), 0u, 0x811u, 0u);
    decomp::call<void>(kSub_02A26F88, obj_ea(this, 0x79ECu), 1u, 0x80Du, 0xCu);

    decomp::call<void>(kSub_02A26880, obj_ea(this, 0x64E4u), 1u, 0u);
    decomp::call<void>(kSub_02A26A80, obj_ea(this, 0x64E4u), 0u, obj_ea(this, 0x6310u), 0u);
    decomp::call<void>(kSub_02A26A80, obj_ea(this, 0x64E4u), 3u, obj_ea(this, 0x6310u), 1u);
    decomp::call<void>(kSub_02A26B94, obj_ea(this, 0x64E4u), 3u);

    decomp::call<void>(kSub_02A26880, obj_ea(this, 0x682Cu), 1u, 0u);
    decomp::call<void>(kSub_02A26A80, obj_ea(this, 0x682Cu), 0u, obj_ea(this, 0x6658u), 0u);
    decomp::call<void>(kSub_02A26A80, obj_ea(this, 0x682Cu), 3u, obj_ea(this, 0x6658u), 1u);
    decomp::call<void>(kSub_02A26B94, obj_ea(this, 0x682Cu), 3u);

    decomp::call<void>(kSub_02A26880, obj_ea(this, 0x7BC0u), 1u, 0u);
    decomp::call<void>(kSub_02A26A80, obj_ea(this, 0x7BC0u), 0u, obj_ea(this, 0x79ECu), 0u);
    decomp::call<void>(kSub_02A26A80, obj_ea(this, 0x7BC0u), 3u, obj_ea(this, 0x79ECu), 1u);
    decomp::call<void>(kSub_02A26B94, obj_ea(this, 0x7BC0u), 3u);

    g_st32(obj_ea(this, 0x65F0u), alloc_0x1a0_maybe_ctor());
    g_st32(obj_ea(this, 0x798Cu), alloc_0x1a0_maybe_ctor());
    g_st32(obj_ea(this, 0x78A4u), alloc_0x1a0_maybe_ctor());
    g_st32(obj_ea(this, 0x6938u), alloc_0x1a0_maybe_ctor());
    g_st32(obj_ea(this, 0x693Cu), alloc_0x1a0_maybe_ctor());
    g_st32(obj_ea(this, 0x6940u), alloc_0x1a0_maybe_ctor());

    write_float_block_65fc(this);
    g_st32(obj_ea(this, 0x6818u), obj_ea(this, 0x65FCu));
    decomp::call<void>(kSub_02A270EC, obj_ea(this, 0x6658u), 0u, vm_ld32(obj_ea(this, 0x6824u)));

    write_float_block_7990(this);
    g_st32(obj_ea(this, 0x7BACu), obj_ea(this, 0x7990u));
    decomp::call<void>(kSub_02A270EC, obj_ea(this, 0x79ECu), 0u, vm_ld32(obj_ea(this, 0x7BB8u)));

    decomp::call<void>(kSub_024DB718, obj_ea(this, 0x7CCCu), param);
    decomp::call<void>(kSub_0269A614, obj_ea(this, 0x88DCu), param);
    decomp::call<void>(kSub_0269A614, obj_ea(this, 0xD9ECu), param);

    g_st32(frame_sp + 0x14u, kSafeStringBaseEa);
    g_st32(frame_sp + 0x10u, kNameBgRendererEa);
    decomp::call<void>(kSub_02A5069C, obj_ea(this, 0x60E0u), 1u, frame_sp + 0x10u, 0u);
}