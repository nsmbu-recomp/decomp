#include <game/AreaTaskPrepareHelper.h>

#include <map/CourseData.h>

namespace {

constexpr u32 kCourseInfoInstanceEa = 0x101D18ECu;
constexpr u32 kCourseDataInstanceEa = 0x101DB048u;
constexpr u32 kCourseTaskInstanceEa = 0x101D15F0u;
constexpr u32 kCourseDataGetFile = 0x0269A2DCu;
constexpr u32 kCourseTaskPlayerModeOff = 0x280u;
constexpr u32 kCourseTaskPlayerModeNormal = 0u;
constexpr u32 kCourseTaskPlayerModeSpecial = 3u;
constexpr u32 kAreaTaskHookBdcOff = 0xBDCu;
constexpr u32 kAreaTaskHookBe0Off = 0xBE0u;
constexpr u32 kCreateHookBe0 = 0x0264ED44u;
constexpr u32 kCreateHookBdc = 0x02582BF8u;
constexpr u32 kCreateMgrD4ea4 = 0x0257FEBCu;
constexpr u32 kSetupMapActorAreaHook = 0x024B5B80u;

constexpr u32 kHeapInstanceEa = 0x101E8000u;
constexpr u32 kRendererInstanceEa = 0x101E8A2Cu;
constexpr u32 kSafeStringVtableEa = 0x100B653Cu;
constexpr u32 kName3DMgrEa = 0x100B66DCu;
constexpr u32 kName3DDrcMgrEa = 0x100B66E0u;
constexpr u32 kNameDistantViewLayerEa = 0x100B66E8u;
constexpr u32 kNameBgUpdateLayerEa = 0x100B66F0u;
constexpr u32 kName2DLayerEa = 0x100B66F8u;
constexpr u32 kNameDistantViewMgrEa = 0x100B66FCu;
constexpr u32 kNameBgUpdateMgrEa = 0x100B6708u;
constexpr u32 kNameFinalKoopaEa = 0x100B6718u;
constexpr u32 kNameFinalKoopaShadowEa = 0x100B6724u;

constexpr u32 kHeapLock = 0x02A07A54u;
constexpr u32 kHeapUnlock = 0x02A07AF8u;
constexpr u32 kOperatorNew = 0x029F1858u;
constexpr u32 kHeapAllocBare = 0x029F1594u;
constexpr u32 kRenderObjLayerBaseCtor = 0x024FC968u;
constexpr u32 kRenderObjLayerVtblEa = 0x100BDD50u;
constexpr u32 kDepthShadowMtxSrcEa = 0x105EA2C8u;
constexpr u32 kDepthShadowMtxOff = 0x42Cu;
constexpr u32 kDepthShadowFlagOff = 0x46Cu;
constexpr u32 kPolygonOffsetFactorOff = 0x470u;
constexpr u32 kPolygonOffsetUnitsOff = 0x474u;
constexpr u32 kDepthShadowMtxWords = 16u;
constexpr f32 kPolygonOffsetFactor = -1.5f;
constexpr f32 kPolygonOffsetUnits = -1.0f;
constexpr u32 kRenderMgrCtor = 0x024FAF58u;
constexpr u32 kRenderMgrInit = 0x024FB128u;
constexpr u32 kCreateRenderObjLayer = 0x021EF180u;
constexpr u32 kCreateFinalKoopaShadowLayer = 0x021EEFF8u;
constexpr u32 kCreateProcLayer = 0x024B5198u;
constexpr u32 kSetRenderMgr = 0x024FCA24u;
constexpr u32 kCreateView = 0x024FC738u;
constexpr u32 kLayerRenderMgrOff = 0x420u;
constexpr u32 kLayerViewIndexOff = 0x424u;
constexpr u32 kFinalKoopaShadowLayerCtor = 0x024FF0E0u;
constexpr u32 kRenderObjLayerCtor = 0x024FCA6Cu;
constexpr u32 kRendererInitLayer = 0x02A3AEE8u;
constexpr u32 kClearBytes = 0x02AFA55Cu;
constexpr u32 kProcLayerBaseCtor = 0x024F9290u;
constexpr u32 kProcLayerVtableEa = 0x100B65F8u;

constexpr u32 kRenderMgrSize = 0x4D4u;
constexpr u32 kFinalKoopaShadowLayerSize = 0x1154u;
constexpr u32 kRenderObjLayerSize = 0x478u;
constexpr u32 kProcLayerSize = 0x420u;
constexpr u32 kLayerVtableOff = 0xCu;
constexpr s32 kLayerDistantView = 5;
constexpr s32 kLayerBgUpdate = 6;
constexpr s32 kLayerFinalKoopaShadow = 7;
constexpr s32 kLayerFinalKoopa = 8;
constexpr s32 kLayer3D = 9;
constexpr s32 kLayer2D = 10;
constexpr s32 kLayer3DDrc = 23;
constexpr u32 kShadowClearFlagOff = 0x60u;
constexpr u32 kShadowClearFlags = 0xCu;
constexpr u32 kShadowScaleOff = 0x1140u;
constexpr f32 kShadowScale = 8.0f;
constexpr u32 kDisplayTv = 0u;
constexpr u32 kDisplayDrc = 1u;

struct GuestName
{
    u32 text_ea;
    u32 vtable_ea;
};

void* guest_ptr(u32 instance_ea)
{
    return reinterpret_cast<void*>(static_cast<uintptr_t>(decomp::be32(instance_ea)));
}

void* create_render_mgr(void* heap, u32 name_ea, s32 render_obj_max, s32 opa_passes, s32 xlu_passes)
{
    void* mgr = decomp::call<void*>(kOperatorNew, kRenderMgrSize, heap, 4u);
    if (mgr != nullptr)
    {
        GuestName name;
        name.text_ea = name_ea;
        name.vtable_ea = kSafeStringVtableEa;
        mgr = decomp::call<void*>(kRenderMgrCtor, mgr, &name);
    }
    decomp::call<void>(
        kRenderMgrInit, mgr, 1, render_obj_max, opa_passes, xlu_passes, heap);
    return mgr;
}

void bind_render_layer(
    void* renderer,
    s32 layer_index,
    u32 name_ea,
    u32 display_type,
    void* heap,
    void* mgr)
{
    GuestName name;
    name.text_ea = name_ea;
    name.vtable_ea = kSafeStringVtableEa;
    void* const layer = decomp::call<void*>(
        kCreateRenderObjLayer, renderer, layer_index, &name, display_type, heap);
    decomp::call<void>(kSetRenderMgr, layer, mgr);
}

}  // namespace

// Address: 0x021EEFF8
void* sub_021EEFF8(void* renderer, s32 layer_index, void* name, u32 display_type, void* heap)
{
    void* layer = decomp::call<void*>(
        kOperatorNew, kFinalKoopaShadowLayerSize, heap, 4u);
    if (layer != nullptr)
        layer = decomp::call<void*>(kFinalKoopaShadowLayerCtor, layer);
    decomp::call<void>(
        kRendererInitLayer, renderer, layer, layer_index, name, display_type, heap);
    return layer;
}

// Address: 0x021EF180
void* sub_021EF180(void* renderer, s32 layer_index, void* name, u32 display_type, void* heap)
{
    void* layer = decomp::call<void*>(
        kOperatorNew, kRenderObjLayerSize, heap, 4u);
    if (layer != nullptr)
        layer = decomp::call<void*>(kRenderObjLayerCtor, layer);
    decomp::call<void>(
        kRendererInitLayer, renderer, layer, layer_index, name, display_type, heap);
    return layer;
}

// Address: 0x024B5198
void* sub_024B5198(void* renderer, s32 layer_index, void* name, u32 display_type, void* heap)
{
    void* layer = decomp::call<void*>(
        kOperatorNew, kProcLayerSize, heap, 4u);
    if (layer != nullptr)
    {
        decomp::call<void>(kClearBytes, layer, kProcLayerSize);
        decomp::call<void>(kProcLayerBaseCtor, layer);
        const uintptr_t layer_ea = reinterpret_cast<uintptr_t>(layer);
        decomp::be32(layer_ea + kLayerVtableOff) = kProcLayerVtableEa;
    }
    decomp::call<void>(
        kRendererInitLayer, renderer, layer, layer_index, name, display_type, heap);
    return layer;
}

// Address: 0x024FCA24
void sub_024FCA24(void* layer, void* render_mgr)
{
    const u32 layer_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(layer));
    const s32 view_index = decomp::call<s32>(kCreateView, render_mgr, layer);
    decomp::be32(layer_ea + kLayerViewIndexOff) = static_cast<u32>(view_index);
    decomp::be32(layer_ea + kLayerRenderMgrOff) =
        static_cast<u32>(reinterpret_cast<uintptr_t>(render_mgr));
}

// Address: 0x024FCA6C
void* sub_024FCA6C(void* self)
{
    u32 obj_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(self));
    if (obj_ea == 0u)
    {
        obj_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(
            decomp::call<void*>(kHeapAllocBare, kRenderObjLayerSize)));
        if (obj_ea == 0u)
            return nullptr;
    }

    void* const obj = reinterpret_cast<void*>(static_cast<uintptr_t>(obj_ea));
    decomp::call<void>(kRenderObjLayerBaseCtor, obj);
    decomp::be32(obj_ea + kLayerVtableOff) = kRenderObjLayerVtblEa;
    for (u32 i = 0u; i < kDepthShadowMtxWords; ++i)
    {
        decomp::be32(obj_ea + kDepthShadowMtxOff + i * 4u) =
            decomp::be32(kDepthShadowMtxSrcEa + i * 4u);
    }
    decomp::bef32(obj_ea + kPolygonOffsetFactorOff) = kPolygonOffsetFactor;
    decomp::bef32(obj_ea + kPolygonOffsetUnitsOff) = kPolygonOffsetUnits;
    *reinterpret_cast<u8*>(static_cast<uintptr_t>(obj_ea + kDepthShadowFlagOff)) = 1u;
    return obj;
}

// Address: 0x024B4984
void sub_024B4984(void* heap)
{
    void* const lock_heap = guest_ptr(kHeapInstanceEa);
    decomp::call<void>(kHeapLock, lock_heap);

    void* const distant_mgr =
        create_render_mgr(heap, kNameDistantViewMgrEa, 0x200, 1, 1);
    void* const bg_mgr =
        create_render_mgr(heap, kNameBgUpdateMgrEa, 0x80, 1, 1);
    void* const mgr_3d =
        create_render_mgr(heap, kName3DMgrEa, 0x1000, 5, 0x1A);
    void* const mgr_3d_drc =
        create_render_mgr(heap, kName3DDrcMgrEa, 0x80, 1, 1);

    void* const renderer = guest_ptr(kRendererInstanceEa);
    bind_render_layer(
        renderer, kLayerDistantView, kNameDistantViewLayerEa, kDisplayTv, heap, distant_mgr);
    bind_render_layer(
        renderer, kLayerBgUpdate, kNameBgUpdateLayerEa, kDisplayTv, heap, bg_mgr);
    bind_render_layer(renderer, kLayer3D, kName3DMgrEa, kDisplayTv, heap, mgr_3d);

    GuestName layer_2d;
    layer_2d.text_ea = kName2DLayerEa;
    layer_2d.vtable_ea = kSafeStringVtableEa;
    decomp::call<void*>(
        kCreateProcLayer, renderer, kLayer2D, &layer_2d, kDisplayTv, heap);

    bind_render_layer(
        renderer, kLayer3DDrc, kName3DDrcMgrEa, kDisplayDrc, heap, mgr_3d_drc);

    decomp::call<void>(kHeapUnlock, lock_heap);
}

// Address: 0x024B4CCC
void sub_024B4CCC(void* heap)
{
    void* const lock_heap = guest_ptr(kHeapInstanceEa);
    decomp::call<void>(kHeapLock, lock_heap);

    void* mgr = decomp::call<void*>(kOperatorNew, kRenderMgrSize, heap, 4u);
    if (mgr != nullptr)
    {
        GuestName name;
        name.text_ea = kNameFinalKoopaEa;
        name.vtable_ea = kSafeStringVtableEa;
        mgr = decomp::call<void*>(kRenderMgrCtor, mgr, &name);
    }
    decomp::call<void>(kRenderMgrInit, mgr, 2, 0x80, 1, 1, heap);

    void* const renderer = guest_ptr(kRendererInstanceEa);

    GuestName layer_name;
    layer_name.text_ea = kNameFinalKoopaEa;
    layer_name.vtable_ea = kSafeStringVtableEa;
    void* const layer = decomp::call<void*>(
        kCreateRenderObjLayer, renderer, kLayerFinalKoopa, &layer_name, kDisplayTv, heap);
    decomp::call<void>(kSetRenderMgr, layer, mgr);

    GuestName shadow_name;
    shadow_name.text_ea = kNameFinalKoopaShadowEa;
    shadow_name.vtable_ea = kSafeStringVtableEa;
    void* const shadow = decomp::call<void*>(
        kCreateFinalKoopaShadowLayer,
        renderer,
        kLayerFinalKoopaShadow,
        &shadow_name,
        kDisplayTv,
        heap);
    decomp::call<void>(kSetRenderMgr, shadow, mgr);

    const uintptr_t shadow_ea = reinterpret_cast<uintptr_t>(shadow);
    decomp::be32(shadow_ea + kShadowClearFlagOff) = kShadowClearFlags;
    decomp::bef32(shadow_ea + kShadowScaleOff) = kShadowScale;

    decomp::call<void>(kHeapUnlock, lock_heap);
}

// Address: 0x024B5A88
u32 sub_024B5A88(AreaTask* area_task)
{
    (void)area_task;

    const uintptr_t info_ea =
        static_cast<uintptr_t>(decomp::be32(kCourseInfoInstanceEa));
    const s32 file_index =
        static_cast<s32>(*reinterpret_cast<const u8*>(info_ea + 0x12u));
    const u8 area_no = *reinterpret_cast<const u8*>(info_ea + 0x14u);

    CourseData* const course_data = reinterpret_cast<CourseData*>(
        static_cast<uintptr_t>(decomp::be32(kCourseDataInstanceEa)));
    CourseDataFile* const file =
        decomp::call<CourseDataFile*>(kCourseDataGetFile, course_data, file_index);

    const uintptr_t file_ea = reinterpret_cast<uintptr_t>(file);
    const s32 count = static_cast<s32>(decomp::be32(file_ea + 0x94u));
    u32 cursor_ea = decomp::be32(file_ea + 0x1Cu);

    if (count > 0)
    {
        for (s32 remaining = count; remaining != 0; --remaining)
        {
            const u8 entry_area = *reinterpret_cast<const u8*>(
                static_cast<uintptr_t>(cursor_ea + 0x0Du));
            const u8 chibi_goto = *reinterpret_cast<const u8*>(
                static_cast<uintptr_t>(cursor_ea + 0x13u));
            if (entry_area == area_no && chibi_goto != 0)
            {
                return static_cast<u32>(
                    static_cast<u8>((chibi_goto - 1u) | 1u));
            }
            cursor_ea += 0x18u;
        }
    }

    return 1u;
}

// Address: 0x024B5CB8
void sub_024B5CB8(AreaTask* area_task)
{
    const u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(area_task));
    const u32 course_task_ea = decomp::be32(kCourseTaskInstanceEa);
    const u32 player_mode = decomp::be32(course_task_ea + kCourseTaskPlayerModeOff);

    if (player_mode == kCourseTaskPlayerModeNormal)
    {
        void* const hook_be0 = decomp::call<void*>(kCreateHookBe0, 0u);
        decomp::be32(self_ea + kAreaTaskHookBe0Off) =
            static_cast<u32>(reinterpret_cast<uintptr_t>(hook_be0));
    }
    else
    {
        if (player_mode == kCourseTaskPlayerModeSpecial)
        {
            void* const hook_bdc = decomp::call<void*>(kCreateHookBdc, 0u);
            decomp::be32(self_ea + kAreaTaskHookBdcOff) =
                static_cast<u32>(reinterpret_cast<uintptr_t>(hook_bdc));
            decomp::call<void>(kCreateMgrD4ea4, 0u);
        }
    }

    decomp::call<void>(kSetupMapActorAreaHook, area_task);
}
