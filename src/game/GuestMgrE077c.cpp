#include <game/GuestMgrE077c.h>

// Address: 0x0284FC4C
void* sub_0284FC4C(sead::Heap* heap)
{
    constexpr u32 kSInstanceEa = 0x101E077Cu;
    constexpr u32 kStaticDisposerEa = 0x101E0780u;
    constexpr u32 kSingletonDisposerVtbl = 0x10145B00u;

    const u32 existing = decomp::be32(kSInstanceEa);
    if (existing != 0)
        return reinterpret_cast<void*>(static_cast<uintptr_t>(existing));

    void* const allocated = decomp::call<void*>(0x029F18DCu, 0x162F0u, heap, 4u);
    const u32 allocated_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(allocated));

    if (allocated_ea != 0)
    {
        decomp::call<void>(0x02A0A2FCu, allocated);
        decomp::be32(allocated_ea + 0xCu) = kSingletonDisposerVtbl;
    }

    decomp::be32(kStaticDisposerEa) = allocated_ea;

    u32 constructed_ea = allocated_ea;
    if (allocated_ea != 0)
        constructed_ea = static_cast<u32>(
            reinterpret_cast<uintptr_t>(decomp::call<void*>(0x0284FB28u, allocated)));

    decomp::be32(kSInstanceEa) = constructed_ea;
    return reinterpret_cast<void*>(static_cast<uintptr_t>(constructed_ea));
}

// Address: 0x0284FCD0
void sub_0284FCD0(void* self)
{
    const u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(self));
    decomp::be32(self_ea + 0x1Cu) = 0u;
    decomp::be32(self_ea + 0x18u) = 0u;
}

namespace {

constexpr u32 kOperatorNew = 0x029F1594u;
constexpr u32 kArrayConstruct = 0x02AFA350u;
constexpr u32 kObjectBytes = 0x162F0u;
constexpr u32 kRingAOff = 0x10u;
constexpr u32 kRingABytes = 0x650u;
constexpr u32 kRingACapacity = 0x190u;
constexpr u32 kArrayAOff = 0x660u;
constexpr u32 kArrayABytes = 0x14B40u;
constexpr u32 kArrayACount = 0x190u;
constexpr u32 kArrayAElemBytes = 0xD4u;
constexpr u32 kArrayACtor = 0x0284D628u;
constexpr u32 kMidOff = 0x151A0u;
constexpr u32 kRingBOff = 0x151A4u;
constexpr u32 kRingBBytes = 0x1A0u;
constexpr u32 kRingBCapacity = 0x64u;
constexpr u32 kArrayBOff = 0x15348u;
constexpr u32 kArrayBBytes = 0xFA0u;
constexpr u32 kArrayBCount = 0x64u;
constexpr u32 kArrayBElemBytes = 0x28u;
constexpr u32 kArrayBCtor = 0x0284EBC0u;
constexpr u32 kTailOff = 0x162E8u;

u32 guest_ea(const void* ptr)
{
    return static_cast<u32>(reinterpret_cast<uintptr_t>(ptr));
}

void* guest_ptr(u32 ea)
{
    return reinterpret_cast<void*>(static_cast<uintptr_t>(ea));
}

u32 member_or_alloc(u32 obj_ea, u32 offset, u32 bytes)
{
    const u32 member_ea = obj_ea + offset;
    if (member_ea != 0u)
        return member_ea;
    return guest_ea(decomp::call<void*>(kOperatorNew, bytes));
}

void init_ptr_ring(u32 ring_ea, u32 capacity)
{
    decomp::be32(ring_ea + 0xCu) = 0u;
    decomp::be32(ring_ea + 8u) = 0u;
    decomp::be32(ring_ea) = ring_ea + 0x10u;
    decomp::be32(ring_ea + 4u) = capacity;
}

void construct_elem_array(u32 array_ea, u32 count, u32 elem_bytes, u32 ctor_ea)
{
    decomp::call<void>(
        kArrayConstruct,
        guest_ptr(array_ea),
        count,
        elem_bytes,
        guest_ptr(ctor_ea));
}

}  // namespace

// Address: 0x0284FB28
void* sub_0284FB28(void* self)
{
    u32 obj_ea = guest_ea(self);
    if (obj_ea == 0u)
    {
        obj_ea = guest_ea(decomp::call<void*>(kOperatorNew, kObjectBytes));
        if (obj_ea == 0u)
            return nullptr;
    }

    const u32 ring_a_ea = member_or_alloc(obj_ea, kRingAOff, kRingABytes);
    if (ring_a_ea != 0u)
        init_ptr_ring(ring_a_ea, kRingACapacity);

    const u32 array_a_ea = member_or_alloc(obj_ea, kArrayAOff, kArrayABytes);
    if (array_a_ea != 0u)
        construct_elem_array(array_a_ea, kArrayACount, kArrayAElemBytes, kArrayACtor);

    decomp::be32(obj_ea + kMidOff) = 0u;

    const u32 ring_b_ea = member_or_alloc(obj_ea, kRingBOff, kRingBBytes);
    if (ring_b_ea != 0u)
        init_ptr_ring(ring_b_ea, kRingBCapacity);

    const u32 array_b_ea = member_or_alloc(obj_ea, kArrayBOff, kArrayBBytes);
    if (array_b_ea != 0u)
        construct_elem_array(array_b_ea, kArrayBCount, kArrayBElemBytes, kArrayBCtor);

    decomp::be32(obj_ea + kTailOff) = 0u;
    return guest_ptr(obj_ea);
}

namespace {

constexpr u32 kElemBytes = 0xD4u;
constexpr u32 kVec3Bytes = 0xCu;
constexpr u32 kBlock74Bytes = 0x30u;
constexpr u32 kStateBytes = 0x24u;
constexpr u32 kStateMethodCtor = 0x029C4A08u;
constexpr u32 kZeroFloatEa = 0x101458C0u;
constexpr u32 kStateBaseVtableEa = 0x1014593Cu;
constexpr u32 kStateFactoryVtableEa = 0x1014591Cu;
constexpr u32 kStateMethodBaseVtableEa = 0x101458E4u;
constexpr u32 kStateMethodVtableEa = 0x101458F4u;
constexpr u32 kStateIdEa = 0x1022D390u;
constexpr u32 kVec5COff = 0x5Cu;
constexpr u32 kVec68Off = 0x68u;
constexpr u32 kBlock74Off = 0x74u;
constexpr u32 kVecA4Off = 0xA4u;
constexpr u32 kStateOff = 0xB0u;

void store_u8(u32 ea, u8 value)
{
    *reinterpret_cast<u8*>(static_cast<uintptr_t>(ea)) = value;
}

void construct_empty_member(u32 self_ea, u32 offset, u32 size)
{
    if (self_ea + offset == 0u)
        decomp::call<void*>(kOperatorNew, size);
}

void write_vec3(u32 vec_ea, f32 value)
{
    decomp::bef32(vec_ea + 4u) = value;
    decomp::bef32(vec_ea) = value;
    decomp::bef32(vec_ea + 8u) = value;
}

}  // namespace

// Address: 0x0284D628
void* sub_0284D628(void* self)
{
    u32 obj_ea = guest_ea(self);
    if (obj_ea == 0u)
    {
        obj_ea = guest_ea(decomp::call<void*>(kOperatorNew, kElemBytes));
        if (obj_ea == 0u)
            return nullptr;
    }

    const f32 zero = decomp::bef32(kZeroFloatEa);

    store_u8(obj_ea + 0x35u, 0u);
    decomp::bef32(obj_ea + 0x54u) = zero;
    decomp::be16(obj_ea + 0x5Au) = 0u;
    store_u8(obj_ea + 0x3Fu, 0u);
    decomp::be16(obj_ea + 0x58u) = 0u;
    store_u8(obj_ea + 0x3Eu, 0u);
    store_u8(obj_ea + 0x36u, 0u);
    store_u8(obj_ea + 0x24u, 0u);
    decomp::be32(obj_ea + 0x4Cu) = 0u;
    store_u8(obj_ea + 0x26u, 0u);
    store_u8(obj_ea + 0x34u, 0u);
    store_u8(obj_ea + 0x40u, 0u);
    decomp::be32(obj_ea + 0x50u) = 0u;
    store_u8(obj_ea + 0x3Du, 0u);
    store_u8(obj_ea + 0x37u, 0u);
    decomp::be32(obj_ea + 0x20u) = 0u;
    decomp::be32(obj_ea + 0x48u) = 0u;
    decomp::be32(obj_ea + 0x28u) = 0u;
    decomp::be32(obj_ea + 0x30u) = 0u;
    store_u8(obj_ea + 0x41u, 0u);
    decomp::be32(obj_ea + 0x18u) = 0u;
    store_u8(obj_ea + 0x3Cu, 0u);
    decomp::be32(obj_ea + 0x38u) = 0u;
    decomp::be32(obj_ea + 0x1Cu) = 0u;
    decomp::be32(obj_ea + 0x44u) = 0u;
    store_u8(obj_ea + 0x25u, 0u);
    decomp::be32(obj_ea + 0x2Cu) = 0u;

    construct_empty_member(obj_ea, kVec5COff, kVec3Bytes);
    construct_empty_member(obj_ea, kVec68Off, kVec3Bytes);
    construct_empty_member(obj_ea, kBlock74Off, kBlock74Bytes);

    u32 vec_a4_ea = obj_ea + kVecA4Off;
    if (vec_a4_ea == 0u)
        vec_a4_ea = guest_ea(decomp::call<void*>(kOperatorNew, kVec3Bytes));
    if (vec_a4_ea != 0u)
        write_vec3(vec_a4_ea, zero);

    u32 state_ea = obj_ea + kStateOff;
    if (state_ea == 0u)
    {
        state_ea = guest_ea(decomp::call<void*>(kOperatorNew, kStateBytes));
        if (state_ea == 0u)
            return guest_ptr(obj_ea);
    }

    decomp::be32(state_ea + 8u) = obj_ea;
    decomp::be32(state_ea + 0xCu) = 0u;
    decomp::be32(state_ea + 4u) = kStateFactoryVtableEa;
    decomp::be32(state_ea) = kStateBaseVtableEa;
    decomp::be32(state_ea + 0x20u) = kStateMethodBaseVtableEa;
    decomp::call<void>(
        kStateMethodCtor,
        guest_ptr(state_ea + 0x10u),
        guest_ptr(state_ea),
        guest_ptr(kStateIdEa));
    decomp::be32(state_ea + 0x20u) = kStateMethodVtableEa;

    return guest_ptr(obj_ea);
}

namespace {

constexpr u32 kArrayBElemCtorBytes = 0x28u;

}  // namespace

// Address: 0x0284EBC0
void* sub_0284EBC0(void* self)
{
    u32 obj_ea = guest_ea(self);
    if (obj_ea == 0u)
    {
        obj_ea = guest_ea(decomp::call<void*>(kOperatorNew, kArrayBElemCtorBytes));
        if (obj_ea == 0u)
            return nullptr;
    }

    decomp::be32(obj_ea + 0xCu) = 0u;
    store_u8(obj_ea + 0x19u, 0u);
    decomp::be32(obj_ea + 0x10u) = 0u;
    decomp::be32(obj_ea + 0x8u) = 0u;
    store_u8(obj_ea + 0x4u, 0u);
    store_u8(obj_ea + 0x1Eu, 0u);
    store_u8(obj_ea + 0x1Bu, 0u);
    store_u8(obj_ea + 0x1Du, 0u);
    store_u8(obj_ea + 0x5u, 0u);
    store_u8(obj_ea + 0x1Cu, 0u);
    decomp::be32(obj_ea + 0x20u) = 0u;
    store_u8(obj_ea + 0x18u, 0u);
    decomp::be32(obj_ea) = 0u;
    decomp::be32(obj_ea + 0x14u) = 0u;
    store_u8(obj_ea + 0x1Au, 0u);

    return guest_ptr(obj_ea);
}

namespace {

constexpr u32 kArrayCookieBytesEa = 0x101E9338u;
constexpr u32 kArrayConstructCore = 0x02AFA1D8u;
constexpr u32 kDecompCallFrame = 0x40u;

}  // namespace

// Address: 0x02AFA350
void* sub_02AFA350(void* array, u32 count, u32 elem_bytes, void* ctor)
{
    u32 cookie_bytes = 0u;
    if (guest_ea(array) == 0u)
        cookie_bytes = decomp::be32(kArrayCookieBytesEa);

    const u32 call_sp = decomp::guest_gpr(1) - kDecompCallFrame;
    decomp::be32(call_sp + 8u) = 0u;
    decomp::be32(call_sp + 0xCu) = 0u;
    decomp::be32(call_sp + 0x10u) = 0u;

    return decomp::call<void*>(
        kArrayConstructCore,
        array,
        count,
        elem_bytes,
        cookie_bytes,
        0u,
        ctor,
        0u,
        0u);
}

namespace {

constexpr u32 kSaveGpRs = 0x02AFF5DCu;
constexpr u32 kRestoreGpRs = 0x02AFF634u;
constexpr u32 kHeapAllocBytes = 0x029F1630u;
constexpr u32 kClearBytes = 0x02AFA55Cu;
constexpr u32 kClearFlagStackOff = 0x10u;

}  // namespace

// Address: 0x02AFA1D8
void* sub_02AFA1D8(void* array, u32 count, u32 elem_bytes, u32 cookie_bytes, void* copy_src, void* ctor, u32 unused, void* alloc)
{
    (void)unused;

    decomp::call<void>(kSaveGpRs, array, count);

    u32 array_ea = guest_ea(array);
    const u32 copy_src_ea = guest_ea(copy_src);
    const u32 ctor_ea = guest_ea(ctor);
    const u32 alloc_ea = guest_ea(alloc);
    const u32 clear_flag = decomp::be32(decomp::guest_gpr(1) + kClearFlagStackOff);

    u32 byte_count = 0u;
    const bool have_cookie_path = array_ea == 0u || cookie_bytes != 0u;
    if (have_cookie_path)
    {
        byte_count = count * elem_bytes;
        if (byte_count == 0u)
            byte_count = 1u;

        if (array_ea == 0u)
        {
            const u32 alloc_bytes = byte_count + cookie_bytes;
            u32 allocated_ea;
            if (alloc_ea == 0u)
                allocated_ea = guest_ea(decomp::call<void*>(kHeapAllocBytes, alloc_bytes, count));
            else
                allocated_ea = guest_ea(decomp::call<void*>(alloc_ea, alloc_bytes, count));

            array_ea = allocated_ea;
            if (allocated_ea != 0u)
                array_ea = allocated_ea + cookie_bytes;
            if (array_ea == 0u)
            {
                decomp::call<void>(kRestoreGpRs, guest_ptr(array_ea));
                return nullptr;
            }
        }

        if (cookie_bytes != 0u)
        {
            const u32 cookie_ea = array_ea - decomp::be32(kArrayCookieBytesEa);
            decomp::be32(cookie_ea) = byte_count;
            decomp::be32(cookie_ea + 4u) = ~count;
        }
    }
    else if (clear_flag != 0u)
    {
        byte_count = count * elem_bytes;
    }

    if (clear_flag != 0u)
        decomp::call<void>(kClearBytes, guest_ptr(array_ea), byte_count);

    if (ctor_ea != 0u)
    {
        u32 elem_ea = array_ea;
        u32 src_ea = copy_src_ea;
        for (s32 index = 0; index < static_cast<s32>(count); ++index)
        {
            if (src_ea == 0u)
            {
                decomp::call<void>(ctor_ea, guest_ptr(elem_ea), 0u);
            }
            else
            {
                decomp::call<void>(ctor_ea, guest_ptr(elem_ea), guest_ptr(src_ea));
                src_ea += elem_bytes;
            }
            elem_ea += elem_bytes;
        }
    }

    decomp::call<void>(kRestoreGpRs, guest_ptr(array_ea));
    return guest_ptr(array_ea);
}

namespace {

constexpr u32 kHeapMgrInstanceEa = 0x101E8040u;
constexpr u32 kGetCurrentHeap = 0x02A0D554u;
constexpr u32 kFindContainHeap = 0x02A0D45Cu;
constexpr u32 kHeapVtableOff = 0x0Cu;
constexpr u32 kHeapTryAllocSlot = 0x34u;
constexpr u32 kHeapFreeSlot = 0x3Cu;
constexpr u32 kDefaultHeapAllocPtrEa = 0x02B08330u;
constexpr u32 kDefaultHeapFreePtrEa = 0x02B08340u;
constexpr u32 kHeapAllocAlign = 4u;

}  // namespace

// Address: 0x029F1630
void* sub_029F1630(u32 bytes)
{
    const u32 heap_mgr_ea = decomp::be32(kHeapMgrInstanceEa);
    if (heap_mgr_ea != 0u)
    {
        const u32 heap_ea = guest_ea(decomp::call<void*>(kGetCurrentHeap, guest_ptr(heap_mgr_ea)));
        if (heap_ea == 0u)
            return nullptr;

        const u32 vtbl_ea = decomp::be32(heap_ea + kHeapVtableOff);
        const u32 try_alloc = decomp::be32(vtbl_ea + kHeapTryAllocSlot);
        return decomp::call<void*>(try_alloc, guest_ptr(heap_ea), bytes, kHeapAllocAlign);
    }

    const u32 default_alloc = decomp::be32(kDefaultHeapAllocPtrEa);
    return decomp::call<void*>(default_alloc, bytes);
}

// Address: 0x029F1594
void* sub_029F1594(u32 bytes)
{
    const u32 heap_mgr_ea = decomp::be32(kHeapMgrInstanceEa);
    if (heap_mgr_ea != 0u)
    {
        const u32 heap_ea = guest_ea(decomp::call<void*>(kGetCurrentHeap, guest_ptr(heap_mgr_ea)));
        if (heap_ea == 0u)
            return nullptr;

        const u32 vtbl_ea = decomp::be32(heap_ea + kHeapVtableOff);
        const u32 try_alloc = decomp::be32(vtbl_ea + kHeapTryAllocSlot);
        return decomp::call<void*>(try_alloc, guest_ptr(heap_ea), bytes, kHeapAllocAlign);
    }

    const u32 default_alloc = decomp::be32(kDefaultHeapAllocPtrEa);
    return decomp::call<void*>(default_alloc, bytes);
}

// Address: 0x029F18DC
void* sub_029F18DC(u32 bytes, sead::Heap* heap, s32 alignment)
{
    u32 heap_ea = guest_ea(heap);
    if (heap_ea == 0u)
    {
        const u32 heap_mgr_ea = decomp::be32(kHeapMgrInstanceEa);
        heap_ea = guest_ea(decomp::call<void*>(kGetCurrentHeap, guest_ptr(heap_mgr_ea)));
        if (heap_ea == 0u)
            return nullptr;
    }

    const u32 vtbl_ea = decomp::be32(heap_ea + kHeapVtableOff);
    const u32 try_alloc = decomp::be32(vtbl_ea + kHeapTryAllocSlot);
    return decomp::call<void*>(try_alloc, guest_ptr(heap_ea), bytes, static_cast<u32>(alignment));
}

// Address: 0x029F1748
void sub_029F1748(void* ptr)
{
    const u32 ptr_ea = guest_ea(ptr);
    if (ptr_ea == 0u)
        return;

    const u32 heap_mgr_ea = decomp::be32(kHeapMgrInstanceEa);
    if (heap_mgr_ea != 0u)
    {
        const u32 heap_ea = guest_ea(
            decomp::call<void*>(kFindContainHeap, guest_ptr(heap_mgr_ea), guest_ptr(ptr_ea)));
        if (heap_ea == 0u)
            return;

        const u32 vtbl_ea = decomp::be32(heap_ea + kHeapVtableOff);
        const u32 free_fn = decomp::be32(vtbl_ea + kHeapFreeSlot);
        decomp::call<void>(free_fn, guest_ptr(heap_ea), guest_ptr(ptr_ea));
        return;
    }

    const u32 default_free = decomp::be32(kDefaultHeapFreePtrEa);
    decomp::call<void>(default_free, guest_ptr(ptr_ea));
}

// Address: 0x029F1858
void* sub_029F1858(u32 bytes, sead::Heap* heap, s32 alignment)
{
    u32 heap_ea = guest_ea(heap);
    if (heap_ea == 0u)
    {
        const u32 heap_mgr_ea = decomp::be32(kHeapMgrInstanceEa);
        heap_ea = guest_ea(decomp::call<void*>(kGetCurrentHeap, guest_ptr(heap_mgr_ea)));
        if (heap_ea == 0u)
            return nullptr;
    }

    const u32 vtbl_ea = decomp::be32(heap_ea + kHeapVtableOff);
    const u32 try_alloc = decomp::be32(vtbl_ea + kHeapTryAllocSlot);
    return decomp::call<void*>(try_alloc, guest_ptr(heap_ea), bytes, static_cast<u32>(alignment));
}

// Address: 0x029F1E88
void sub_029F1E88(void* self, s32 count, void* buffer)
{
    if (count <= 0)
        return;

    const u32 buffer_ea = guest_ea(buffer);
    if (buffer_ea == 0u)
        return;

    const u32 self_ea = guest_ea(self);
    decomp::be32(self_ea + 0x4u) = static_cast<u32>(count);
    decomp::be32(self_ea + 0x8u) = buffer_ea;
    decomp::be32(self_ea) = 0u;
}

namespace {

constexpr u32 kRandomGetU32 = 0x02A13780u;

}  // namespace

// Address: 0x029F1FD4
void sub_029F1FD4(void* self, void* random)
{
    const u32 self_ea = guest_ea(self);
    s32 remaining = static_cast<s32>(decomp::be32(self_ea));
    if (remaining <= 1)
        return;

    while (remaining > 1)
    {
        const u32 roll = decomp::call<u32>(kRandomGetU32, random);
        const u32 pick = static_cast<u32>(
            (static_cast<u64>(roll) * static_cast<u32>(remaining)) >> 32);
        remaining -= 1;

        const u32 last_off = static_cast<u32>(remaining) * 4u;
        const u32 pick_off = pick * 4u;
        u32 buffer_ea = decomp::be32(self_ea + 0x8u);
        const u32 last_value = decomp::be32(buffer_ea + last_off);
        const u32 pick_value = decomp::be32(buffer_ea + pick_off);
        decomp::be32(buffer_ea + last_off) = pick_value;
        buffer_ea = decomp::be32(self_ea + 0x8u);
        decomp::be32(buffer_ea + pick_off) = last_value;
    }
}

namespace {

constexpr u32 kTextureRendererBaseBytes = 0x30u;
constexpr u32 kZeroTranslationEa = 0x100BE4E4u;
constexpr u32 kMatrix34SetTranslation = 0x02046174u;
constexpr u32 kTextureRendererBaseCtorFrame = 0x18u;
constexpr u32 kTranslationVecOff = 8u;

}  // namespace

// Address: 0x02500304
void* sub_02500304(void* self)
{
    u32 obj_ea = guest_ea(self);
    if (obj_ea == 0u)
    {
        obj_ea = guest_ea(decomp::call<void*>(kOperatorNew, kTextureRendererBaseBytes));
        if (obj_ea == 0u)
            return nullptr;
    }

    if (obj_ea == 0u)
        (void)decomp::call<void*>(kOperatorNew, kTextureRendererBaseBytes);

    const u32 frame_sp = decomp::guest_gpr(1) - kTextureRendererBaseCtorFrame;
    const f32 zero = decomp::bef32(kZeroTranslationEa);
    decomp::bef32(frame_sp + kTranslationVecOff + 4u) = zero;
    decomp::bef32(frame_sp + kTranslationVecOff + 8u) = zero;
    decomp::bef32(frame_sp + kTranslationVecOff) = zero;

    decomp::call<void>(
        kMatrix34SetTranslation,
        guest_ptr(obj_ea),
        guest_ptr(frame_sp + kTranslationVecOff));
    return guest_ptr(obj_ea);
}

// Address: 0x02046150
void sub_02046150(void* self, s32 column, void* vec)
{
    const u32 self_ea = guest_ea(self);
    const u32 vec_ea = guest_ea(vec);
    const u32 col_off = static_cast<u32>(column) * 4u;

    decomp::bef32(self_ea + col_off) = decomp::bef32(vec_ea);
    decomp::bef32(self_ea + 0x10u + col_off) = decomp::bef32(vec_ea + 4u);
    decomp::bef32(self_ea + 0x20u + col_off) = decomp::bef32(vec_ea + 8u);
}

// Address: 0x02A06818
void sub_02A06818(void* self, f32 top, f32 bottom, f32 left, f32 right)
{
    const u32 self_ea = guest_ea(self);
    decomp::bef32(self_ea + 0x9Cu) = top;
    decomp::bef32(self_ea + 0xA8u) = right;
    store_u8(self_ea, 1u);
    decomp::bef32(self_ea + 0xA4u) = left;
    decomp::bef32(self_ea + 0xA0u) = bottom;
}

namespace {

constexpr u32 kProjectionBytes = 0x94u;
constexpr u32 kProjectionMatrixBytes = 0x40u;
constexpr u32 kProjectionVtblEa = 0x10190988u;
constexpr u32 kDefaultDevicePostureEa = 0x101F8004u;
constexpr u32 kDefaultDeviceZScaleEa = 0x101F8008u;
constexpr u32 kDefaultDeviceZOffsetEa = 0x101F800Cu;
constexpr u32 kProjectionMatrixOff = 0x4u;
constexpr u32 kProjectionDeviceMatrixOff = 0x44u;
constexpr u32 kProjectionDevicePostureOff = 0x84u;
constexpr u32 kProjectionDeviceZScaleOff = 0x88u;
constexpr u32 kProjectionDeviceZOffsetOff = 0x8Cu;
constexpr u32 kProjectionVtblOff = 0x90u;

}  // namespace

// Address: 0x02A05900
void* sub_02A05900(void* self)
{
    u32 obj_ea = guest_ea(self);
    if (obj_ea == 0u)
    {
        obj_ea = guest_ea(decomp::call<void*>(kOperatorNew, kProjectionBytes));
        if (obj_ea == 0u)
            return nullptr;
    }

    store_u8(obj_ea + 1u, 1u);
    decomp::be32(obj_ea + kProjectionVtblOff) = kProjectionVtblEa;
    store_u8(obj_ea, 1u);

    if (obj_ea + kProjectionMatrixOff == 0u)
        decomp::call<void*>(kOperatorNew, kProjectionMatrixBytes);
    if (obj_ea + kProjectionDeviceMatrixOff == 0u)
        decomp::call<void*>(kOperatorNew, kProjectionMatrixBytes);

    decomp::be32(obj_ea + kProjectionDevicePostureOff) = decomp::be32(kDefaultDevicePostureEa);
    decomp::bef32(obj_ea + kProjectionDeviceZScaleOff) = decomp::bef32(kDefaultDeviceZScaleEa);
    decomp::bef32(obj_ea + kProjectionDeviceZOffsetOff) = decomp::bef32(kDefaultDeviceZOffsetEa);
    return guest_ptr(obj_ea);
}

namespace {

constexpr u32 kFinalKoopaShadowLayerBytes = 0x1154u;
constexpr u32 kRenderObjLayerBaseCtor = 0x024FC968u;
constexpr u32 kDepthShadowCtor = 0x02A46128u;
constexpr u32 kShadowLayerIDisposerCtor = 0x02A0A2FCu;
constexpr u32 kShadowLayerVtblEa = 0x100BE3C4u;
constexpr u32 kShadowEmptyNameEa = 0x100BE338u;
constexpr u32 kDepthShadowFtxbEa = 0x100BE33Cu;
constexpr u32 kShadowSafeStringVtblEa = 0x100BE230u;
constexpr u32 kDrawMethodDisposerVtblEa = 0x101A8054u;
constexpr u32 kShadowDelegateBaseVtblEa = 0x100BE218u;
constexpr u32 kShadowDelegateVtblEa = 0x100BE2D0u;
constexpr u32 kShadowNearEa = 0x100BE328u;
constexpr u32 kShadowFarEa = 0x100BE32Cu;
constexpr u32 kShadowVecXzEa = 0x100BE330u;
constexpr u32 kShadowVecYEa = 0x100BE334u;
constexpr u32 kShadowLayerVtblOff = 0x0Cu;
constexpr u32 kDepthShadowOff = 0x42Cu;
constexpr u32 kShadowFtxbRelOff = 0x10DCu;
constexpr u32 kShadowEmptyNameRelOff = 0x10E0u;
constexpr u32 kShadowFlagOff = 0x10F4u;
constexpr u32 kDrawMethodOff = 0x10F8u;
constexpr u32 kDrawMethodNameOff = 0x1108u;
constexpr u32 kDrawMethodDisposerVtblOff = 0x1104u;
constexpr u32 kDrawMethodTypeOff = 0x1110u;
constexpr u32 kDrawMethodPriorityOff = 0x1114u;
constexpr u32 kDrawMethodDelegateOff = 0x1118u;
constexpr u32 kShadowCameraOff = 0x1138u;
constexpr u32 kShadowNearOff = 0x113Cu;
constexpr u32 kShadowFarOff = 0x1140u;
constexpr u32 kShadowVecOff = 0x1144u;
constexpr u32 kShadowEnableOff = 0x1150u;
constexpr u32 kShadowUnkOff = 0x1151u;
constexpr u32 kShadowSafeStringBytes = 8u;
constexpr u32 kShadowDelegateBytes = 0x10u;
constexpr u32 kShadowVecBytes = 0xCu;

u32 shadow_member_or_alloc(u32 member_ea, u32 bytes)
{
    if (member_ea != 0u)
        return member_ea;
    return guest_ea(decomp::call<void*>(kOperatorNew, bytes));
}

}  // namespace

// Address: 0x024FF0E0
void* sub_024FF0E0(void* self)
{
    u32 obj_ea = guest_ea(self);
    if (obj_ea == 0u)
    {
        obj_ea = guest_ea(decomp::call<void*>(kOperatorNew, kFinalKoopaShadowLayerBytes));
        if (obj_ea == 0u)
            return nullptr;
    }

    decomp::call<void>(kRenderObjLayerBaseCtor, guest_ptr(obj_ea));
    decomp::be32(obj_ea + kShadowLayerVtblOff) = kShadowLayerVtblEa;
    decomp::call<void>(kDepthShadowCtor, guest_ptr(obj_ea + kDepthShadowOff));

    decomp::be32(obj_ea + kShadowFlagOff) = 0u;
    decomp::call<void>(kShadowLayerIDisposerCtor, guest_ptr(obj_ea + kDrawMethodOff));

    const u32 name_ea = shadow_member_or_alloc(obj_ea + kDrawMethodNameOff, kShadowSafeStringBytes);
    if (name_ea != 0u)
    {
        decomp::be32(name_ea) = kShadowEmptyNameEa;
        decomp::be32(name_ea + 4u) = kShadowSafeStringVtblEa;
    }

    decomp::be32(obj_ea + kDrawMethodTypeOff) = 0u;
    decomp::be32(obj_ea + kDrawMethodPriorityOff) = 0u;
    decomp::be32(obj_ea + kDrawMethodDisposerVtblOff) = kDrawMethodDisposerVtblEa;

    const u32 delegate_ea = obj_ea + kDrawMethodDelegateOff;
    if (delegate_ea != 0u)
    {
        const u32 write_ea = shadow_member_or_alloc(delegate_ea, kShadowDelegateBytes);
        if (write_ea != 0u)
        {
            decomp::be32(write_ea + 0xCu) = 0u;
            decomp::be16(write_ea + 8u) = 0u;
            decomp::be32(write_ea) = kShadowDelegateBaseVtblEa;
            decomp::be16(write_ea + 0xAu) = 0u;
            decomp::be32(write_ea + 4u) = 0u;
        }
        decomp::be32(delegate_ea) = kShadowDelegateVtblEa;
    }

    decomp::bef32(obj_ea + kShadowNearOff) = decomp::bef32(kShadowNearEa);
    decomp::be32(obj_ea + kShadowCameraOff) = 0u;
    decomp::bef32(obj_ea + kShadowFarOff) = decomp::bef32(kShadowFarEa);

    const u32 vec_ea = shadow_member_or_alloc(obj_ea + kShadowVecOff, kShadowVecBytes);
    if (vec_ea != 0u)
    {
        const f32 xz = decomp::bef32(kShadowVecXzEa);
        const f32 y = decomp::bef32(kShadowVecYEa);
        decomp::bef32(vec_ea + 8u) = xz;
        decomp::bef32(vec_ea + 4u) = y;
        decomp::bef32(vec_ea) = xz;
    }

    store_u8(obj_ea + kShadowUnkOff, 0u);
    store_u8(obj_ea + kShadowEnableOff, 1u);
    decomp::be32(obj_ea + kShadowFtxbRelOff) = kDepthShadowFtxbEa - (obj_ea + kShadowFtxbRelOff);
    decomp::be32(obj_ea + kShadowEmptyNameRelOff) =
        kShadowEmptyNameEa - (obj_ea + kShadowEmptyNameRelOff);
    return guest_ptr(obj_ea);
}

namespace {

constexpr u32 kRenderObjLayerBaseBytes = 0x42Cu;
constexpr u32 kProcLayerBaseCtor = 0x024F9290u;
constexpr u32 kRenderObjLayerBaseVtblEa = 0x100BDCE8u;
constexpr u32 kRenderObjLayerBaseVtblOff = 0x0Cu;
constexpr u32 kRenderMgrOff = 0x420u;
constexpr u32 kViewIndexOff = 0x424u;
constexpr u32 kLayerUnkOff = 0x428u;

}  // namespace

// Address: 0x024FC968
void* sub_024FC968(void* self)
{
    u32 obj_ea = guest_ea(self);
    if (obj_ea == 0u)
    {
        obj_ea = guest_ea(decomp::call<void*>(kOperatorNew, kRenderObjLayerBaseBytes));
        if (obj_ea == 0u)
            return nullptr;
    }

    decomp::call<void>(kProcLayerBaseCtor, guest_ptr(obj_ea));
    decomp::be32(obj_ea + kRenderMgrOff) = 0u;
    decomp::be32(obj_ea + kRenderObjLayerBaseVtblOff) = kRenderObjLayerBaseVtblEa;
    decomp::be32(obj_ea + kViewIndexOff) = 0xFFFFFFFFu;
    decomp::be32(obj_ea + kLayerUnkOff) = 0u;
    return guest_ptr(obj_ea);
}

namespace {

constexpr u32 kProcLayerBaseBytes = 0x420u;
constexpr u32 kAglLayerCtor = 0x02A383CCu;
constexpr u32 kProcLayerBaseVtblEa = 0x100BD6B8u;
constexpr u32 kProcLayerBaseVtblOff = 0x0Cu;
constexpr u32 kProcLayerBaseFlagOff = 0x41Cu;

}  // namespace

// Address: 0x024F9290
void* sub_024F9290(void* self)
{
    u32 obj_ea = guest_ea(self);
    if (obj_ea == 0u)
    {
        obj_ea = guest_ea(decomp::call<void*>(kOperatorNew, kProcLayerBaseBytes));
        if (obj_ea == 0u)
            return nullptr;
    }

    decomp::call<void>(kAglLayerCtor, guest_ptr(obj_ea));
    store_u8(obj_ea + kProcLayerBaseFlagOff, 0u);
    decomp::be32(obj_ea + kProcLayerBaseVtblOff) = kProcLayerBaseVtblEa;
    return guest_ptr(obj_ea);
}
