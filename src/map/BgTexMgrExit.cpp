#include <map/BgTexMgr.h>

namespace {

constexpr u32 kAglRendererInstanceEa = 0x101F8A2Cu;
constexpr u32 kRenderObjLayerBaseTypeGuardEa = 0x101E9E60u;
constexpr u32 kRenderObjLayerBaseTypeInfoEa = 0x101EA074u;
constexpr u32 kRenderObjLayerBaseTypeInfoVtblEa = 0x100E5930u;
constexpr u32 kBgUpdateLayerIndex = 6u;
constexpr u32 kLayerVptrOff = 0x0Cu;
constexpr u32 kCheckDerivedSlotOff = 0x14u;
constexpr u32 kLayerRenderMgrOff = 0x420u;
constexpr u32 kRenderMgrCallbackOff = 0x4B4u;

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

constexpr u32 kInitializeFrame = 0xD8u;
constexpr u32 kBgUnitTableMgrEa = 0x101DAFC0u;
constexpr u32 kMetaEntryForFileLayer = 0x0268E3A0u;
constexpr u32 kLoadTextureFromMeta = 0x026939B4u;
constexpr u32 kFixedSafeStringFormat = 0x02A0F1E4u;
constexpr u32 kTextureInvalidateGpuCache = 0x02A24A5Cu;
constexpr u32 kRenderTargetApplyTexture = 0x024D6070u;
constexpr u32 kDebugTexturePageSetUp = 0x02A5069Cu;
constexpr u32 kOrthoProjectionSetTblr = 0x02A06818u;
constexpr u32 kVector3Normalize = 0x0205A5F4u;
constexpr u32 kSafeStringVtblEa = 0x100E5848u;
constexpr u32 kFixedSafeStringVtblEa = 0x100E58A0u;
constexpr u32 kDebugPageNameEa = 0x100E5ACCu;
constexpr u32 kBgTexFormatEa = 0x100E5A94u;
constexpr u32 kBgTexNmlFormatEa = 0x100E5AB8u;
constexpr u32 kPaNameJyotyuEa = 0x100E5AD8u;
constexpr u32 kPaNameChikaEa = 0x100E5AE4u;
constexpr u32 kPaNameSetsugenEa = 0x100E5A80u;
constexpr u32 kPaNameYouganEa = 0x100E5AA4u;
constexpr u32 kPaNameYougan2Ea = 0x100E5AF8u;
constexpr u32 kAnimeNameTableEa = 0x1022E888u;
constexpr u32 kAnimeDelayPtrTableEa = 0x101DB01Cu;
constexpr u32 kAnimeFrameMaxTableEa = 0x100E5A38u;
constexpr u32 kAnimeReverseTableEa = 0x100E5A5Cu;
constexpr u32 kTexOff = 0x14u;
constexpr u32 kFlagOff = 0x284u;
constexpr u32 kNmlOff = 0x28Cu;
constexpr u32 kTexColorTargetOff = 0x4FCu;
constexpr u32 kTexRenderBufferColorOff = 0x67Cu;
constexpr u32 kNmlColorTargetOff = 0x6A0u;
constexpr u32 kNmlRenderBufferColorOff = 0x820u;
constexpr u32 kProjectionOff = 0x844u;
constexpr u32 kCameraOff = 0x8F0u;
constexpr u32 kCameraVptrOff = 0x30u;
constexpr u32 kCameraPosOff = 0x924u;
constexpr u32 kCameraAtOff = 0x930u;
constexpr u32 kCameraUpOff = 0x93Cu;
constexpr u32 kAnimeTexOff = 0x948u;
constexpr u32 kAnimeParamOff = 0xCF0u;
constexpr u32 kPaTypeOff = 0xDA4u;
constexpr u32 kDebugTexturePageOff = 0xDA8u;
constexpr u32 kProjectionNearOff = 0x8D8u;
constexpr u32 kProjectionFarOff = 0x8DCu;
constexpr u32 kTextureBytes = 0x9Cu;
constexpr u32 kAnimeParamBytes = 0x14u;
constexpr u32 kSafeStringCapacity = 0x40u;
constexpr u32 kMetaVtblOff = 4u;
constexpr u32 kVirtualSlot14 = 0x14u;
constexpr u32 kDoUpdateMatrixSlot = 0x24u;
constexpr u32 kSafeStringCompareLimit = 0x40001u;
constexpr u32 kCtorFrame = 0x50u;
constexpr u32 kBgTexMgrBytes = 0xF88u;
constexpr u32 kHeapAllocBare = 0x029F1594u;
constexpr u32 kArrayConstruct = 0x02AFA350u;
constexpr u32 kTextureDataCtor = 0x02A249A0u;
constexpr u32 kRenderTargetColorCtor = 0x02A1EFDCu;
constexpr u32 kRenderBufferCtor = 0x02A1EADCu;
constexpr u32 kOrthoProjectionCtor = 0x02A06518u;
constexpr u32 kOrthoCameraCtor = 0x02A04D54u;
constexpr u32 kDebugTexturePageCtor = 0x02A50420u;
constexpr u32 kRenderCallbackVtblEa = 0x100E58F8u;
constexpr u32 kRenderBufferWidthEa = 0x100E5A68u;
constexpr u32 kRenderBufferHeightEa = 0x100E5A6Cu;
constexpr u32 kRenderBufferOriginEa = 0x100E5A70u;
constexpr u32 kRenderCallbackOff = 0x10u;
constexpr u32 kTexArrayBytes = 0x270u;
constexpr u32 kNmlArrayBytes = 0x270u;
constexpr u32 kAnimeTexArrayBytes = 0x3A8u;
constexpr u32 kAnimeParamArrayBytes = 0xB4u;
constexpr u32 kFlagBytes = 4u;
constexpr u32 kTexRenderBufferOff = 0x650u;
constexpr u32 kNmlRenderBufferOff = 0x7F4u;
constexpr u32 kTailFlagOff = 0xF84u;
constexpr u32 kLoadTextureFromMetaFrame = 0x18u;
constexpr u32 kResMgrInstanceEa = 0x101E7D94u;
constexpr u32 kHeapInstanceEa = 0x101E8000u;
constexpr u32 kGetFileFromArchiveRes = 0x029D3CF4u;
constexpr u32 kHeapLock = 0x02A07A54u;
constexpr u32 kTextureDataLoad = 0x02A24F38u;
constexpr u32 kHeapUnlock = 0x02A07AF8u;

void* guest_ptr(u32 ea)
{
    return reinterpret_cast<void*>(static_cast<uintptr_t>(ea));
}

inline bool addic_addr_is_zero(u32 base, u32 offset)
{
    return base + offset == 0u;
}

void initSafeString_(u32 str_ea, u32 text_ea)
{
    guest_word(str_ea, text_ea);
    guest_word(str_ea + 4u, kSafeStringVtblEa);
}

void initFixedSafeString_(u32 frame_sp)
{
    const u32 str_ea = frame_sp + 0x30u;
    const u32 buf_ea = frame_sp + 0x3Cu;
    guest_byte(buf_ea + (kSafeStringCapacity - 1u), 0u);
    guest_word(frame_sp + 0x38u, kSafeStringCapacity);
    guest_word(str_ea, buf_ea);
    guest_word(str_ea + 4u, kFixedSafeStringVtblEa);
    guest_byte(buf_ea, 0u);
}

u32 metaEntry_(u32 file_no, u32 layer)
{
    const u32 mgr_ea = guest_word(kBgUnitTableMgrEa);
    return static_cast<u32>(reinterpret_cast<uintptr_t>(
        decomp::call<void*>(kMetaEntryForFileLayer, guest_ptr(mgr_ea), file_no, layer)));
}

void prepareMeta_(u32 meta_ea, u32 file_no)
{
    const u32 vtbl = guest_word(meta_ea + kMetaVtblOff);
    const u32 fn = guest_word(vtbl + kVirtualSlot14);
    decomp::call<void>(fn, guest_ptr(meta_ea), file_no);
}

void assureSafeString_(u32 str_ea)
{
    const u32 vtbl = guest_word(str_ea + 4u);
    const u32 fn = guest_word(vtbl + kVirtualSlot14);
    decomp::call<void>(fn, guest_ptr(str_ea));
}

bool guestCStrEqual_(u32 lhs, u32 rhs)
{
    if (lhs == rhs)
        return true;

    u32 left = lhs - 1u;
    u32 right = rhs - 1u;
    for (u32 i = 0; i < kSafeStringCompareLimit; ++i)
    {
        left += 1u;
        right += 1u;
        const u8 a = guest_byte(left);
        const u8 b = guest_byte(right);
        if (a != b)
            return false;
        if (a == 0u)
            return true;
    }
    return false;
}

bool metaNameEquals_(u32 meta_ea, u32 file_no, u32 str_ea, u32 text_ea)
{
    initSafeString_(str_ea, text_ea);
    const u32 meta_name = guest_word(meta_ea);
    prepareMeta_(meta_ea, file_no);
    prepareMeta_(meta_ea, decomp::guest_gpr(4));
    assureSafeString_(str_ea);
    return guestCStrEqual_(meta_name, guest_word(str_ea));
}

void loadTextureSlot_(u32 tex_base, u32 index, u32 slot_count, u32 meta_ea, u32 path_ea, u32 heap_ea)
{
    const u32 slot = (index < slot_count) ? index : 0u;
    decomp::call<void>(
        kLoadTextureFromMeta,
        guest_ptr(tex_base + slot * kTextureBytes),
        guest_ptr(meta_ea),
        guest_ptr(path_ea),
        heap_ea);
}

void invalidateTextureSlot_(u32 tex_base, u32 index, u32 slot_count)
{
    const u32 slot = (index < slot_count) ? index : 0u;
    decomp::call<void>(kTextureInvalidateGpuCache, guest_ptr(tex_base + slot * kTextureBytes));
}

void loadNamedLayerTextures_(
    u32 self_ea,
    u32 file_no,
    u32 heap_ea,
    u32 frame_sp,
    u32 tex_off,
    u32 format_ea,
    u32 flag_shift)
{
    for (u32 layer = 0; layer < 4u; ++layer)
    {
        const u32 meta_ea = metaEntry_(file_no, layer);
        const u32 name_ea = guest_word(meta_ea);
        if (guest_byte(name_ea) == 0u)
            continue;

        initFixedSafeString_(frame_sp);
        const u32 meta_vt = guest_word(meta_ea + kMetaVtblOff);
        const u32 prepare_fn = guest_word(meta_vt + kVirtualSlot14);
        decomp::call<void>(prepare_fn, guest_ptr(meta_ea), guest_word(meta_ea));

        decomp::call<void>(
            kFixedSafeStringFormat,
            guest_ptr(frame_sp + 0x30u),
            guest_ptr(format_ea),
            guest_word(meta_ea));

        loadTextureSlot_(self_ea + tex_off, layer, 4u, meta_ea, frame_sp + 0x30u, heap_ea);
        guest_word(self_ea + kFlagOff, guest_word(self_ea + kFlagOff) | (1u << (layer + flag_shift)));
        if (layer != 0u)
            invalidateTextureSlot_(self_ea + tex_off, layer, 4u);
    }
}

void loadAnimeTexture_(u32 self_ea, u32 meta_ea, u32 index, u32 heap_ea)
{
    const u32 slot = (index < 6u) ? index : 0u;
    decomp::call<void>(
        kLoadTextureFromMeta,
        guest_ptr(self_ea + kAnimeTexOff + slot * kTextureBytes),
        guest_ptr(meta_ea),
        guest_ptr(kAnimeNameTableEa + index * 8u),
        heap_ea);
}

void initAnimeParam_(u32 self_ea, u32 index)
{
    const u32 param_ea = self_ea + kAnimeParamOff + ((index < 9u) ? index : 0u) * kAnimeParamBytes;
    guest_byte(param_ea + 0u, 1u);
    guest_byte(param_ea + 1u, guest_byte(kAnimeReverseTableEa + index));
    guest_word(param_ea + 4u, guest_word(kAnimeDelayPtrTableEa + index * 4u));
    guest_word(param_ea + 8u, guest_word(kAnimeFrameMaxTableEa + index * 4u));
    guest_word(param_ea + 0xCu, 0u);
    guest_word(param_ea + 0x10u, 0u);
}

u32 allocIfMemberNull_(u32 self_ea, u32 off, u32 bytes)
{
    u32 ea = self_ea + off;
    if (ea != 0u)
        return ea;

    return static_cast<u32>(reinterpret_cast<uintptr_t>(
        decomp::call<void*>(kHeapAllocBare, bytes)));
}

void constructTextureArray_(u32 self_ea, u32 off, u32 bytes, u32 count)
{
    const u32 ea = allocIfMemberNull_(self_ea, off, bytes);
    if (ea == 0u)
        return;

    decomp::call<void>(
        kArrayConstruct,
        guest_ptr(ea),
        count,
        kTextureBytes,
        guest_ptr(kTextureDataCtor));
}

void constructRenderBuffer_(u32 buffer_ea, u32 size_ea, f32 origin, f32 width, f32 height)
{
    decomp::bef32(size_ea) = width;
    decomp::bef32(size_ea + 4u) = height;
    decomp::call<void>(
        kRenderBufferCtor,
        guest_ptr(buffer_ea),
        guest_ptr(size_ea),
        origin,
        origin,
        width,
        height);
}

}  // namespace

// Address: 0x026945F8
void BgTexMgr::sub_026945F8()
{
    (void)this;

    const u32 renderer_ea = guest_word(kAglRendererInstanceEa);
    const u32 layer_num = guest_word(renderer_ea + 0xDA8u);
    u32 layer_slot = guest_word(renderer_ea + 0xDACu);
    if (layer_num > kBgUpdateLayerIndex)
        layer_slot += kBgUpdateLayerIndex * 4u;

    u32 layer_ea = guest_word(layer_slot);

    if (guest_word(kRenderObjLayerBaseTypeGuardEa) == 0u)
    {
        guest_word(kRenderObjLayerBaseTypeGuardEa, 1u);
        guest_word(kRenderObjLayerBaseTypeInfoEa, kRenderObjLayerBaseTypeInfoVtblEa);
    }

    if (layer_ea != 0u)
    {
        const u32 vtbl = guest_word(layer_ea + kLayerVptrOff);
        const u32 check_derived = guest_word(vtbl + kCheckDerivedSlotOff);
        if (decomp::call<u32>(check_derived, layer_ea, kRenderObjLayerBaseTypeInfoEa) == 0u)
            layer_ea = 0u;
    }

    const u32 render_mgr_ea = guest_word(layer_ea + kLayerRenderMgrOff);
    guest_word(render_mgr_ea + kRenderMgrCallbackOff, 0u);
}

// Address: 0x0269383C
BgTexMgr* BgTexMgr::createInstance(sead::Heap* heap)
{
    constexpr u32 kSInstanceEa = 0x101DB014u;
    constexpr u32 kStaticDisposerEa = 0x101DB018u;
    constexpr u32 kSingletonDisposerVtbl = 0x100E5BFCu;

    const u32 existing = decomp::be32(kSInstanceEa);
    if (existing != 0)
        return reinterpret_cast<BgTexMgr*>(static_cast<uintptr_t>(existing));

    void* const allocated = decomp::call<void*>(0x029F18DCu, 0xF88u, heap, 4u);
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
            reinterpret_cast<uintptr_t>(decomp::call<void*>(0x02693668u, allocated)));

    decomp::be32(kSInstanceEa) = constructed_ea;
    return reinterpret_cast<BgTexMgr*>(static_cast<uintptr_t>(constructed_ea));
}

// Address: 0x02693A24
void BgTexMgr::initialize(u32 file_no, sead::Heap* heap)
{
    const u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(this));
    const u32 heap_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(heap));
    const u32 frame_sp = decomp::guest_gpr(1) - kInitializeFrame;

    initSafeString_(frame_sp + 0x7Cu, kDebugPageNameEa);
    decomp::call<void>(
        kDebugTexturePageSetUp,
        guest_ptr(self_ea + kDebugTexturePageOff),
        1u,
        guest_ptr(frame_sp + 0x7Cu),
        0u);

    loadNamedLayerTextures_(self_ea, file_no, heap_ea, frame_sp, kTexOff, kBgTexFormatEa, 0u);

    decomp::call<void>(
        kRenderTargetApplyTexture,
        guest_ptr(self_ea + kTexColorTargetOff),
        guest_ptr(self_ea + kTexOff));
    guest_word(self_ea + kTexRenderBufferColorOff, self_ea + kTexColorTargetOff);

    const u32 layer0_meta = metaEntry_(file_no, 0u);
    for (u32 i = 0; i < 3u; ++i)
        loadAnimeTexture_(self_ea, layer0_meta, i, heap_ea);

    for (u32 i = 0; i < 3u; ++i)
        initAnimeParam_(self_ea, i);

    bool pa_main = true;
    if (!metaNameEquals_(layer0_meta, file_no, frame_sp + 0x08u, kPaNameJyotyuEa) &&
        !metaNameEquals_(layer0_meta, file_no, frame_sp + 0x10u, kPaNameChikaEa) &&
        !metaNameEquals_(layer0_meta, file_no, frame_sp + 0x18u, kPaNameSetsugenEa) &&
        !metaNameEquals_(layer0_meta, file_no, frame_sp + 0x20u, kPaNameYouganEa) &&
        !metaNameEquals_(layer0_meta, file_no, frame_sp + 0x28u, kPaNameYougan2Ea))
    {
        pa_main = false;
    }
    guest_word(self_ea + kPaTypeOff, pa_main ? 1u : 0u);

    if (pa_main)
    {
        loadAnimeTexture_(self_ea, layer0_meta, 3u, heap_ea);
        for (u32 i = 3; i < 7u; ++i)
            initAnimeParam_(self_ea, i);
        loadAnimeTexture_(self_ea, layer0_meta, 4u, heap_ea);
        loadAnimeTexture_(self_ea, layer0_meta, 5u, heap_ea);
    }

    for (u32 i = 7; i < 9u; ++i)
        initAnimeParam_(self_ea, i);

    loadNamedLayerTextures_(self_ea, file_no, heap_ea, frame_sp, kNmlOff, kBgTexNmlFormatEa, 4u);

    decomp::call<void>(
        kRenderTargetApplyTexture,
        guest_ptr(self_ea + kNmlColorTargetOff),
        guest_ptr(self_ea + kNmlOff));
    guest_word(self_ea + kNmlRenderBufferColorOff, self_ea + kNmlColorTargetOff);

    decomp::call<void>(
        kOrthoProjectionSetTblr,
        guest_ptr(self_ea + kProjectionOff),
        512.0f,
        0.0f,
        0.0f,
        2048.0f);
    decomp::bef32(self_ea + kProjectionFarOff) = 0.0f;
    decomp::bef32(self_ea + kCameraUpOff) = 0.0f;
    decomp::bef32(self_ea + kCameraPosOff) = 0.0f;
    decomp::bef32(self_ea + kCameraUpOff + 8u) = 0.0f;
    decomp::bef32(self_ea + kCameraPosOff + 8u) = 0.0f;
    decomp::bef32(self_ea + kCameraAtOff + 8u) = -1.0f;
    decomp::bef32(self_ea + kCameraAtOff) = 0.0f;
    decomp::bef32(self_ea + kProjectionFarOff) = 10000.0f;
    decomp::bef32(self_ea + kCameraAtOff + 4u) = 0.0f;
    decomp::bef32(self_ea + kCameraPosOff + 4u) = 0.0f;
    guest_byte(self_ea + kProjectionOff, 1u);
    decomp::bef32(self_ea + kProjectionNearOff) = 0.0f;
    decomp::bef32(self_ea + kCameraUpOff + 4u) = 1.0f;
    decomp::call<void>(kVector3Normalize, guest_ptr(self_ea + kCameraUpOff));

    const u32 camera_ea = self_ea + kCameraOff;
    const u32 camera_vtbl = guest_word(camera_ea + kCameraVptrOff);
    const u32 update_fn = guest_word(camera_vtbl + kDoUpdateMatrixSlot);
    decomp::call<void>(update_fn, guest_ptr(camera_ea), guest_ptr(camera_ea));
}

// Address: 0x02693668
BgTexMgr::BgTexMgr()
{
    u32 self_ea = decomp::guest_gpr(3);
    if (self_ea == 0u)
    {
        self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(
            decomp::call<void*>(kHeapAllocBare, kBgTexMgrBytes)));
        if (self_ea == 0u)
            return;
    }

    guest_word(self_ea + kRenderCallbackOff, kRenderCallbackVtblEa);
    constructTextureArray_(self_ea, kTexOff, kTexArrayBytes, 4u);

    const u32 flag_ea = allocIfMemberNull_(self_ea, kFlagOff, kFlagBytes);
    if (flag_ea != 0u)
        guest_word(flag_ea, 0u);

    constructTextureArray_(self_ea, kNmlOff, kNmlArrayBytes, 4u);

    decomp::call<void>(kRenderTargetColorCtor, guest_ptr(self_ea + kTexColorTargetOff));

    const u32 frame_sp = decomp::guest_gpr(1) - kCtorFrame;
    const f32 origin = decomp::bef32(kRenderBufferOriginEa);
    const f32 width = decomp::bef32(kRenderBufferWidthEa);
    const f32 height = decomp::bef32(kRenderBufferHeightEa);
    constructRenderBuffer_(self_ea + kTexRenderBufferOff, frame_sp + 8u, origin, width, height);

    decomp::call<void>(kRenderTargetColorCtor, guest_ptr(self_ea + kNmlColorTargetOff));
    constructRenderBuffer_(self_ea + kNmlRenderBufferOff, frame_sp + 0x10u, origin, width, height);

    decomp::call<void>(kOrthoProjectionCtor, guest_ptr(self_ea + kProjectionOff));
    decomp::call<void>(kOrthoCameraCtor, guest_ptr(self_ea + kCameraOff));
    constructTextureArray_(self_ea, kAnimeTexOff, kAnimeTexArrayBytes, 6u);

    if (self_ea + kAnimeParamOff == 0u)
        (void)decomp::call<void*>(kHeapAllocBare, kAnimeParamArrayBytes);

    decomp::call<void>(kDebugTexturePageCtor, guest_ptr(self_ea + kDebugTexturePageOff));
    guest_byte(self_ea + kTailFlagOff, 0u);
}

// Address: 0x026939B4
void sub_026939B4(agl::TextureData* texture, void* archive_key, void* filename, sead::Heap* heap)
{
    (void)heap;

    const u32 frame_sp = decomp::guest_gpr(1) - kLoadTextureFromMetaFrame;
    void* const file = decomp::call<void*>(
        kGetFileFromArchiveRes,
        guest_ptr(guest_word(kResMgrInstanceEa)),
        archive_key,
        filename,
        guest_ptr(frame_sp + 8u));

    decomp::call<void>(kHeapLock, guest_ptr(guest_word(kHeapInstanceEa)));
    decomp::call<void>(kTextureDataLoad, texture, file, 0u);
    decomp::call<void>(kHeapUnlock, guest_ptr(guest_word(kHeapInstanceEa)));
}

// Address: 0x02A249A0
agl::TextureData* sub_02A249A0(agl::TextureData* texture)
{
    constexpr u32 kSurfaceOff = 4u;
    constexpr u32 kSurfaceBytes = 0x74u;
    constexpr u32 kMinWidthOff = 0x78u;
    constexpr u32 kMinHeightOff = 0x7Cu;
    constexpr u32 kMinSliceOff = 0x80u;
    constexpr u32 kMaxMipOff = 0x84u;
    constexpr u32 kCompROff = 0x88u;
    constexpr u32 kCompGOff = 0x8Cu;
    constexpr u32 kCompBOff = 0x90u;
    constexpr u32 kCompAOff = 0x94u;
    constexpr u32 kVtblOff = 0x98u;
    constexpr u32 kTextureDataVtblEa = 0x101A4EE0u;
    constexpr u32 kCompSel0 = 4u;
    constexpr u32 kOsBlockSet = 0xF0D46869u;

    u32 texture_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(texture));
    if (texture_ea == 0u)
    {
        texture_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(
            decomp::call<void*>(kHeapAllocBare, kTextureBytes)));
        if (texture_ea == 0u)
            return nullptr;
    }

    guest_word(texture_ea + kMinWidthOff, 1u);
    guest_word(texture_ea + kMinHeightOff, 1u);
    guest_word(texture_ea + kMinSliceOff, 1u);
    guest_word(texture_ea + kMaxMipOff, 1u);
    guest_word(texture_ea + kCompROff, kCompSel0);
    guest_word(texture_ea + kCompGOff, kCompSel0);
    guest_word(texture_ea + kCompBOff, kCompSel0);
    guest_word(texture_ea + kCompAOff, kCompSel0);
    guest_word(texture_ea + kVtblOff, kTextureDataVtblEa);

    decomp::call<void>(
        kOsBlockSet,
        guest_ptr(texture_ea + kSurfaceOff),
        guest_ptr(0u),
        kSurfaceBytes);

    return reinterpret_cast<agl::TextureData*>(static_cast<uintptr_t>(texture_ea));
}

// Address: 0x02A24F38
void sub_02A24F38(agl::TextureData* texture, void* file, u32 index)
{
    constexpr u32 kFrame = 0x90u;
    constexpr u32 kFileHeaderBytes = 0x20u;
    constexpr u32 kBlockHeaderBytes = 0x20u;
    constexpr u32 kBlockTypeOff = 0x10u;
    constexpr u32 kBlockSizeOff = 0x14u;
    constexpr u32 kBlockEnd = 1u;
    constexpr u32 kBlockTextureHeader = 0xBu;
    constexpr u32 kBlockTextureImage = 0xCu;
    constexpr u32 kBlockTextureMip = 0xDu;
    constexpr u32 kSurfaceBytesBeforeMips = 0x40u;
    constexpr u32 kSurfaceImagePtrOff = 0x24u;
    constexpr u32 kSurfaceMipPtrOff = 0x2Cu;
    constexpr u32 kSurfaceNumMipsOff = 0x10u;
    constexpr u32 kInitializeFromSurface = 0x02A2DDF8u;

    const u32 frame_sp = decomp::guest_gpr(1) - kFrame;
    const u32 surface_ea = frame_sp + 8u;
    const u32 file_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(file));

    u32 cursor = file_ea + kFileHeaderBytes;
    u32 header_index = 0u;
    u32 image_index = 0u;
    u32 mip_index = 0u;

    for (;;)
    {
        const u32 type = guest_word(cursor + kBlockTypeOff);
        const u32 size = guest_word(cursor + kBlockSizeOff);
        cursor += kBlockHeaderBytes;

        if (type == kBlockEnd)
        {
            decomp::call<void>(kInitializeFromSurface, texture, guest_ptr(surface_ea));
            return;
        }

        if (type == kBlockTextureHeader)
        {
            const u32 seen = header_index;
            header_index += 1u;
            if (seen == index)
            {
                for (u32 off = 0u; off < kSurfaceBytesBeforeMips; off += 4u)
                {
                    if (off == kSurfaceImagePtrOff || off == kSurfaceMipPtrOff)
                        guest_word(surface_ea + off, 0u);
                    else
                        guest_word(surface_ea + off, guest_word(cursor + off));
                }

                const u32 num_mips = guest_word(cursor + kSurfaceNumMipsOff);
                if (static_cast<s32>(num_mips) != 0)
                {
                    for (u32 mip = 0u; mip < num_mips; ++mip)
                    {
                        guest_word(
                            surface_ea + kSurfaceBytesBeforeMips + mip * 4u,
                            guest_word(cursor + kSurfaceBytesBeforeMips + mip * 4u));
                    }
                }
            }
        }
        else if (type == kBlockTextureImage)
        {
            const u32 seen = image_index;
            image_index += 1u;
            if (seen == index)
                guest_word(surface_ea + kSurfaceImagePtrOff, cursor);
        }
        else if (type == kBlockTextureMip)
        {
            const u32 seen = mip_index;
            mip_index += 1u;
            if (seen == index)
                guest_word(surface_ea + kSurfaceMipPtrOff, cursor);
        }

        cursor += size;
    }
}

// Address: 0x02A24E80
void sub_02A24E80(agl::TextureData* texture, void* surface)
{
    constexpr u32 kSurfaceOff = 4u;
    constexpr u32 kSurfaceWords = 0x1Du;
    constexpr u32 kFormatOff = 0u;
    constexpr u32 kSurfaceFormatOff = 0x18u;
    constexpr u32 kWidthOff = 8u;
    constexpr u32 kHeightOff = 0xCu;
    constexpr u32 kDepthOff = 0x10u;
    constexpr u32 kNumMipsOff = 0x10u;
    constexpr u32 kCompROff = 0x88u;
    constexpr u32 kCompGOff = 0x8Cu;
    constexpr u32 kCompBOff = 0x90u;
    constexpr u32 kCompAOff = 0x94u;
    constexpr u32 kConvFormatGX2ToAGL = 0x02A2DDACu;
    constexpr u32 kInitializeSize = 0x02A24BF0u;
    constexpr u32 kSetMipLevelNum = 0x02A24A24u;
    constexpr u32 kGetDefaultCompSel = 0x02A25864u;

    const u32 texture_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(texture));
    const u32 surface_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(surface));

    for (u32 i = 0u; i < kSurfaceWords; ++i)
        guest_word(texture_ea + kSurfaceOff + i * 4u, guest_word(surface_ea + i * 4u));

    guest_word(
        texture_ea + kFormatOff,
        decomp::call<u32>(kConvFormatGX2ToAGL, guest_word(texture_ea + kSurfaceFormatOff)));

    decomp::call<void>(
        kInitializeSize,
        texture,
        guest_word(texture_ea + kWidthOff),
        guest_word(texture_ea + kHeightOff),
        guest_word(texture_ea + kDepthOff));

    decomp::call<void>(kSetMipLevelNum, texture, guest_word(surface_ea + kNumMipsOff));

    const u32 format = guest_word(texture_ea + kFormatOff);
    guest_word(texture_ea + kCompROff, decomp::call<u32>(kGetDefaultCompSel, format, 0u));
    guest_word(texture_ea + kCompGOff, decomp::call<u32>(kGetDefaultCompSel, format, 1u));
    guest_word(texture_ea + kCompBOff, decomp::call<u32>(kGetDefaultCompSel, format, 2u));
    guest_word(texture_ea + kCompAOff, decomp::call<u32>(kGetDefaultCompSel, format, 3u));
}

// Address: 0x02A2DDF8
void sub_02A2DDF8(agl::TextureData* texture, void* surface)
{
    decomp::call<void>(0x02A24E80u, texture, surface);
}

// Address: 0x02A2DDAC
u32 sub_02A2DDAC(u32 format)
{
    constexpr u32 kGx2FormatTableEa = 0x101E88F0u;
    constexpr u32 kFormatCount = 0x3Cu;

    for (u32 i = 0u; i < kFormatCount; ++i)
    {
        if (format == guest_word(kGx2FormatTableEa + i * 4u))
            return i;
    }
    return 0u;
}

// Address: 0x02A24BF0
void sub_02A24BF0(agl::TextureData* texture, u32 width, u32 height, u32 depth)
{
    constexpr u32 kDimOff = 4u;
    constexpr u32 kWidthOff = 8u;
    constexpr u32 kHeightOff = 0xCu;
    constexpr u32 kDepthOff = 0x10u;
    constexpr u32 kMinWidthOff = 0x78u;
    constexpr u32 kMinHeightOff = 0x7Cu;
    constexpr u32 kMinSliceOff = 0x80u;
    constexpr u32 kMaxMipOff = 0x84u;
    constexpr u32 kDimCube = 3u;
    constexpr u32 kDim1DArray = 4u;
    constexpr u32 kDim2DArray = 5u;
    constexpr u32 kDim2DMsaa = 6u;

    const u32 texture_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(texture));
    const u32 dim = guest_word(texture_ea + kDimOff);

    guest_word(texture_ea + kWidthOff, width);
    guest_word(texture_ea + kHeightOff, height);
    guest_word(texture_ea + kDepthOff, depth);
    guest_word(texture_ea + kMinWidthOff, 1u);
    guest_word(texture_ea + kMinHeightOff, (dim == kDim1DArray) ? height : 1u);

    u32 min_slice = 1u;
    if (dim == kDimCube || dim == kDim2DArray)
        min_slice = depth;
    guest_word(texture_ea + kMinSliceOff, min_slice);

    if (dim == kDim2DMsaa)
    {
        guest_word(texture_ea + kMaxMipOff, 1u);
        return;
    }

    const u32 min_width = guest_word(texture_ea + kMinWidthOff);
    const u32 min_height = guest_word(texture_ea + kMinHeightOff);
    u32 mip = 1u;
    u32 mip_prev = 0u;
    for (;;)
    {
        const s32 width_mip = static_cast<s32>(width >> mip);
        const s32 width_prev = static_cast<s32>(width >> mip_prev);
        const s32 height_mip = static_cast<s32>(height >> mip);
        const s32 height_prev = static_cast<s32>(height >> mip_prev);
        const s32 depth_mip = static_cast<s32>(depth >> mip);
        const s32 depth_prev = static_cast<s32>(depth >> mip_prev);
        const s32 min_width_s = static_cast<s32>(min_width);
        const s32 min_height_s = static_cast<s32>(min_height);
        const s32 min_slice_s = static_cast<s32>(min_slice);

        const u32 size_width_mip = static_cast<u32>((min_width_s > width_mip) ? min_width_s : width_mip);
        const u32 size_width_prev = static_cast<u32>((min_width_s > width_prev) ? min_width_s : width_prev);
        const u32 size_height_mip = static_cast<u32>((min_height_s > height_mip) ? min_height_s : height_mip);
        const u32 size_height_prev = static_cast<u32>((min_height_s > height_prev) ? min_height_s : height_prev);
        const u32 size_slice_mip = static_cast<u32>((min_slice_s > depth_mip) ? min_slice_s : depth_mip);
        const u32 size_slice_prev = static_cast<u32>((min_slice_s > depth_prev) ? min_slice_s : depth_prev);

        if (size_width_mip == size_width_prev &&
            size_height_mip == size_height_prev &&
            size_slice_mip == size_slice_prev)
        {
            guest_word(texture_ea + kMaxMipOff, mip);
            return;
        }

        mip_prev += 1u;
        mip += 1u;
    }
}

// Address: 0x02A24A24
void sub_02A24A24(agl::TextureData* texture, u32 mip_level_num)
{
    constexpr u32 kSurfaceOff = 4u;
    constexpr u32 kNumMipsOff = 0x14u;
    constexpr u32 kMaxMipOff = 0x84u;
    constexpr u32 kCalcSurfaceSizeAndAlignment = 0x02A2DDF4u;

    const u32 texture_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(texture));
    const s32 requested = static_cast<s32>(mip_level_num);
    const s32 max_mip = static_cast<s32>(guest_word(texture_ea + kMaxMipOff));

    u32 clamped = 1u;
    if (requested > 0)
    {
        clamped = mip_level_num;
        if (requested > max_mip)
            clamped = static_cast<u32>(max_mip);
    }

    guest_word(texture_ea + kNumMipsOff, clamped);
    decomp::call<void>(kCalcSurfaceSizeAndAlignment, guest_ptr(texture_ea + kSurfaceOff));
}

// Address: 0x02A25850
u8 sub_02A25850(u32 format)
{
    constexpr u32 kFormatCompressedTableEa = 0x101E810Au;
    return guest_byte(kFormatCompressedTableEa + format * 0x11u);
}

// Address: 0x02A2587C
agl::TextureSampler* sub_02A2587C(agl::TextureSampler* sampler)
{
    constexpr u32 kSamplerBytes = 0x1A0u;
    constexpr u32 kVtblOff = 0x19Cu;
    constexpr u32 kSamplerVtblEa = 0x101A4EFCu;
    constexpr u32 kFilterMagOff = 0x9Cu;
    constexpr u32 kFilterMinOff = 0xA0u;
    constexpr u32 kFilterMipOff = 0xA4u;
    constexpr u32 kWrapXOff = 0xA8u;
    constexpr u32 kWrapYOff = 0xACu;
    constexpr u32 kWrapZOff = 0xB0u;
    constexpr u32 kBorderROff = 0xB4u;
    constexpr u32 kBorderGOff = 0xB8u;
    constexpr u32 kBorderBOff = 0xBCu;
    constexpr u32 kBorderAOff = 0xC0u;
    constexpr u32 kLodMinOff = 0xC4u;
    constexpr u32 kLodMaxOff = 0xC8u;
    constexpr u32 kLodBiasOff = 0xCCu;
    constexpr u32 kMaxAnisoOff = 0xD0u;
    constexpr u32 kReplaceCompSelOff = 0xD4u;
    constexpr u32 kCompROff = 0xD8u;
    constexpr u32 kCompGOff = 0xDCu;
    constexpr u32 kCompBOff = 0xE0u;
    constexpr u32 kCompAOff = 0xE4u;
    constexpr u32 kIsTextureSetOff = 0xE8u;
    constexpr u32 kUnkE9Off = 0xE9u;
    constexpr u32 kDepthCompareEnableOff = 0xEAu;
    constexpr u32 kDepthCompareFuncOff = 0xECu;
    constexpr u32 kGx2SamplerOff = 0xF0u;
    constexpr u32 kFlagOff = 0x199u;
    constexpr u32 kFilterLinear = 1u;
    constexpr u32 kMipFilterLinear = 2u;
    constexpr u32 kWrapClamp = 2u;
    constexpr u32 kAniso1To1 = 0u;
    constexpr u32 kCompR = 0u;
    constexpr u32 kCompG = 1u;
    constexpr u32 kCompB = 2u;
    constexpr u32 kCompA = 3u;
    constexpr u32 kDepthFuncNever = 0u;
    constexpr u32 kGx2ClampClamp = 2u;
    constexpr u32 kGx2FilterBilinear = 1u;
    constexpr u32 kGx2InitSampler = 0x02B03640u;
    constexpr u32 kFlagBytes = 1u;
    constexpr f32 kLodMax = 14.0f;

    u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(sampler));
    if (self_ea == 0u)
    {
        self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(
            decomp::call<void*>(kHeapAllocBare, kSamplerBytes)));
        if (self_ea == 0u)
            return nullptr;
    }

    guest_word(self_ea + kVtblOff, kSamplerVtblEa);
    decomp::call<void>(kTextureDataCtor, guest_ptr(self_ea));

    guest_word(self_ea + kWrapXOff, kWrapClamp);
    guest_word(self_ea + kMaxAnisoOff, kAniso1To1);
    guest_byte(self_ea + kDepthCompareEnableOff, 0u);
    decomp::bef32(self_ea + kLodMaxOff) = kLodMax;
    guest_word(self_ea + kFilterMipOff, kMipFilterLinear);
    decomp::bef32(self_ea + kLodBiasOff) = 0.0f;
    guest_word(self_ea + kWrapZOff, kWrapClamp);
    guest_word(self_ea + kFilterMinOff, kFilterLinear);
    guest_word(self_ea + kCompGOff, kCompG);
    guest_word(self_ea + kFilterMagOff, kFilterLinear);
    guest_word(self_ea + kCompBOff, kCompB);
    decomp::bef32(self_ea + kBorderBOff) = 0.0f;
    decomp::bef32(self_ea + kBorderGOff) = 0.0f;
    guest_word(self_ea + kCompAOff, kCompA);
    guest_word(self_ea + kDepthCompareFuncOff, kDepthFuncNever);
    guest_byte(self_ea + kReplaceCompSelOff, 0u);
    decomp::bef32(self_ea + kBorderROff) = 0.0f;
    guest_word(self_ea + kWrapYOff, kWrapClamp);
    guest_word(self_ea + kCompROff, kCompR);
    guest_byte(self_ea + kUnkE9Off, 0u);
    decomp::bef32(self_ea + kLodMinOff) = 0.0f;
    guest_byte(self_ea + kIsTextureSetOff, 0u);
    decomp::bef32(self_ea + kBorderAOff) = 1.0f;

    u32 flag_ea = self_ea + kFlagOff;
    if (addic_addr_is_zero(self_ea, kFlagOff))
    {
        flag_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(
            decomp::call<void*>(kHeapAllocBare, kFlagBytes)));
        if (flag_ea != 0u)
            guest_byte(flag_ea, 0u);
    }
    else
    {
        guest_byte(flag_ea, 0u);
    }

    decomp::call<void>(
        kGx2InitSampler,
        guest_ptr(self_ea + kGx2SamplerOff),
        kGx2ClampClamp,
        kGx2FilterBilinear);
    guest_byte(self_ea + kFlagOff, 0xFFu);

    return reinterpret_cast<agl::TextureSampler*>(static_cast<uintptr_t>(self_ea));
}

// Address: 0x02A25990
void sub_02A25990(agl::TextureSampler* sampler, const agl::TextureData* texture)
{
    constexpr u32 kTextureCopyBytes = 0x78u;
    constexpr u32 kMinWidthOff = 0x78u;
    constexpr u32 kMinHeightOff = 0x7Cu;
    constexpr u32 kMinSliceOff = 0x80u;
    constexpr u32 kMaxMipOff = 0x84u;
    constexpr u32 kCompROff = 0x88u;
    constexpr u32 kCompGOff = 0x8Cu;
    constexpr u32 kCompBOff = 0x90u;
    constexpr u32 kCompAOff = 0x94u;
    constexpr u32 kIsTextureSetOff = 0xE8u;
    constexpr u32 kSurfaceOff = 4u;
    constexpr u32 kGx2TextureOff = 0xFCu;
    constexpr u32 kSurfaceBytes = 0x74u;
    constexpr u32 kSurfaceDepthOff = 0x108u;
    constexpr u32 kSurfaceNumMipsOff = 0x10Cu;
    constexpr u32 kViewFirstMipOff = 0x170u;
    constexpr u32 kViewNumMipsOff = 0x174u;
    constexpr u32 kViewFirstSliceOff = 0x178u;
    constexpr u32 kViewNumSlicesOff = 0x17Cu;
    constexpr u32 kFlagOff = 0x199u;
    constexpr u32 kFlagTextureAndFilter = 5u;
    constexpr u32 kOsBlockMove = 0x02B07410u;

    const u32 sampler_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(sampler));
    const u32 texture_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(texture));

    for (u32 off = 0u; off < kTextureCopyBytes; off += 4u)
        guest_word(sampler_ea + off, guest_word(texture_ea + off));

    guest_word(sampler_ea + kMinWidthOff, guest_word(texture_ea + kMinWidthOff));
    guest_word(sampler_ea + kMinHeightOff, guest_word(texture_ea + kMinHeightOff));
    guest_word(sampler_ea + kMinSliceOff, guest_word(texture_ea + kMinSliceOff));
    guest_word(sampler_ea + kMaxMipOff, guest_word(texture_ea + kMaxMipOff));
    guest_word(sampler_ea + kCompROff, guest_word(texture_ea + kCompROff));
    guest_word(sampler_ea + kCompGOff, guest_word(texture_ea + kCompGOff));
    guest_word(sampler_ea + kCompBOff, guest_word(texture_ea + kCompBOff));
    guest_word(sampler_ea + kCompAOff, guest_word(texture_ea + kCompAOff));
    guest_byte(sampler_ea + kIsTextureSetOff, 1u);

    decomp::call<void>(
        kOsBlockMove,
        guest_ptr(sampler_ea + kGx2TextureOff),
        guest_ptr(sampler_ea + kSurfaceOff),
        kSurfaceBytes,
        0u);

    guest_word(sampler_ea + kViewNumSlicesOff, guest_word(sampler_ea + kSurfaceDepthOff));
    guest_word(sampler_ea + kViewNumMipsOff, guest_word(sampler_ea + kSurfaceNumMipsOff));
    guest_word(sampler_ea + kViewFirstMipOff, 0u);
    guest_word(sampler_ea + kViewFirstSliceOff, 0u);
    guest_byte(
        sampler_ea + kFlagOff,
        static_cast<u8>(guest_byte(sampler_ea + kFlagOff) | kFlagTextureAndFilter));
}

// Address: 0x02A04A90
sead::LookAtCamera* sub_02A04A90(
    sead::LookAtCamera* camera,
    const sead::Vector3f* pos,
    const sead::Vector3f* at,
    const sead::Vector3f* up)
{
    constexpr u32 kLookAtCameraBytes = 0x58u;
    constexpr u32 kCameraVtblEa = 0x10190824u;
    constexpr u32 kLookAtCameraVtblEa = 0x1019084Cu;
    constexpr u32 kIdentMatrixEa = 0x105EA258u;
    constexpr u32 kMatrixWords = 12u;
    constexpr u32 kCameraVptrOff = 0x30u;
    constexpr u32 kPosOff = 0x34u;
    constexpr u32 kAtOff = 0x40u;
    constexpr u32 kUpOff = 0x4Cu;

    u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(camera));
    if (self_ea == 0u)
    {
        self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(
            decomp::call<void*>(kHeapAllocBare, kLookAtCameraBytes)));
        if (self_ea == 0u)
            return nullptr;
    }

    guest_word(self_ea + kCameraVptrOff, kCameraVtblEa);
    for (u32 i = 0u; i < kMatrixWords; ++i)
        guest_word(self_ea + i * 4u, guest_word(kIdentMatrixEa + i * 4u));
    guest_word(self_ea + kCameraVptrOff, kLookAtCameraVtblEa);

    const u32 pos_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(pos));
    const u32 at_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(at));
    const u32 up_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(up));
    guest_word(self_ea + kPosOff, guest_word(pos_ea));
    guest_word(self_ea + kPosOff + 4u, guest_word(pos_ea + 4u));
    guest_word(self_ea + kPosOff + 8u, guest_word(pos_ea + 8u));
    guest_word(self_ea + kAtOff, guest_word(at_ea));
    guest_word(self_ea + kAtOff + 4u, guest_word(at_ea + 4u));
    guest_word(self_ea + kAtOff + 8u, guest_word(at_ea + 8u));
    guest_word(self_ea + kUpOff, guest_word(up_ea));
    guest_word(self_ea + kUpOff + 4u, guest_word(up_ea + 4u));
    guest_word(self_ea + kUpOff + 8u, guest_word(up_ea + 8u));
    decomp::call<void>(kVector3Normalize, guest_ptr(self_ea + kUpOff));

    return reinterpret_cast<sead::LookAtCamera*>(static_cast<uintptr_t>(self_ea));
}

// Address: 0x02A1EFDC
agl::RenderTargetColor* sub_02A1EFDC(agl::RenderTargetColor* target)
{
    constexpr u32 kRenderTargetColorBytes = 0x154u;
    constexpr u32 kRenderTargetBytes = 0xA8u;
    constexpr u32 kTextureDataCtor = 0x02A249A0u;
    constexpr u32 kOsBlockSet = 0xF0D46869u;
    constexpr u32 kUpdateRegsOff = 0x9Cu;
    constexpr u32 kMipLevelOff = 0xA0u;
    constexpr u32 kSliceOff = 0xA4u;
    constexpr u32 kIsMsaa2DOff = 0xA8u;
    constexpr u32 kAuxBufferSizeOff = 0xACu;
    constexpr u32 kAuxBufferAlignOff = 0xB0u;
    constexpr u32 kAuxBufferPtrOff = 0xB4u;
    constexpr u32 kInnerBufferOff = 0xB8u;
    constexpr u32 kInnerBufferBytes = 0x9Cu;
    constexpr u32 kInnerAuxPtrOff = 0x138u;
    constexpr u32 kAuxBufferAlign = 0x800u;

    u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(target));
    if (self_ea == 0u)
    {
        self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(
            decomp::call<void*>(kHeapAllocBare, kRenderTargetColorBytes)));
        if (self_ea == 0u)
            return nullptr;
    }

    u32 base_ea = self_ea;
    if (base_ea == 0u)
    {
        base_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(
            decomp::call<void*>(kHeapAllocBare, kRenderTargetBytes)));
    }
    if (base_ea != 0u)
    {
        decomp::call<void>(kTextureDataCtor, guest_ptr(base_ea));
        guest_word(base_ea + kSliceOff, 0u);
        guest_word(base_ea + kMipLevelOff, 0u);
        guest_byte(base_ea + kUpdateRegsOff, 1u);
    }

    guest_byte(self_ea + kIsMsaa2DOff, 0u);
    guest_word(self_ea + kAuxBufferSizeOff, 0u);
    guest_word(self_ea + kAuxBufferPtrOff, 0u);
    guest_word(self_ea + kAuxBufferAlignOff, kAuxBufferAlign);
    decomp::call<void>(
        kOsBlockSet,
        guest_ptr(self_ea + kInnerBufferOff),
        guest_ptr(0u),
        kInnerBufferBytes);
    guest_word(self_ea + kInnerAuxPtrOff, 0u);

    return reinterpret_cast<agl::RenderTargetColor*>(static_cast<uintptr_t>(self_ea));
}

// Address: 0x02A06518
sead::OrthoProjection* sub_02A06518(sead::OrthoProjection* projection)
{
    constexpr u32 kOrthoProjectionBytes = 0xACu;
    constexpr u32 kProjectionCtor = 0x02A05900u;
    constexpr u32 kOrthoProjectionVtblEa = 0x10190A08u;
    constexpr u32 kDirtyOff = 0u;
    constexpr u32 kVtblOff = 0x90u;
    constexpr u32 kNearOff = 0x94u;
    constexpr u32 kFarOff = 0x98u;
    constexpr u32 kTopOff = 0x9Cu;
    constexpr u32 kBottomOff = 0xA0u;
    constexpr u32 kLeftOff = 0xA4u;
    constexpr u32 kRightOff = 0xA8u;
    constexpr f32 kNear = 0.0f;
    constexpr f32 kFar = 1.0f;
    constexpr f32 kTop = 0.5f;
    constexpr f32 kBottom = -0.5f;
    constexpr f32 kLeft = -0.5f;
    constexpr f32 kRight = 0.5f;

    u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(projection));
    if (self_ea == 0u)
    {
        self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(
            decomp::call<void*>(kHeapAllocBare, kOrthoProjectionBytes)));
        if (self_ea == 0u)
            return nullptr;
    }

    decomp::call<void>(kProjectionCtor, guest_ptr(self_ea));
    guest_byte(self_ea + kDirtyOff, 1u);
    guest_word(self_ea + kVtblOff, kOrthoProjectionVtblEa);
    decomp::bef32(self_ea + kLeftOff) = kLeft;
    decomp::bef32(self_ea + kFarOff) = kFar;
    decomp::bef32(self_ea + kNearOff) = kNear;
    decomp::bef32(self_ea + kRightOff) = kRight;
    decomp::bef32(self_ea + kBottomOff) = kBottom;
    decomp::bef32(self_ea + kTopOff) = kTop;

    return reinterpret_cast<sead::OrthoProjection*>(static_cast<uintptr_t>(self_ea));
}

// Address: 0x02A1EADC
agl::RenderBuffer* sub_02A1EADC(
    agl::RenderBuffer* buffer,
    const sead::Vector2f* virtual_size,
    f32 physical_x,
    f32 physical_y,
    f32 physical_w,
    f32 physical_h)
{
    constexpr u32 kRenderBufferBytes = 0x50u;
    constexpr u32 kIDisposerCtor = 0x02A0A2FCu;
    constexpr u32 kLogicalFrameBufferVtblEa = 0x101A4928u;
    constexpr u32 kRenderBufferDisposerVtblEa = 0x101A498Cu;
    constexpr u32 kRenderBufferVtblEa = 0x101A49C4u;
    constexpr u32 kInitialize = 0x02A1E9B4u;
    constexpr u32 kDisposerVtblOff = 0x0Cu;
    constexpr u32 kVirtualSizeOff = 0x10u;
    constexpr u32 kPhysicalAreaOff = 0x18u;
    constexpr u32 kPhysicalAreaBytes = 0x10u;
    constexpr u32 kFrameBufferVtblOff = 0x28u;
    constexpr u32 kColorTargetOff = 0x2Cu;
    constexpr u32 kColorTargetBytes = 0x20u;
    constexpr u32 kMinXOff = 0u;
    constexpr u32 kMinYOff = 4u;
    constexpr u32 kMaxXOff = 8u;
    constexpr u32 kMaxYOff = 0xCu;

    u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(buffer));
    if (self_ea == 0u)
    {
        self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(
            decomp::call<void*>(kHeapAllocBare, kRenderBufferBytes)));
        if (self_ea == 0u)
            return nullptr;
    }

    decomp::call<void>(kIDisposerCtor, guest_ptr(self_ea));
    guest_word(self_ea + kFrameBufferVtblOff, kLogicalFrameBufferVtblEa);

    const u32 size_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(virtual_size));
    guest_word(self_ea + kVirtualSizeOff, guest_word(size_ea));
    guest_word(self_ea + kVirtualSizeOff + 4u, guest_word(size_ea + 4u));

    const f32 max_x = physical_x + physical_w;
    const f32 max_y = physical_y + physical_h;

    u32 area_ea = self_ea + kPhysicalAreaOff;
    if (addic_addr_is_zero(self_ea, kPhysicalAreaOff))
    {
        area_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(
            decomp::call<void*>(kHeapAllocBare, kPhysicalAreaBytes)));
    }
    if (area_ea != 0u)
    {
        if (physical_x < max_x)
        {
            decomp::bef32(area_ea + kMaxXOff) = max_x;
            decomp::bef32(area_ea + kMinXOff) = physical_x;
        }
        else
        {
            decomp::bef32(area_ea + kMaxXOff) = physical_x;
            decomp::bef32(area_ea + kMinXOff) = max_x;
        }

        if (physical_y < max_y)
        {
            decomp::bef32(area_ea + kMaxYOff) = max_y;
            decomp::bef32(area_ea + kMinYOff) = physical_y;
        }
        else
        {
            decomp::bef32(area_ea + kMinYOff) = max_y;
            decomp::bef32(area_ea + kMaxYOff) = physical_y;
        }
    }

    guest_word(self_ea + kDisposerVtblOff, kRenderBufferDisposerVtblEa);
    guest_word(self_ea + kFrameBufferVtblOff, kRenderBufferVtblEa);

    if (addic_addr_is_zero(self_ea, kColorTargetOff))
        (void)decomp::call<void*>(kHeapAllocBare, kColorTargetBytes);

    decomp::call<void>(kInitialize, guest_ptr(self_ea));

    return reinterpret_cast<agl::RenderBuffer*>(static_cast<uintptr_t>(self_ea));
}

// Address: 0x02A1E974
void sub_02A1E974(agl::RenderBuffer* buffer)
{
    constexpr u32 kColorTargetOff = 0x2Cu;
    constexpr u32 kColorTargetCount = 8u;

    const u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(buffer));
    for (u32 i = 0u; i < kColorTargetCount; ++i)
        guest_word(self_ea + kColorTargetOff + i * 4u, 0u);
}

// Address: 0x02A1E9B4
void sub_02A1E9B4(agl::RenderBuffer* buffer)
{
    constexpr u32 kClearColorTargets = 0x02A1E974u;
    constexpr u32 kDepthTargetOff = 0x4Cu;

    const u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(buffer));
    decomp::call<void>(kClearColorTargets, guest_ptr(self_ea));
    guest_word(self_ea + kDepthTargetOff, 0u);
}

// Address: 0x02A04D54
sead::OrthoCamera* sub_02A04D54(sead::OrthoCamera* camera)
{
    constexpr u32 kOrthoCameraBytes = 0x58u;
    constexpr u32 kOrthoCameraCtorFrame = 0x30u;
    constexpr u32 kLookAtCameraCtor = 0x02A04A90u;
    constexpr u32 kOrthoCameraVtblEa = 0x10190874u;
    constexpr u32 kPosOff = 8u;
    constexpr u32 kAtOff = 0x14u;
    constexpr u32 kUpOff = 0x20u;

    u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(camera));
    if (self_ea == 0u)
    {
        self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(
            decomp::call<void*>(kHeapAllocBare, kOrthoCameraBytes)));
        if (self_ea == 0u)
            return nullptr;
    }

    const u32 frame_sp = decomp::guest_gpr(1) - kOrthoCameraCtorFrame;
    decomp::bef32(frame_sp + kPosOff) = 0.0f;
    decomp::bef32(frame_sp + kPosOff + 4u) = 0.0f;
    decomp::bef32(frame_sp + kPosOff + 8u) = 1.0f;
    decomp::bef32(frame_sp + kAtOff) = 0.0f;
    decomp::bef32(frame_sp + kAtOff + 4u) = 0.0f;
    decomp::bef32(frame_sp + kAtOff + 8u) = 0.0f;
    decomp::bef32(frame_sp + kUpOff) = 0.0f;
    decomp::bef32(frame_sp + kUpOff + 4u) = 1.0f;
    decomp::bef32(frame_sp + kUpOff + 8u) = 0.0f;

    decomp::call<void>(
        kLookAtCameraCtor,
        guest_ptr(self_ea),
        guest_ptr(frame_sp + kPosOff),
        guest_ptr(frame_sp + kAtOff),
        guest_ptr(frame_sp + kUpOff));
    guest_word(self_ea + kCameraVptrOff, kOrthoCameraVtblEa);

    return reinterpret_cast<sead::OrthoCamera*>(static_cast<uintptr_t>(self_ea));
}

// Address: 0x02A25864
u32 sub_02A25864(u32 format, u32 channel)
{
    constexpr u32 kDefaultCompSelTableEa = 0x101E84FCu;
    return guest_word(kDefaultCompSelTableEa + format * 16u + channel * 4u);
}

// Address: 0x0268E3A0
void* sub_0268E3A0(void* mgr, u32 file, u32 layer)
{
    u32 slot_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(mgr)) + 0xF0u;
    if (file < 4u)
        slot_ea += file * 0xB0u;
    if (layer < 4u)
        slot_ea += layer * 0x2Cu;
    return reinterpret_cast<void*>(static_cast<uintptr_t>(slot_ea));
}

// Address: 0x02A50420
agl::utl::DebugTexturePage* sub_02A50420(agl::utl::DebugTexturePage* page)
{
    constexpr u32 kDebugTexturePageBytes = 0x1DCu;
    constexpr u32 kDebugTexturePageCtorFrame = 0x30u;
    constexpr u32 kIDisposerCtor = 0x02A0A2FCu;
    constexpr u32 kOsBlockMove = 0x02B07410u;
    constexpr u32 kListNodeOff = 0x10u;
    constexpr u32 kListNodeBytes = 0x10u;
    constexpr u32 kNameOff = 0x20u;
    constexpr u32 kFixedSafeStringBytes = 0x8Cu;
    constexpr u32 kBufferedSafeStringBytes = 0x0Cu;
    constexpr u32 kFixedSafeStringBufOff = 0x0Cu;
    constexpr u32 kFixedSafeStringCap = 0x80u;
    constexpr u32 kFixedSafeStringLastOff = 0x8Bu;
    constexpr u32 kFlagAcOff = 0xACu;
    constexpr u32 kCurrentContextOff = 0xB0u;
    constexpr u32 kContextOff = 0xB4u;
    constexpr u32 kContextBytes = 8u;
    constexpr u32 kBcOff = 0xBCu;
    constexpr u32 k148Off = 0x148u;
    constexpr u32 kFlag1d4Off = 0x1D4u;
    constexpr u32 kFlag1d5Off = 0x1D5u;
    constexpr u32 kFlag1d6Off = 0x1D6u;
    constexpr u32 kWord1d8Off = 0x1D8u;
    constexpr u32 kDisposerVtblOff = 0x0Cu;
    constexpr u32 kDebugTexturePageVtblEa = 0x101A96C0u;
    constexpr u32 kDebugSafeStringVtblEa = 0x101A9600u;
    constexpr u32 kDebugBufferedSafeStringVtblEa = 0x101A9618u;
    constexpr u32 kDebugFixedSafeStringVtblEa = 0x101A9690u;
    constexpr u32 kDebugFixedSafeString128VtblEa = 0x101A96A8u;
    constexpr u32 kEmptyCStrEa = 0x101A9718u;
    constexpr u32 kSafeStringMaxLength = 0x40000u;
    constexpr u32 kStackSafeStringOff = 8u;

    u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(page));
    if (self_ea == 0u)
    {
        self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(
            decomp::call<void*>(kHeapAllocBare, kDebugTexturePageBytes)));
        if (self_ea == 0u)
            return nullptr;
    }

    decomp::call<void>(kIDisposerCtor, guest_ptr(self_ea));

    u32 node_ea = self_ea + kListNodeOff;
    if (addic_addr_is_zero(self_ea, kListNodeOff))
        node_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(
            decomp::call<void*>(kHeapAllocBare, kListNodeBytes)));
    if (node_ea != 0u)
    {
        guest_word(node_ea + 4u, 0u);
        guest_word(node_ea + 8u, self_ea);
        guest_word(node_ea, 0u);
        guest_word(node_ea + 0xCu, 0u);
    }

    guest_word(self_ea + kDisposerVtblOff, kDebugTexturePageVtblEa);

    const u32 frame_sp = decomp::guest_gpr(1) - kDebugTexturePageCtorFrame;
    const u32 empty_ea = frame_sp + kStackSafeStringOff;
    guest_word(empty_ea + 4u, kDebugSafeStringVtblEa);
    guest_word(empty_ea, kEmptyCStrEa);

    u32 name_ea = self_ea + kNameOff;
    if (addic_addr_is_zero(self_ea, kNameOff))
    {
        name_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(
            decomp::call<void*>(kHeapAllocBare, kFixedSafeStringBytes)));
    }
    if (name_ea != 0u)
    {
        u32 buffered_ea = name_ea;
        if (buffered_ea == 0u)
            buffered_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(
                decomp::call<void*>(kHeapAllocBare, kBufferedSafeStringBytes)));
        if (buffered_ea != 0u)
        {
            guest_word(buffered_ea + 4u, kDebugBufferedSafeStringVtblEa);
            guest_word(buffered_ea, name_ea + kFixedSafeStringBufOff);
            guest_word(buffered_ea + 8u, kFixedSafeStringCap);
            guest_byte(name_ea + kFixedSafeStringLastOff, 0u);
        }
        guest_word(name_ea + 4u, kDebugFixedSafeStringVtblEa);

        const u32 dest_ea = guest_word(name_ea);
        assureSafeString_(empty_ea);

        u32 text_ea = guest_word(empty_ea);
        u32 length = 0u;
        if (guest_byte(text_ea) != 0u)
        {
            for (;;)
            {
                length += 1u;
                if (length > kSafeStringMaxLength)
                {
                    length = 0u;
                    break;
                }
                text_ea += 1u;
                if (guest_byte(text_ea) == 0u)
                    break;
            }
        }

        const u32 capacity = guest_word(name_ea + 8u);
        if (static_cast<s32>(length) >= static_cast<s32>(capacity))
            length = capacity - 1u;

        assureSafeString_(empty_ea);
        decomp::call<void>(
            kOsBlockMove,
            guest_ptr(dest_ea),
            guest_ptr(guest_word(empty_ea)),
            length,
            0u);
        guest_byte(dest_ea + length, 0u);
        guest_word(name_ea + 4u, kDebugFixedSafeString128VtblEa);
    }

    guest_byte(self_ea + kFlagAcOff, 0u);
    guest_word(self_ea + kCurrentContextOff, 0u);

    u32 context_ea = self_ea + kContextOff;
    if (addic_addr_is_zero(self_ea, kContextOff))
        context_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(
            decomp::call<void*>(kHeapAllocBare, kContextBytes)));
    if (context_ea != 0u)
    {
        guest_word(context_ea + 4u, 0u);
        guest_word(context_ea, 0u);
    }

    u32 bc_ea = self_ea + kBcOff;
    if (addic_addr_is_zero(self_ea, kBcOff))
    {
        bc_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(
            decomp::call<void*>(kHeapAllocBare, kFixedSafeStringBytes)));
    }
    if (bc_ea != 0u)
    {
        u32 buffered_ea = bc_ea;
        if (buffered_ea == 0u)
            buffered_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(
                decomp::call<void*>(kHeapAllocBare, kBufferedSafeStringBytes)));
        if (buffered_ea != 0u)
        {
            guest_word(buffered_ea + 4u, kDebugBufferedSafeStringVtblEa);
            guest_word(buffered_ea, bc_ea + kFixedSafeStringBufOff);
            guest_word(buffered_ea + 8u, kFixedSafeStringCap);
            guest_byte(bc_ea + kFixedSafeStringLastOff, 0u);
        }
        const u32 buf_ea = guest_word(bc_ea);
        guest_word(bc_ea + 4u, kDebugFixedSafeStringVtblEa);
        guest_byte(buf_ea, 0u);
        guest_word(bc_ea + 4u, kDebugFixedSafeString128VtblEa);
    }

    u32 tail_ea = self_ea + k148Off;
    if (addic_addr_is_zero(self_ea, k148Off))
    {
        tail_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(
            decomp::call<void*>(kHeapAllocBare, kFixedSafeStringBytes)));
    }
    if (tail_ea != 0u)
    {
        u32 buffered_ea = tail_ea;
        if (buffered_ea == 0u)
            buffered_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(
                decomp::call<void*>(kHeapAllocBare, kBufferedSafeStringBytes)));
        if (buffered_ea != 0u)
        {
            guest_word(buffered_ea + 4u, kDebugBufferedSafeStringVtblEa);
            guest_word(buffered_ea, tail_ea + kFixedSafeStringBufOff);
            guest_word(buffered_ea + 8u, kFixedSafeStringCap);
            guest_byte(tail_ea + kFixedSafeStringLastOff, 0u);
        }
        const u32 buf_ea = guest_word(tail_ea);
        guest_word(tail_ea + 4u, kDebugFixedSafeStringVtblEa);
        guest_byte(buf_ea, 0u);
        guest_word(tail_ea + 4u, kDebugFixedSafeString128VtblEa);
    }

    guest_byte(self_ea + kFlag1d5Off, 0u);
    guest_word(self_ea + kWord1d8Off, 0u);
    guest_byte(self_ea + kFlag1d4Off, 1u);
    guest_byte(self_ea + kFlag1d6Off, 0u);

    return reinterpret_cast<agl::utl::DebugTexturePage*>(static_cast<uintptr_t>(self_ea));
}
