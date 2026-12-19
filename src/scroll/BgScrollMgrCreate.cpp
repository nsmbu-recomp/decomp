#include <scroll/BgScrollMgr.h>

// Address: 0x029A60E4
BgScrollMgr* BgScrollMgr::createInstance(sead::Heap* heap)
{
    constexpr u32 kSInstanceEa = 0x101E7C54u;
    constexpr u32 kStaticDisposerEa = 0x101E7C58u;
    constexpr u32 kSingletonDisposerVtbl = 0x1018B6B0u;

    const u32 existing = decomp::be32(kSInstanceEa);
    if (existing != 0)
        return reinterpret_cast<BgScrollMgr*>(static_cast<uintptr_t>(existing));

    void* const allocated = decomp::call<void*>(0x029F18DCu, 0x14Cu, heap, 4u);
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
            reinterpret_cast<uintptr_t>(decomp::call<void*>(0x029A5EA8u, allocated)));

    decomp::be32(kSInstanceEa) = constructed_ea;
    return reinterpret_cast<BgScrollMgr*>(static_cast<uintptr_t>(constructed_ea));
}

namespace {

constexpr u32 kCourseDataInstanceEa = 0x101DB048u;
constexpr u32 kCourseDataGetFile = 0x0269A2DCu;
constexpr u32 kCourseDataFileGetAreaData = 0x02699D00u;
constexpr u32 kCourseDataFileGetNextGoto = 0x02699BD8u;

constexpr u32 kCreateScrollInfo = 0x029A8318u;
constexpr u32 kCreateMaxStopMgr = 0x029A7BDCu;
constexpr u32 kCreateZoomAreaMgr = 0x029B17C8u;
constexpr u32 kCreateKyokaiVelMgr = 0x029A6FA4u;
constexpr u32 kCreateTrackingMgr = 0x029AEB3Cu;
constexpr u32 kCreateBc = 0x029AB578u;
constexpr u32 kCreateC0 = 0x029AA214u;
constexpr u32 kCreateAutoScrollMgr = 0x029A3A4Cu;
constexpr u32 kCreateConfigMgr = 0x029AC114u;
constexpr u32 kTrackingMgrApplyConfig = 0x029AF154u;
constexpr u32 kRefreshScreen = 0x029A63C0u;
constexpr u32 kScrollEffectMgrSet = 0x029A87F0u;

constexpr u32 kInitFrameSize = 0x30u;
constexpr u32 kInitPackOff = 0x08u;

constexpr u32 kZoomOff = 0x10u;
constexpr u32 kZoomPrevOff = 0x14u;
constexpr u32 kScrollOff = 0x18u;
constexpr u32 kScreenMinXOff = 0x28u;
constexpr u32 kScreenMinYOff = 0x2Cu;
constexpr u32 kScreenMaxXOff = 0x30u;
constexpr u32 kScreenMaxYOff = 0x34u;
constexpr u32 kScreenPrevMinXOff = 0x38u;
constexpr u32 kScreenPrevMinYOff = 0x3Cu;
constexpr u32 kScreenPrevMaxXOff = 0x40u;
constexpr u32 kScreenPrevMaxYOff = 0x44u;
constexpr u32 kScreenLeftOff = 0x70u;
constexpr u32 kScreenTopOff = 0x7Cu;
constexpr u32 kScreenBgMinXOff = 0x88u;
constexpr u32 kScreenBgMinYOff = 0x8Cu;
constexpr u32 kScreenBgMaxXOff = 0x90u;
constexpr u32 kScreenBgMaxYOff = 0x94u;
constexpr u32 kScreenBgPrevMinXOff = 0x98u;
constexpr u32 kScreenBgPrevMinYOff = 0x9Cu;
constexpr u32 kScreenBgPrevMaxXOff = 0xA0u;
constexpr u32 kScreenBgPrevMaxYOff = 0xA4u;
constexpr u32 kScrollInfoOff = 0xA8u;
constexpr u32 kMaxStopMgrOff = 0xACu;
constexpr u32 kZoomAreaMgrOff = 0xB0u;
constexpr u32 kKyokaiVelMgrOff = 0xB4u;
constexpr u32 kTrackingMgrOff = 0xB8u;
constexpr u32 kBcOff = 0xBCu;
constexpr u32 kC0Off = 0xC0u;
constexpr u32 kAutoScrollMgrOff = 0xC4u;
constexpr u32 kConfigMgrOff = 0xC8u;
constexpr u32 kScrollLimitInfoOff = 0xCCu;
constexpr u32 kScrollEffectMgrOff = 0xF8u;

constexpr u32 kScrollInfoDataOff = 0x20u;
constexpr u32 kScrollInfoDataHalfOff = 0x12u;
constexpr u32 kAreaFlagOff = 0x19u;
constexpr u32 kConfigMgrFlagOff = 0x28u;
constexpr u32 kScreenOff = 0x28u;
constexpr u32 kConfigMgrWriteZoomScreen = 0x029AC3F0u;
constexpr u32 kUpdateScreenRects = 0x029A6170u;

void* guestPtr(u32 ea)
{
    return reinterpret_cast<void*>(static_cast<uintptr_t>(ea));
}

u8 guestByte(u32 ea)
{
    return *reinterpret_cast<const u8*>(static_cast<uintptr_t>(ea));
}

}  // namespace

// Address: 0x029A641C
void BgScrollMgr::initialize(u8 file_no, u8 next_goto, u8 area_id)
{
    const u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(this));
    const u32 course_data_ea = decomp::be32(kCourseDataInstanceEa);
    const u32 file_ea = decomp::call<u32>(kCourseDataGetFile, course_data_ea, file_no);
    const u32 area_ea = decomp::call<u32>(
        kCourseDataFileGetAreaData, file_ea, area_id, guestPtr(self_ea + kScrollOff));
    const u32 next_goto_ea = decomp::call<u32>(kCourseDataFileGetNextGoto, file_ea, next_goto);

    decomp::be32(self_ea + kScrollInfoOff) = decomp::call<u32>(
        kCreateScrollInfo, 0u, file_ea, area_ea, guestPtr(self_ea));
    decomp::be32(self_ea + kMaxStopMgrOff) = decomp::call<u32>(
        kCreateMaxStopMgr,
        0u,
        guestPtr(self_ea + kScrollOff),
        guestPtr(self_ea + kScrollLimitInfoOff),
        guestPtr(self_ea));
    decomp::be32(self_ea + kZoomAreaMgrOff) =
        decomp::call<u32>(kCreateZoomAreaMgr, 0u, guestPtr(self_ea));

    const u32 scroll_info_ea = decomp::be32(self_ea + kScrollInfoOff);
    const u32 scroll_info_data_ea = decomp::be32(scroll_info_ea + kScrollInfoDataOff);
    const u32 kyokai_half = static_cast<u32>(decomp::be16(scroll_info_data_ea + kScrollInfoDataHalfOff));
    decomp::be32(self_ea + kKyokaiVelMgrOff) =
        decomp::call<u32>(kCreateKyokaiVelMgr, 0u, kyokai_half, guestPtr(self_ea));

    const u32 area_flag = static_cast<u32>(guestByte(area_ea + kAreaFlagOff));
    decomp::be32(self_ea + kTrackingMgrOff) = decomp::call<u32>(
        kCreateTrackingMgr,
        0u,
        guestPtr(self_ea + kScrollOff),
        decomp::be32(self_ea + kScrollInfoOff),
        area_flag,
        guestPtr(self_ea + kScrollLimitInfoOff),
        guestPtr(self_ea));

    const u32 bc_ea = decomp::call<u32>(kCreateBc, 0u, guestPtr(self_ea));
    decomp::be32(self_ea + kBcOff) = bc_ea;
    decomp::be32(self_ea + kC0Off) =
        decomp::call<u32>(kCreateC0, 0u, bc_ea, guestPtr(self_ea));
    decomp::be32(self_ea + kAutoScrollMgrOff) = decomp::call<u32>(
        kCreateAutoScrollMgr, 0u, file_ea, next_goto_ea, guestPtr(self_ea));

    const u32 frame_sp = decomp::guest_gpr(1) - kInitFrameSize;
    const u32 pack_ea = frame_sp + kInitPackOff;
    decomp::be32(pack_ea + 0x0u) = self_ea + kScrollOff;
    decomp::be32(pack_ea + 0x4u) = decomp::be32(self_ea + kScrollInfoOff);
    decomp::be32(pack_ea + 0x8u) = decomp::be32(self_ea + kTrackingMgrOff);
    decomp::be32(pack_ea + 0xCu) = decomp::be32(self_ea + kC0Off);

    const u32 config_ea = decomp::call<u32>(
        kCreateConfigMgr,
        0u,
        guestPtr(pack_ea),
        file_ea,
        next_goto_ea,
        guestPtr(self_ea));
    decomp::be32(self_ea + kConfigMgrOff) = config_ea;
    if (guestByte(config_ea + kConfigMgrFlagOff) != 0)
        decomp::call<void>(kTrackingMgrApplyConfig, decomp::be32(self_ea + kTrackingMgrOff));

    decomp::call<void>(kRefreshScreen, guestPtr(self_ea));
    decomp::call<void>(
        kScrollEffectMgrSet,
        guestPtr(self_ea + kScrollEffectMgrOff),
        decomp::bef32(self_ea + kScreenLeftOff),
        decomp::bef32(self_ea + kScreenTopOff),
        decomp::bef32(self_ea + kZoomOff));

    decomp::bef32(self_ea + kScreenBgPrevMinYOff) = decomp::bef32(self_ea + kScreenBgMinYOff);
    decomp::bef32(self_ea + kZoomPrevOff) = decomp::bef32(self_ea + kZoomOff);
    decomp::bef32(self_ea + kScreenPrevMinYOff) = decomp::bef32(self_ea + kScreenMinYOff);
    decomp::bef32(self_ea + kScreenBgPrevMaxXOff) = decomp::bef32(self_ea + kScreenBgMaxXOff);
    decomp::bef32(self_ea + kScreenBgPrevMaxYOff) = decomp::bef32(self_ea + kScreenBgMaxYOff);
    decomp::bef32(self_ea + kScreenPrevMaxXOff) = decomp::bef32(self_ea + kScreenMaxXOff);
    decomp::bef32(self_ea + kScreenBgPrevMinXOff) = decomp::bef32(self_ea + kScreenBgMinXOff);
    decomp::bef32(self_ea + kScreenPrevMinXOff) = decomp::bef32(self_ea + kScreenMinXOff);
    decomp::bef32(self_ea + kScreenPrevMaxYOff) = decomp::bef32(self_ea + kScreenMaxYOff);
}

// Address: 0x029A63C0
void BgScrollMgr::sub_029A63C0()
{
    const u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(this));
    decomp::call<void>(
        kConfigMgrWriteZoomScreen,
        guestPtr(decomp::be32(self_ea + kConfigMgrOff)),
        guestPtr(self_ea + kZoomOff),
        guestPtr(self_ea + kScreenOff));
    decomp::call<void>(kUpdateScreenRects, guestPtr(self_ea));
}

namespace {

constexpr u32 kCtorOperatorNew = 0x029F1594u;
constexpr u32 kCtorObjectBytes = 0x14Cu;
constexpr u32 kCtorBoundBytes = 0x10u;
constexpr u32 kScrollLimitCtor = 0x029A98A0u;
constexpr u32 kScrollEffectCtor = 0x029A873Cu;

constexpr u32 kZoomInitEa = 0x1017B5F4u;
constexpr u32 kBoundZeroEa = 0x1017B5F8u;
constexpr u32 kBoundMaxXEa = 0x1017B5FCu;
constexpr u32 kBoundMinYEa = 0x1017B600u;
constexpr u32 kScreenHeightEa = 0x1017B604u;
constexpr u32 kScreenCenterXEa = 0x1017B608u;
constexpr u32 kScreenCenterYEa = 0x1017B60Cu;

constexpr u32 kCtorZoomOff = 0x10u;
constexpr u32 kCtorZoomPrevOff = 0x14u;
constexpr u32 kCtorScrollOff = 0x18u;
constexpr u32 kCtorScreenOff = 0x28u;
constexpr u32 kCtorScreenPrevOff = 0x38u;
constexpr u32 kCtorScreenZoomOff = 0x48u;
constexpr u32 kCtorScreenDefaultOff = 0x58u;
constexpr u32 kCtorScreenWidthOff = 0x68u;
constexpr u32 kCtorScreenHeightOff = 0x6Cu;
constexpr u32 kCtorScreenLeftOff = 0x70u;
constexpr u32 kCtorScreenCenterXOff = 0x74u;
constexpr u32 kCtorScreenRightOff = 0x78u;
constexpr u32 kCtorScreenTopOff = 0x7Cu;
constexpr u32 kCtorScreenCenterYOff = 0x80u;
constexpr u32 kCtorScreenBottomOff = 0x84u;
constexpr u32 kCtorScreenBgOff = 0x88u;
constexpr u32 kCtorScreenBgPrevOff = 0x98u;
constexpr u32 kCtorScrollInfoOff = 0xA8u;
constexpr u32 kCtorMaxStopMgrOff = 0xACu;
constexpr u32 kCtorZoomAreaMgrOff = 0xB0u;
constexpr u32 kCtorKyokaiVelMgrOff = 0xB4u;
constexpr u32 kCtorTrackingMgrOff = 0xB8u;
constexpr u32 kCtorBcOff = 0xBCu;
constexpr u32 kCtorC0Off = 0xC0u;
constexpr u32 kCtorAutoScrollMgrOff = 0xC4u;
constexpr u32 kCtorConfigMgrOff = 0xC8u;
constexpr u32 kCtorScrollLimitInfoOff = 0xCCu;
constexpr u32 kCtorScrollEffectMgrOff = 0xF8u;

void constructBound_(uintptr_t obj, u32 offset, f32 min_x, f32 min_y, f32 max_x, f32 max_y)
{
    uintptr_t box = obj + offset;
    if (static_cast<u32>(box) == 0u)
    {
        box = reinterpret_cast<uintptr_t>(decomp::call<void*>(kCtorOperatorNew, kCtorBoundBytes));
        if (box == 0)
            return;
    }

    const u32 box_ea = static_cast<u32>(box);
    decomp::bef32(box_ea + 8u) = max_x;
    decomp::bef32(box_ea + 4u) = min_y;
    decomp::bef32(box_ea + 0u) = min_x;
    decomp::bef32(box_ea + 0xCu) = max_y;
}

void copyBoundWords_(u32 dst_ea, u32 src_ea)
{
    decomp::be32(dst_ea + 0x0u) = decomp::be32(src_ea + 0x0u);
    decomp::be32(dst_ea + 0x4u) = decomp::be32(src_ea + 0x4u);
    decomp::be32(dst_ea + 0x8u) = decomp::be32(src_ea + 0x8u);
    decomp::be32(dst_ea + 0xCu) = decomp::be32(src_ea + 0xCu);
}

}  // namespace

// Address: 0x029A5EA8
BgScrollMgr::BgScrollMgr()
{
    uintptr_t obj = static_cast<uintptr_t>(decomp::guest_gpr(3));
    if (obj == 0)
    {
        obj = reinterpret_cast<uintptr_t>(decomp::call<void*>(kCtorOperatorNew, kCtorObjectBytes));
        if (obj == 0)
        {
            decomp::set_guest_gpr(3, 0u);
            return;
        }
    }

    const u32 self_ea = static_cast<u32>(obj);
    const f32 zoom = decomp::bef32(kZoomInitEa);
    const f32 zero = decomp::bef32(kBoundZeroEa);
    const f32 max_x = decomp::bef32(kBoundMaxXEa);
    const f32 min_y = decomp::bef32(kBoundMinYEa);
    const f32 height = decomp::bef32(kScreenHeightEa);
    const f32 center_x = decomp::bef32(kScreenCenterXEa);
    const f32 center_y = decomp::bef32(kScreenCenterYEa);

    decomp::bef32(self_ea + kCtorZoomOff) = zoom;
    decomp::bef32(self_ea + kCtorZoomPrevOff) = zoom;

    constructBound_(obj, kCtorScrollOff, zero, min_y, max_x, zero);
    constructBound_(obj, kCtorScreenOff, zero, min_y, max_x, zero);
    copyBoundWords_(self_ea + kCtorScreenPrevOff, self_ea + kCtorScreenOff);
    constructBound_(obj, kCtorScreenZoomOff, zero, min_y, max_x, zero);
    constructBound_(obj, kCtorScreenDefaultOff, zero, min_y, max_x, zero);

    decomp::bef32(self_ea + kCtorScreenWidthOff) = max_x;
    decomp::bef32(self_ea + kCtorScreenRightOff) = max_x;
    decomp::bef32(self_ea + kCtorScreenCenterXOff) = center_x;
    decomp::bef32(self_ea + kCtorScreenCenterYOff) = center_y;
    decomp::bef32(self_ea + kCtorScreenLeftOff) = zero;
    decomp::bef32(self_ea + kCtorScreenBottomOff) = min_y;
    decomp::bef32(self_ea + kCtorScreenTopOff) = zero;
    decomp::bef32(self_ea + kCtorScreenHeightOff) = height;

    constructBound_(obj, kCtorScreenBgOff, zero, zero, max_x, height);
    copyBoundWords_(self_ea + kCtorScreenBgPrevOff, self_ea + kCtorScreenBgOff);

    decomp::be32(self_ea + kCtorBcOff) = 0u;
    decomp::be32(self_ea + kCtorKyokaiVelMgrOff) = 0u;
    decomp::be32(self_ea + kCtorZoomAreaMgrOff) = 0u;
    decomp::be32(self_ea + kCtorC0Off) = 0u;
    decomp::be32(self_ea + kCtorTrackingMgrOff) = 0u;
    decomp::be32(self_ea + kCtorScrollInfoOff) = 0u;
    decomp::be32(self_ea + kCtorMaxStopMgrOff) = 0u;
    decomp::be32(self_ea + kCtorAutoScrollMgrOff) = 0u;
    decomp::be32(self_ea + kCtorConfigMgrOff) = 0u;

    decomp::call<void>(
        kScrollLimitCtor, guestPtr(self_ea + kCtorScrollLimitInfoOff), guestPtr(self_ea));
    decomp::call<void>(
        kScrollEffectCtor, guestPtr(self_ea + kCtorScrollEffectMgrOff), guestPtr(self_ea));

    decomp::set_guest_gpr(3, self_ea);
}

namespace {

constexpr u32 kRebuildFrameSize = 0x40u;
constexpr u32 kRebuildStackXOff = 0x08u;
constexpr u32 kRebuildStackYOff = 0x0Cu;
constexpr u32 kRebuildHalfEa = 0x1017B6A0u;
constexpr u32 kRebuildDefaultHalfWEa = 0x1017B5FCu;
constexpr u32 kRebuildDefaultHalfHEa = 0x1017B604u;
constexpr u32 kRebuildAreaTaskEa = 0x101D1598u;
constexpr u32 kRebuildAreaBoundOff = 0x71Cu;
constexpr u32 kRebuildTrackingZoom = 0x029A6164u;
constexpr u32 kRebuildClampX = 0x029AD970u;
constexpr u32 kRebuildClampY = 0x029AD9C0u;

constexpr u32 kRebuildZoomOff = 0x10u;
constexpr u32 kRebuildScreenMinXOff = 0x28u;
constexpr u32 kRebuildScreenMinYOff = 0x2Cu;
constexpr u32 kRebuildScreenMaxXOff = 0x30u;
constexpr u32 kRebuildScreenMaxYOff = 0x34u;
constexpr u32 kRebuildScreenZoomMinXOff = 0x48u;
constexpr u32 kRebuildScreenZoomMinYOff = 0x4Cu;
constexpr u32 kRebuildScreenZoomMaxXOff = 0x50u;
constexpr u32 kRebuildScreenZoomMaxYOff = 0x54u;
constexpr u32 kRebuildScreenDefaultMinXOff = 0x58u;
constexpr u32 kRebuildScreenDefaultMinYOff = 0x5Cu;
constexpr u32 kRebuildScreenDefaultMaxXOff = 0x60u;
constexpr u32 kRebuildScreenDefaultMaxYOff = 0x64u;
constexpr u32 kRebuildScreenWidthOff = 0x68u;
constexpr u32 kRebuildScreenHeightOff = 0x6Cu;
constexpr u32 kRebuildScreenLeftOff = 0x70u;
constexpr u32 kRebuildScreenCenterXOff = 0x74u;
constexpr u32 kRebuildScreenRightOff = 0x78u;
constexpr u32 kRebuildScreenTopOff = 0x7Cu;
constexpr u32 kRebuildScreenCenterYOff = 0x80u;
constexpr u32 kRebuildScreenBottomOff = 0x84u;
constexpr u32 kRebuildScreenBgMinXOff = 0x88u;
constexpr u32 kRebuildScreenBgMinYOff = 0x8Cu;
constexpr u32 kRebuildScreenBgMaxXOff = 0x90u;
constexpr u32 kRebuildScreenBgMaxYOff = 0x94u;

}  // namespace

// Address: 0x029A6170
void BgScrollMgr::sub_029A6170()
{
    const u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(this));
    const f32 min_x = decomp::bef32(self_ea + kRebuildScreenMinXOff);
    const f32 min_y = decomp::bef32(self_ea + kRebuildScreenMinYOff);
    const f32 max_x = decomp::bef32(self_ea + kRebuildScreenMaxXOff);
    const f32 max_y = decomp::bef32(self_ea + kRebuildScreenMaxYOff);
    const f32 half = decomp::bef32(kRebuildHalfEa);
    const f32 width = max_x - min_x;
    const f32 height = max_y - min_y;
    const f32 center_x = width * half + min_x;
    const f32 center_y = max_y - height * half;

    decomp::bef32(self_ea + kRebuildScreenLeftOff) = min_x;
    decomp::bef32(self_ea + kRebuildScreenHeightOff) = height;
    decomp::bef32(self_ea + kRebuildScreenWidthOff) = width;
    decomp::bef32(self_ea + kRebuildScreenTopOff) = max_y;
    decomp::bef32(self_ea + kRebuildScreenCenterXOff) = center_x;
    decomp::bef32(self_ea + kRebuildScreenCenterYOff) = center_y;
    decomp::bef32(self_ea + kRebuildScreenRightOff) = min_x + width;
    decomp::bef32(self_ea + kRebuildScreenBottomOff) = max_y - height;

    const f32 tracking_zoom = decomp::call<f32>(kRebuildTrackingZoom, guestPtr(self_ea));
    const f32 zoom = decomp::bef32(self_ea + kRebuildZoomOff);
    const f32 default_half_h = decomp::bef32(kRebuildDefaultHalfHEa);
    const f32 default_half_w = decomp::bef32(kRebuildDefaultHalfWEa);

    if (tracking_zoom == zoom)
    {
        decomp::bef32(self_ea + kRebuildScreenZoomMinXOff) = min_x;
        decomp::bef32(self_ea + kRebuildScreenZoomMinYOff) = min_y;
        decomp::bef32(self_ea + kRebuildScreenZoomMaxXOff) = max_x;
        decomp::bef32(self_ea + kRebuildScreenZoomMaxYOff) = max_y;
    }
    else
    {
        const f32 zoom_half_w = default_half_w * tracking_zoom * half;
        const f32 zoom_half_h = default_half_h * tracking_zoom * half;
        decomp::bef32(self_ea + kRebuildScreenZoomMaxXOff) = center_x + zoom_half_w;
        decomp::bef32(self_ea + kRebuildScreenZoomMinXOff) = center_x - zoom_half_w;
        decomp::bef32(self_ea + kRebuildScreenZoomMinYOff) = center_y - zoom_half_h;
        decomp::bef32(self_ea + kRebuildScreenZoomMaxYOff) = center_y + zoom_half_h;
    }

    const u32 frame_sp = decomp::guest_gpr(1) - kRebuildFrameSize;
    const u32 stack_x_ea = frame_sp + kRebuildStackXOff;
    const u32 stack_y_ea = frame_sp + kRebuildStackYOff;
    const u32 bound_ea = decomp::be32(kRebuildAreaTaskEa) + kRebuildAreaBoundOff;
    decomp::bef32(stack_x_ea) = decomp::bef32(self_ea + kRebuildScreenCenterXOff);
    decomp::bef32(stack_y_ea) = decomp::bef32(self_ea + kRebuildScreenCenterYOff);
    decomp::call<void>(kRebuildClampX, guestPtr(stack_x_ea), guestPtr(bound_ea), default_half_w);
    decomp::call<void>(kRebuildClampY, guestPtr(stack_y_ea), guestPtr(bound_ea), default_half_h);

    const f32 clamped_x = decomp::bef32(stack_x_ea);
    const f32 clamped_y = decomp::bef32(stack_y_ea);
    decomp::bef32(self_ea + kRebuildScreenDefaultMinXOff) = clamped_x - default_half_w;
    decomp::bef32(self_ea + kRebuildScreenDefaultMinYOff) = clamped_y - default_half_h;
    decomp::bef32(self_ea + kRebuildScreenDefaultMaxXOff) = clamped_x + default_half_w;
    decomp::bef32(self_ea + kRebuildScreenDefaultMaxYOff) = clamped_y + default_half_h;

    decomp::bef32(self_ea + kRebuildScreenBgMinXOff) = decomp::bef32(self_ea + kRebuildScreenMinXOff);
    decomp::bef32(self_ea + kRebuildScreenBgMinYOff) = -decomp::bef32(self_ea + kRebuildScreenMaxYOff);
    decomp::bef32(self_ea + kRebuildScreenBgMaxXOff) = decomp::bef32(self_ea + kRebuildScreenMaxXOff);
    decomp::bef32(self_ea + kRebuildScreenBgMaxYOff) = -decomp::bef32(self_ea + kRebuildScreenMinYOff);
}

namespace {

constexpr u32 kTrackingZoomMgrOff = 0xB8u;
constexpr u32 kTrackingMgrZoomOff = 0x24u;

}  // namespace

// Address: 0x029A6164
f32 BgScrollMgr::sub_029A6164() const
{
    const u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(this));
    const u32 tracking_ea = decomp::be32(self_ea + kTrackingZoomMgrOff);
    return decomp::bef32(tracking_ea + kTrackingMgrZoomOff);
}

namespace {

constexpr u32 kClampXZeroEa = 0x1017BC20u;
constexpr u32 kClampXBoundMinXOff = 0x0u;
constexpr u32 kClampXBoundMaxXOff = 0x8u;

}  // namespace

// Address: 0x029AD970
f32 sub_029AD970(void* center_x, const void* bound, f32 half_w)
{
    const u32 x_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(center_x));
    const u32 bound_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(bound));
    const f32 center = decomp::bef32(x_ea);
    const f32 min_x = decomp::bef32(bound_ea + kClampXBoundMinXOff);
    const f32 left = center - half_w;
    f32 delta = decomp::bef32(kClampXZeroEa);

    if (left < min_x)
    {
        delta = min_x - left;
        decomp::bef32(x_ea) = center + delta;
        return delta;
    }

    const f32 right = center + half_w;
    const f32 max_x = decomp::bef32(bound_ea + kClampXBoundMaxXOff);
    if (max_x < right)
        delta = max_x - right;

    decomp::bef32(x_ea) = center + delta;
    return delta;
}

namespace {

constexpr u32 kClampYZeroEa = 0x1017BC20u;
constexpr u32 kClampYBoundMinYOff = 0x4u;
constexpr u32 kClampYBoundMaxYOff = 0xCu;

}  // namespace

// Address: 0x029AD9C0
f32 sub_029AD9C0(void* center_y, const void* bound, f32 half_h)
{
    const u32 y_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(center_y));
    const u32 bound_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(bound));
    const f32 center = decomp::bef32(y_ea);
    const f32 min_y = decomp::bef32(bound_ea + kClampYBoundMinYOff);
    const f32 bottom = center - half_h;
    f32 delta = decomp::bef32(kClampYZeroEa);

    if (bottom < min_y)
    {
        delta = min_y - bottom;
        decomp::bef32(y_ea) = center + delta;
        return delta;
    }

    const f32 top = center + half_h;
    const f32 max_y = decomp::bef32(bound_ea + kClampYBoundMaxYOff);
    if (max_y < top)
        delta = max_y - top;

    decomp::bef32(y_ea) = center + delta;
    return delta;
}

namespace {

constexpr u32 kScrollLimitOperatorNew = 0x029F1594u;
constexpr u32 kScrollLimitBytes = 0x2Cu;
constexpr u32 kScrollLimitBoundBytes = 0x10u;
constexpr u32 kScrollLimitSlotCtor = 0x029B0E68u;
constexpr u32 kScrollLimitBoundMinEa = 0x1017B8E0u;
constexpr u32 kScrollLimitBoundMaxEa = 0x1017B8E4u;
constexpr u32 kScrollLimitFlag0Off = 0x00u;
constexpr u32 kScrollLimitFlag1Off = 0x01u;
constexpr u32 kScrollLimitFlag2Off = 0x02u;
constexpr u32 kScrollLimitBoundOff = 0x04u;
constexpr u32 kScrollLimitSlot0Off = 0x14u;
constexpr u32 kScrollLimitSlot1Off = 0x1Cu;
constexpr u32 kScrollLimitWord0Off = 0x24u;
constexpr u32 kScrollLimitWord1Off = 0x28u;

void writeScrollLimitByte_(u32 ea, u8 value)
{
    *reinterpret_cast<u8*>(static_cast<uintptr_t>(ea)) = value;
}

}  // namespace

// Address: 0x029A98A0
void* sub_029A98A0(void* self, void* scroll_mgr)
{
    (void)scroll_mgr;

    uintptr_t obj = reinterpret_cast<uintptr_t>(self);
    if (obj == 0)
    {
        obj = reinterpret_cast<uintptr_t>(
            decomp::call<void*>(kScrollLimitOperatorNew, kScrollLimitBytes));
        if (obj == 0)
        {
            decomp::set_guest_gpr(3, 0u);
            return nullptr;
        }
    }

    const u32 self_ea = static_cast<u32>(obj);
    writeScrollLimitByte_(self_ea + kScrollLimitFlag2Off, 0);
    writeScrollLimitByte_(self_ea + kScrollLimitFlag0Off, 0);
    writeScrollLimitByte_(self_ea + kScrollLimitFlag1Off, 0);

    uintptr_t bound = obj + kScrollLimitBoundOff;
    if (static_cast<u32>(bound) == 0u)
    {
        bound = reinterpret_cast<uintptr_t>(
            decomp::call<void*>(kScrollLimitOperatorNew, kScrollLimitBoundBytes));
    }

    if (bound != 0)
    {
        const u32 bound_ea = static_cast<u32>(bound);
        const f32 bound_min = decomp::bef32(kScrollLimitBoundMinEa);
        const f32 bound_max = decomp::bef32(kScrollLimitBoundMaxEa);
        decomp::bef32(bound_ea + 0x0u) = bound_min;
        decomp::bef32(bound_ea + 0x8u) = bound_max;
        decomp::bef32(bound_ea + 0x4u) = bound_min;
        decomp::bef32(bound_ea + 0xCu) = bound_max;
    }

    decomp::call<void>(
        kScrollLimitSlotCtor, guestPtr(self_ea + kScrollLimitSlot0Off), 0u, 0u);
    decomp::call<void>(
        kScrollLimitSlotCtor, guestPtr(self_ea + kScrollLimitSlot1Off), 0u, 0u);

    decomp::be32(self_ea + kScrollLimitWord1Off) = 0u;
    decomp::be32(self_ea + kScrollLimitWord0Off) = 0u;

    decomp::set_guest_gpr(3, self_ea);
    return guestPtr(self_ea);
}

namespace {

constexpr u32 kScrollLimitSlotOperatorNew = 0x029F1594u;
constexpr u32 kScrollLimitSlotBytes = 0x8u;
constexpr u32 kScrollLimitSlotWordOff = 0x00u;
constexpr u32 kScrollLimitSlotFlagOff = 0x04u;

}  // namespace

// Address: 0x029B0E68
void* sub_029B0E68(void* self, u32 word, u8 flag)
{
    uintptr_t obj = reinterpret_cast<uintptr_t>(self);
    if (obj == 0)
    {
        obj = reinterpret_cast<uintptr_t>(
            decomp::call<void*>(kScrollLimitSlotOperatorNew, kScrollLimitSlotBytes));
        if (obj == 0)
        {
            decomp::set_guest_gpr(3, 0u);
            return nullptr;
        }
    }

    const u32 self_ea = static_cast<u32>(obj);
    writeScrollLimitByte_(self_ea + kScrollLimitSlotFlagOff, flag);
    decomp::be32(self_ea + kScrollLimitSlotWordOff) = word;

    decomp::set_guest_gpr(3, self_ea);
    return guestPtr(self_ea);
}

namespace {

constexpr u32 kScrollEffectOperatorNew = 0x029F1594u;
constexpr u32 kScrollEffectBytes = 0x54u;
constexpr u32 kScrollEffectMemberCtor = 0x029A8090u;
constexpr u32 kScrollEffectZeroEa = 0x1017B830u;
constexpr u32 kScrollEffectSentinelEa = 0x1017B834u;
constexpr u32 kScrollEffectOneEa = 0x1017B838u;
constexpr u32 kScrollEffectCenterXEa = 0x1017B83Cu;
constexpr u32 kScrollEffectCenterYEa = 0x1017B840u;
constexpr u32 kScrollEffectMemberOff = 0x3Cu;
constexpr u32 kScrollEffectFlag0Off = 0x38u;
constexpr u32 kScrollEffectFlag1Off = 0x39u;

void writeScrollEffectByte_(u32 ea, u8 value)
{
    *reinterpret_cast<u8*>(static_cast<uintptr_t>(ea)) = value;
}

}  // namespace

// Address: 0x029A873C
ScrollEffectMgr::ScrollEffectMgr(BgScrollMgr* scroll_mgr)
{
    (void)scroll_mgr;

    uintptr_t obj = static_cast<uintptr_t>(decomp::guest_gpr(3));
    if (obj == 0)
    {
        obj = reinterpret_cast<uintptr_t>(
            decomp::call<void*>(kScrollEffectOperatorNew, kScrollEffectBytes));
        if (obj == 0)
        {
            decomp::set_guest_gpr(3, 0u);
            return;
        }
    }

    const u32 self_ea = static_cast<u32>(obj);
    const f32 zero = decomp::bef32(kScrollEffectZeroEa);
    const f32 sentinel = decomp::bef32(kScrollEffectSentinelEa);
    const f32 one = decomp::bef32(kScrollEffectOneEa);
    const f32 center_x = decomp::bef32(kScrollEffectCenterXEa);
    const f32 center_y = decomp::bef32(kScrollEffectCenterYEa);

    decomp::be32(self_ea + 0x20u) = 0u;
    decomp::bef32(self_ea + 0x1Cu) = zero;
    decomp::bef32(self_ea + 0x0Cu) = zero;
    decomp::bef32(self_ea + 0x04u) = zero;
    decomp::bef32(self_ea + 0x00u) = zero;
    decomp::bef32(self_ea + 0x18u) = zero;
    decomp::bef32(self_ea + 0x34u) = zero;
    decomp::bef32(self_ea + 0x08u) = one;
    decomp::bef32(self_ea + 0x2Cu) = center_x;
    decomp::bef32(self_ea + 0x14u) = sentinel;
    decomp::bef32(self_ea + 0x28u) = one;
    decomp::be32(self_ea + 0x24u) = 0u;
    writeScrollEffectByte_(self_ea + kScrollEffectFlag0Off, 0);
    decomp::bef32(self_ea + 0x10u) = sentinel;
    writeScrollEffectByte_(self_ea + kScrollEffectFlag1Off, 0);
    decomp::bef32(self_ea + 0x30u) = center_y;

    decomp::call<void>(kScrollEffectMemberCtor, guestPtr(self_ea + kScrollEffectMemberOff), 0u);

    decomp::set_guest_gpr(3, self_ea);
}

namespace {

constexpr u32 kScrollEffectMemberOperatorNew = 0x029F1594u;
constexpr u32 kScrollEffectMemberBytes = 0x18u;
constexpr u32 kScrollEffectMemberZeroEa = 0x1017B7A0u;
constexpr u32 kScrollEffectMemberOneEa = 0x1017B7A4u;
constexpr u32 kScrollEffectMemberWordOff = 0x00u;
constexpr u32 kScrollEffectMemberFloat4Off = 0x04u;
constexpr u32 kScrollEffectMemberFloat8Off = 0x08u;
constexpr u32 kScrollEffectMemberArgOff = 0x0Cu;
constexpr u32 kScrollEffectMemberFloat10Off = 0x10u;
constexpr u32 kScrollEffectMemberFloat14Off = 0x14u;

}  // namespace

// Address: 0x029A8090
void* sub_029A8090(void* self, u32 arg)
{
    uintptr_t obj = reinterpret_cast<uintptr_t>(self);
    if (obj == 0)
    {
        obj = reinterpret_cast<uintptr_t>(
            decomp::call<void*>(kScrollEffectMemberOperatorNew, kScrollEffectMemberBytes));
        if (obj == 0)
        {
            decomp::set_guest_gpr(3, 0u);
            return nullptr;
        }
    }

    const u32 self_ea = static_cast<u32>(obj);
    const f32 zero = decomp::bef32(kScrollEffectMemberZeroEa);
    const f32 one = decomp::bef32(kScrollEffectMemberOneEa);

    decomp::be32(self_ea + kScrollEffectMemberWordOff) = 0u;
    decomp::bef32(self_ea + kScrollEffectMemberFloat8Off) = zero;
    decomp::bef32(self_ea + kScrollEffectMemberFloat10Off) = one;
    decomp::bef32(self_ea + kScrollEffectMemberFloat14Off) = zero;
    decomp::bef32(self_ea + kScrollEffectMemberFloat4Off) = zero;
    decomp::be32(self_ea + kScrollEffectMemberArgOff) = arg;

    decomp::set_guest_gpr(3, self_ea);
    return guestPtr(self_ea);
}

namespace {

constexpr u32 kScrollInfoOperatorNew = 0x029F1594u;
constexpr u32 kScrollInfoBytes = 0x24u;
constexpr u32 kScrollInfoIDisposerCtor = 0x02A0A2FCu;
constexpr u32 kScrollInfoVtbl = 0x1017B7C4u;
constexpr u32 kScrollInfoGetScrollData = 0x02699B78u;
constexpr u32 kScrollInfoDirTable = 0x1017B7D4u;
constexpr u32 kScrollInfoDirSubTable = 0x1017B7F8u;
constexpr u32 kScrollInfoDirCount = 9u;
constexpr u32 kScrollInfoVtblOff = 0x0Cu;
constexpr u32 kScrollInfoScrollOff = 0x10u;
constexpr u32 kScrollInfoZoomTypeOff = 0x11u;
constexpr u32 kScrollInfoZoomIdOff = 0x12u;
constexpr u32 kScrollInfoZoomChangeOff = 0x13u;
constexpr u32 kScrollInfoDirOff = 0x14u;
constexpr u32 kScrollInfoDirByteOff = 0x15u;
constexpr u32 kScrollInfoFlagOff = 0x16u;
constexpr u32 kScrollInfoMappedDirOff = 0x18u;
constexpr u32 kScrollInfoMappedDirSubOff = 0x1Cu;
constexpr u32 kScrollInfoDataOff = 0x20u;
constexpr u32 kAreaScrollOff = 0x0Du;
constexpr u32 kAreaZoomTypeOff = 0x0Eu;
constexpr u32 kAreaZoomIdOff = 0x0Fu;
constexpr u32 kAreaZoomChangeOff = 0x10u;
constexpr u32 kAreaDirOff = 0x14u;
constexpr u32 kAreaDirByteOff = 0x15u;
constexpr u32 kAreaFlagByteOff = 0x19u;

void writeScrollInfoByte_(u32 ea, u8 value)
{
    *reinterpret_cast<u8*>(static_cast<uintptr_t>(ea)) = value;
}

}  // namespace

// Address: 0x029A8318
void* sub_029A8318(void* self, void* file, const void* area, void* scroll_mgr)
{
    (void)scroll_mgr;

    uintptr_t obj = reinterpret_cast<uintptr_t>(self);
    if (obj == 0)
    {
        obj = reinterpret_cast<uintptr_t>(
            decomp::call<void*>(kScrollInfoOperatorNew, kScrollInfoBytes));
        if (obj == 0)
        {
            decomp::set_guest_gpr(3, 0u);
            return nullptr;
        }
    }

    const u32 self_ea = static_cast<u32>(obj);
    const u32 area_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(area));

    decomp::call<void>(kScrollInfoIDisposerCtor, guestPtr(self_ea));
    decomp::be32(self_ea + kScrollInfoVtblOff) = kScrollInfoVtbl;

    const u8 scroll_id = guestByte(area_ea + kAreaScrollOff);
    writeScrollInfoByte_(self_ea + kScrollInfoScrollOff, scroll_id);
    writeScrollInfoByte_(self_ea + kScrollInfoZoomTypeOff, guestByte(area_ea + kAreaZoomTypeOff));
    writeScrollInfoByte_(self_ea + kScrollInfoZoomIdOff, guestByte(area_ea + kAreaZoomIdOff));
    writeScrollInfoByte_(
        self_ea + kScrollInfoZoomChangeOff, guestByte(area_ea + kAreaZoomChangeOff));
    writeScrollInfoByte_(self_ea + kScrollInfoDirOff, guestByte(area_ea + kAreaDirOff));
    writeScrollInfoByte_(self_ea + kScrollInfoDirByteOff, guestByte(area_ea + kAreaDirByteOff));
    writeScrollInfoByte_(self_ea + kScrollInfoFlagOff, guestByte(area_ea + kAreaFlagByteOff));

    decomp::be32(self_ea + kScrollInfoMappedDirOff) = 0u;
    decomp::be32(self_ea + kScrollInfoMappedDirSubOff) = 3u;
    decomp::be32(self_ea + kScrollInfoDataOff) = decomp::call<u32>(
        kScrollInfoGetScrollData, file, static_cast<u32>(scroll_id));

    const u32 direction = static_cast<u32>(guestByte(self_ea + kScrollInfoDirOff));
    if (direction < kScrollInfoDirCount)
    {
        decomp::be32(self_ea + kScrollInfoMappedDirOff) =
            decomp::be32(kScrollInfoDirTable + direction * 4u);
        decomp::be32(self_ea + kScrollInfoMappedDirSubOff) =
            decomp::be32(kScrollInfoDirSubTable + direction * 4u);
    }

    decomp::set_guest_gpr(3, self_ea);
    return guestPtr(self_ea);
}

namespace {

constexpr u32 kMaxStopOperatorNew = 0x029F1594u;
constexpr u32 kMaxStopBytes = 0x63Cu;
constexpr u32 kMaxStopIDisposerCtor = 0x02A0A2FCu;
constexpr u32 kMaxStopVtbl = 0x1018B78Cu;
constexpr u32 kMaxStopMemberBytes = 0x614u;
constexpr u32 kMaxStopSetBuffer = 0x029F1E88u;
constexpr u32 kMaxStopVtblOff = 0x0Cu;
constexpr u32 kMaxStopBoundOff = 0x10u;
constexpr u32 kMaxStopMemberOff = 0x20u;
constexpr u32 kMaxStopLimitOff = 0x634u;
constexpr u32 kMaxStopFlag0Off = 0x638u;
constexpr u32 kMaxStopFlag1Off = 0x639u;
constexpr u32 kMaxStopMemberSlotsOff = 0x14u;
constexpr u32 kMaxStopMemberObjectsOff = 0x40u;
constexpr u32 kMaxStopMemberSlotBytes = 0x2Cu;
constexpr u32 kMaxStopMemberSlotCount = 31u;
constexpr u32 kMaxStopMemberTailOff = 0x554u;
constexpr u32 kMaxStopMemberBufferOff = 0x594u;
constexpr u32 kMaxStopMemberBufferCount = 0x20u;

void writeMaxStopByte_(u32 ea, u8 value)
{
    *reinterpret_cast<u8*>(static_cast<uintptr_t>(ea)) = value;
}

}  // namespace

// Address: 0x029A7BDC
void* sub_029A7BDC(void* self, const void* scroll, void* scroll_limit, void* scroll_mgr)
{
    (void)scroll_mgr;

    uintptr_t obj = reinterpret_cast<uintptr_t>(self);
    if (obj == 0)
    {
        obj = reinterpret_cast<uintptr_t>(
            decomp::call<void*>(kMaxStopOperatorNew, kMaxStopBytes));
        if (obj == 0)
        {
            decomp::set_guest_gpr(3, 0u);
            return nullptr;
        }
    }

    const u32 self_ea = static_cast<u32>(obj);
    const u32 scroll_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(scroll));

    decomp::call<void>(kMaxStopIDisposerCtor, guestPtr(self_ea));
    decomp::be32(self_ea + kMaxStopVtblOff) = kMaxStopVtbl;

    decomp::be32(self_ea + kMaxStopBoundOff + 0x0u) = decomp::be32(scroll_ea + 0x0u);
    decomp::be32(self_ea + kMaxStopBoundOff + 0x4u) = decomp::be32(scroll_ea + 0x4u);
    decomp::be32(self_ea + kMaxStopBoundOff + 0x8u) = decomp::be32(scroll_ea + 0x8u);
    decomp::be32(self_ea + kMaxStopBoundOff + 0xCu) = decomp::be32(scroll_ea + 0xCu);

    uintptr_t member = obj + kMaxStopMemberOff;
    if (static_cast<u32>(member) == 0u)
    {
        member = reinterpret_cast<uintptr_t>(
            decomp::call<void*>(kMaxStopOperatorNew, kMaxStopMemberBytes));
    }

    if (member != 0)
    {
        const u32 member_ea = static_cast<u32>(member);
        const u32 slots_ea = member_ea + kMaxStopMemberSlotsOff;

        decomp::be32(member_ea + 0x0u) = 0u;
        decomp::be32(member_ea + 0x4u) = 0u;
        decomp::be32(member_ea + 0x8u) = 0u;
        decomp::be32(member_ea + 0xCu) = slots_ea;

        for (u32 i = 0; i < kMaxStopMemberSlotCount; ++i)
        {
            decomp::be32(slots_ea + i * kMaxStopMemberSlotBytes) =
                member_ea + kMaxStopMemberObjectsOff + i * kMaxStopMemberSlotBytes;
        }

        decomp::be32(slots_ea + kMaxStopMemberTailOff) = 0u;
        decomp::be32(member_ea + 0x10u) = slots_ea;
        decomp::call<void>(
            kMaxStopSetBuffer,
            guestPtr(member_ea),
            kMaxStopMemberBufferCount,
            guestPtr(member_ea + kMaxStopMemberBufferOff));
    }

    writeMaxStopByte_(self_ea + kMaxStopFlag0Off, 0);
    decomp::be32(self_ea + kMaxStopLimitOff) =
        static_cast<u32>(reinterpret_cast<uintptr_t>(scroll_limit));
    writeMaxStopByte_(self_ea + kMaxStopFlag1Off, 0);

    decomp::set_guest_gpr(3, self_ea);
    return guestPtr(self_ea);
}

namespace {

constexpr u32 kKyokaiVelOperatorNew = 0x029F1594u;
constexpr u32 kKyokaiVelBytes = 0x18u;
constexpr u32 kKyokaiVelIDisposerCtor = 0x02A0A2FCu;
constexpr u32 kKyokaiVelVtbl = 0x1018B6C4u;
constexpr u32 kKyokaiVelVtblOff = 0x0Cu;
constexpr u32 kKyokaiVelArgOff = 0x10u;
constexpr u32 kKyokaiVelFlag0Off = 0x14u;
constexpr u32 kKyokaiVelFlag1Off = 0x15u;
constexpr u32 kKyokaiVelFlag2Off = 0x16u;
constexpr u32 kKyokaiVelFlag3Off = 0x17u;

void writeKyokaiVelByte_(u32 ea, u8 value)
{
    *reinterpret_cast<u8*>(static_cast<uintptr_t>(ea)) = value;
}

}  // namespace

// Address: 0x029A6FA4
void* sub_029A6FA4(void* self, u32 arg, void* scroll_mgr)
{
    (void)scroll_mgr;

    uintptr_t obj = reinterpret_cast<uintptr_t>(self);
    if (obj == 0)
    {
        obj = reinterpret_cast<uintptr_t>(
            decomp::call<void*>(kKyokaiVelOperatorNew, kKyokaiVelBytes));
        if (obj == 0)
        {
            decomp::set_guest_gpr(3, 0u);
            return nullptr;
        }
    }

    const u32 self_ea = static_cast<u32>(obj);

    decomp::call<void>(kKyokaiVelIDisposerCtor, guestPtr(self_ea));
    decomp::be32(self_ea + kKyokaiVelArgOff) = arg;
    writeKyokaiVelByte_(self_ea + kKyokaiVelFlag0Off, 0);
    decomp::be32(self_ea + kKyokaiVelVtblOff) = kKyokaiVelVtbl;
    writeKyokaiVelByte_(self_ea + kKyokaiVelFlag1Off, 0);
    writeKyokaiVelByte_(self_ea + kKyokaiVelFlag2Off, 0);
    writeKyokaiVelByte_(self_ea + kKyokaiVelFlag3Off, 0);

    decomp::set_guest_gpr(3, self_ea);
    return guestPtr(self_ea);
}

namespace {

constexpr u32 kTrackingMgrOperatorNew = 0x029F1594u;
constexpr u32 kTrackingMgrBytes = 0x38u;
constexpr u32 kTrackingMgrZoomHioCtor = 0x029B0130u;
constexpr u32 kTrackingMgrVtbl = 0x1017BD90u;
constexpr u32 kTrackingMgrZoomFromBound = 0x029AD920u;
constexpr u32 kTrackingMgrMemberCtor = 0x029AF880u;
constexpr u32 kTrackingMgrCanTrack = 0x029AEA40u;
constexpr u32 kTrackingMgrGetZoomHioData = 0x029B00D4u;
constexpr u32 kTrackingMgrGetZoomTargetMin = 0x029B0EBCu;
constexpr u32 kTrackingMgrAdjustZoomTarget = 0x029AEB28u;
constexpr u32 kTrackingMgrOneEa = 0x1017BDA0u;
constexpr u32 kTrackingMgrVtblOff = 0x0Cu;
constexpr u32 kTrackingMgrDirFlagOff = 0x1Cu;
constexpr u32 kTrackingMgrAreaFlagOff = 0x1Du;
constexpr u32 kTrackingMgrFlag1EOff = 0x1Eu;
constexpr u32 kTrackingMgrFlag1FOff = 0x1Fu;
constexpr u32 kTrackingMgrFlag20Off = 0x20u;
constexpr u32 kTrackingMgrZoomOff = 0x24u;
constexpr u32 kTrackingMgrWord28Off = 0x28u;
constexpr u32 kTrackingMgrWord2COff = 0x2Cu;
constexpr u32 kTrackingMgrWord30Off = 0x30u;
constexpr u32 kTrackingMgrMemberOff = 0x34u;
constexpr u32 kTrackingMgrScrollInfoZoomTypeOff = 0x11u;
constexpr u32 kTrackingMgrScrollInfoZoomIdOff = 0x12u;
constexpr u32 kTrackingMgrScrollInfoMappedDirOff = 0x18u;

void writeTrackingMgrByte_(u32 ea, u8 value)
{
    *reinterpret_cast<u8*>(static_cast<uintptr_t>(ea)) = value;
}

}  // namespace

// Address: 0x029AEB3C
void* sub_029AEB3C(
    void* self,
    const void* scroll,
    const void* scroll_info,
    u8 area_flag,
    void* scroll_limit,
    void* scroll_mgr)
{
    uintptr_t obj = reinterpret_cast<uintptr_t>(self);
    if (obj == 0)
    {
        obj = reinterpret_cast<uintptr_t>(
            decomp::call<void*>(kTrackingMgrOperatorNew, kTrackingMgrBytes));
        if (obj == 0)
        {
            decomp::set_guest_gpr(3, 0u);
            return nullptr;
        }
    }

    const u32 self_ea = static_cast<u32>(obj);
    const u32 scroll_info_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(scroll_info));

    decomp::call<void>(
        kTrackingMgrZoomHioCtor,
        guestPtr(self_ea),
        static_cast<u32>(guestByte(scroll_info_ea + kTrackingMgrScrollInfoZoomTypeOff)),
        static_cast<u32>(guestByte(scroll_info_ea + kTrackingMgrScrollInfoZoomIdOff)),
        scroll_limit,
        scroll_mgr);
    decomp::be32(self_ea + kTrackingMgrVtblOff) = kTrackingMgrVtbl;

    const u32 mapped_dir = decomp::be32(scroll_info_ea + kTrackingMgrScrollInfoMappedDirOff);
    const u8 dir_flag = (mapped_dir == 2u || mapped_dir == 3u) ? 1 : 0;
    writeTrackingMgrByte_(self_ea + kTrackingMgrFlag1FOff, 0);
    writeTrackingMgrByte_(self_ea + kTrackingMgrFlag20Off, 0);
    writeTrackingMgrByte_(self_ea + kTrackingMgrDirFlagOff, dir_flag);
    writeTrackingMgrByte_(self_ea + kTrackingMgrFlag1EOff, 0);
    writeTrackingMgrByte_(self_ea + kTrackingMgrAreaFlagOff, area_flag);

    const f32 zoom = decomp::call<f32>(kTrackingMgrZoomFromBound, scroll);
    decomp::be32(self_ea + kTrackingMgrWord30Off) = 0u;
    decomp::be32(self_ea + kTrackingMgrWord2COff) = 0u;
    decomp::bef32(self_ea + kTrackingMgrZoomOff) = zoom;
    decomp::be32(self_ea + kTrackingMgrWord28Off) = 0u;
    decomp::be32(self_ea + kTrackingMgrMemberOff) = static_cast<u32>(
        reinterpret_cast<uintptr_t>(
            decomp::call<void*>(kTrackingMgrMemberCtor, nullptr, scroll_mgr)));

    if (decomp::call<u32>(kTrackingMgrCanTrack, guestPtr(self_ea)) != 0)
    {
        void* const zoom_hio_data =
            decomp::call<void*>(kTrackingMgrGetZoomHioData, guestPtr(self_ea));
        const f32 min_zoom =
            decomp::call<f32>(kTrackingMgrGetZoomTargetMin, zoom_hio_data, 0u);
        const f32 adjusted =
            decomp::call<f32>(kTrackingMgrAdjustZoomTarget, guestPtr(self_ea), min_zoom);
        const u32 zoom_word = (adjusted == decomp::bef32(kTrackingMgrOneEa)) ? 0u : 0x35u;
        writeTrackingMgrByte_(self_ea + kTrackingMgrFlag1EOff, 0);
        decomp::be32(self_ea + kTrackingMgrWord2COff) = zoom_word;
        decomp::be32(self_ea + kTrackingMgrWord30Off) = 0x18u;
    }

    decomp::set_guest_gpr(3, self_ea);
    return guestPtr(self_ea);
}

namespace {

constexpr u32 kZoomAreaMgrOperatorNew = 0x029F1594u;
constexpr u32 kZoomAreaMgrBytes = 0x1B0u;
constexpr u32 kZoomAreaMgrIDisposerCtor = 0x02A0A2FCu;
constexpr u32 kZoomAreaMgrVtbl = 0x1017C0C0u;
constexpr u32 kZoomAreaMgrMemberBytes = 0x1A0u;
constexpr u32 kZoomAreaMgrArrayConstruct = 0x02AFA350u;
constexpr u32 kZoomAreaMgrElemCtor = 0x029AF380u;
constexpr u32 kZoomAreaMgrVtblOff = 0x0Cu;
constexpr u32 kZoomAreaMgrMemberOff = 0x10u;
constexpr u32 kZoomAreaMgrArrayOff = 0x10u;
constexpr u32 kZoomAreaMgrElemBytes = 0x14u;
constexpr u32 kZoomAreaMgrElemCount = 0x14u;

}  // namespace

// Address: 0x029B17C8
void* sub_029B17C8(void* self, void* scroll_mgr)
{
    (void)scroll_mgr;

    uintptr_t obj = reinterpret_cast<uintptr_t>(self);
    if (obj == 0)
    {
        obj = reinterpret_cast<uintptr_t>(
            decomp::call<void*>(kZoomAreaMgrOperatorNew, kZoomAreaMgrBytes));
        if (obj == 0)
        {
            decomp::set_guest_gpr(3, 0u);
            return nullptr;
        }
    }

    const u32 self_ea = static_cast<u32>(obj);

    decomp::call<void>(kZoomAreaMgrIDisposerCtor, guestPtr(self_ea));
    decomp::be32(self_ea + kZoomAreaMgrVtblOff) = kZoomAreaMgrVtbl;

    uintptr_t member = obj + kZoomAreaMgrMemberOff;
    if (static_cast<u32>(member) == 0u)
    {
        member = reinterpret_cast<uintptr_t>(
            decomp::call<void*>(kZoomAreaMgrOperatorNew, kZoomAreaMgrMemberBytes));
    }

    if (member != 0)
    {
        const u32 member_ea = static_cast<u32>(member);

        decomp::be32(member_ea + 0xCu) = 0u;
        decomp::be32(member_ea + 0x8u) = 0u;
        decomp::be32(member_ea + 0x4u) = 0u;
        decomp::be32(member_ea + 0x0u) = 0u;
        decomp::call<void>(
            kZoomAreaMgrArrayConstruct,
            guestPtr(member_ea + kZoomAreaMgrArrayOff),
            kZoomAreaMgrElemCount,
            kZoomAreaMgrElemBytes,
            guestPtr(kZoomAreaMgrElemCtor));
        decomp::be32(member_ea + 0xCu) = 0u;
        decomp::be32(member_ea + 0x8u) = 0u;
        decomp::be32(member_ea + 0x4u) = kZoomAreaMgrElemCount;
        decomp::be32(member_ea + 0x0u) = member_ea + kZoomAreaMgrArrayOff;
    }

    decomp::set_guest_gpr(3, self_ea);
    return guestPtr(self_ea);
}

namespace {

constexpr u32 kBcOperatorNew = 0x029F1594u;
constexpr u32 kBcBytes = 0x9Cu;
constexpr u32 kBcBaseCtor = 0x029A9FB8u;
constexpr u32 kBcVtbl = 0x1017BA70u;
constexpr u32 kBcFinish = 0x029AB164u;
constexpr u32 kBcVtblOff = 0x0Cu;
constexpr u32 kBcMember0Off = 0x3Cu;
constexpr u32 kBcMember1Off = 0x6Cu;
constexpr u32 kBcMemberBytes = 0x30u;
constexpr u32 kBcMemberBufferOff = 0x10u;
constexpr u32 kBcMemberCapacity = 8u;

void constructBcRing_(uintptr_t member)
{
    if (static_cast<u32>(member) == 0u)
    {
        member = reinterpret_cast<uintptr_t>(
            decomp::call<void*>(kBcOperatorNew, kBcMemberBytes));
        if (member == 0)
            return;
    }

    const u32 member_ea = static_cast<u32>(member);
    decomp::be32(member_ea + 0xCu) = 0u;
    decomp::be32(member_ea + 0x8u) = 0u;
    decomp::be32(member_ea + 0x0u) = member_ea + kBcMemberBufferOff;
    decomp::be32(member_ea + 0x4u) = kBcMemberCapacity;
}

}  // namespace

// Address: 0x029AB578
void* sub_029AB578(void* self, void* scroll_mgr)
{
    (void)scroll_mgr;

    uintptr_t obj = reinterpret_cast<uintptr_t>(self);
    if (obj == 0)
    {
        obj = reinterpret_cast<uintptr_t>(
            decomp::call<void*>(kBcOperatorNew, kBcBytes));
        if (obj == 0)
        {
            decomp::set_guest_gpr(3, 0u);
            return nullptr;
        }
    }

    const u32 self_ea = static_cast<u32>(obj);

    decomp::call<void>(kBcBaseCtor, guestPtr(self_ea));
    decomp::be32(self_ea + kBcVtblOff) = kBcVtbl;

    constructBcRing_(obj + kBcMember0Off);
    constructBcRing_(obj + kBcMember1Off);

    decomp::call<void>(kBcFinish, guestPtr(self_ea));

    decomp::set_guest_gpr(3, self_ea);
    return guestPtr(self_ea);
}

namespace {

constexpr u32 kBcBaseOperatorNew = 0x029F1594u;
constexpr u32 kBcBaseBytes = 0x3Cu;
constexpr u32 kBcBaseIDisposerCtor = 0x02A0A2FCu;
constexpr u32 kBcBaseVtbl = 0x1017B960u;
constexpr u32 kBcBaseZeroEa = 0x1017B970u;
constexpr u32 kBcBaseVtblOff = 0x0Cu;
constexpr u32 kBcBaseHalfOff = 0x10u;
constexpr u32 kBcBaseHalfBytes = 0x2u;
constexpr u32 kBcBaseFlag12Off = 0x12u;
constexpr u32 kBcBaseFlag13Off = 0x13u;
constexpr u32 kBcBaseFlag14Off = 0x14u;
constexpr u32 kBcBaseFlag15Off = 0x15u;
constexpr u32 kBcBaseFlag16Off = 0x16u;
constexpr u32 kBcBaseFlag17Off = 0x17u;
constexpr u32 kBcBaseVecOff = 0x18u;
constexpr u32 kBcBaseVecBytes = 0x0Cu;
constexpr u32 kBcBaseWord24Off = 0x24u;
constexpr u32 kBcBaseWord28Off = 0x28u;
constexpr u32 kBcBaseFloat2COff = 0x2Cu;
constexpr u32 kBcBaseFloat30Off = 0x30u;
constexpr u32 kBcBaseFloat34Off = 0x34u;
constexpr u32 kBcBaseFloat38Off = 0x38u;

void writeBcBaseByte_(u32 ea, u8 value)
{
    *reinterpret_cast<u8*>(static_cast<uintptr_t>(ea)) = value;
}

}  // namespace

// Address: 0x029A9FB8
void* sub_029A9FB8(void* self)
{
    uintptr_t obj = reinterpret_cast<uintptr_t>(self);
    if (obj == 0)
    {
        obj = reinterpret_cast<uintptr_t>(
            decomp::call<void*>(kBcBaseOperatorNew, kBcBaseBytes));
        if (obj == 0)
        {
            decomp::set_guest_gpr(3, 0u);
            return nullptr;
        }
    }

    const u32 self_ea = static_cast<u32>(obj);

    decomp::call<void>(kBcBaseIDisposerCtor, guestPtr(self_ea));
    decomp::be32(self_ea + kBcBaseVtblOff) = kBcBaseVtbl;

    uintptr_t half = obj + kBcBaseHalfOff;
    if (static_cast<u32>(half) == 0u)
    {
        half = reinterpret_cast<uintptr_t>(
            decomp::call<void*>(kBcBaseOperatorNew, kBcBaseHalfBytes));
    }
    if (half != 0)
        decomp::be16(static_cast<u32>(half)) = 0u;

    writeBcBaseByte_(self_ea + kBcBaseFlag17Off, 0);
    writeBcBaseByte_(self_ea + kBcBaseFlag16Off, 0);
    writeBcBaseByte_(self_ea + kBcBaseFlag15Off, 1);

    const f32 zero = decomp::bef32(kBcBaseZeroEa);

    uintptr_t vec = obj + kBcBaseVecOff;
    if (static_cast<u32>(vec) == 0u)
    {
        vec = reinterpret_cast<uintptr_t>(
            decomp::call<void*>(kBcBaseOperatorNew, kBcBaseVecBytes));
    }

    writeBcBaseByte_(self_ea + kBcBaseFlag12Off, 1);
    writeBcBaseByte_(self_ea + kBcBaseFlag13Off, 1);
    writeBcBaseByte_(self_ea + kBcBaseFlag14Off, 1);

    if (vec != 0)
    {
        const u32 vec_ea = static_cast<u32>(vec);
        decomp::bef32(vec_ea + 0x4u) = zero;
        decomp::bef32(vec_ea + 0x0u) = zero;
        decomp::bef32(vec_ea + 0x8u) = zero;
    }

    decomp::be32(self_ea + kBcBaseWord24Off) = 0u;
    decomp::bef32(self_ea + kBcBaseFloat34Off) = zero;
    decomp::bef32(self_ea + kBcBaseFloat38Off) = zero;
    decomp::bef32(self_ea + kBcBaseFloat30Off) = zero;
    decomp::bef32(self_ea + kBcBaseFloat2COff) = zero;
    decomp::be32(self_ea + kBcBaseWord28Off) = 0u;

    decomp::set_guest_gpr(3, self_ea);
    return guestPtr(self_ea);
}

namespace {

constexpr u32 kBcFinishFrameSize = 0xA0u;
constexpr u32 kBcFinishIdSlotOff = 0x08u;
constexpr u32 kBcFinishPosXOff = 0x0Cu;
constexpr u32 kBcFinishPosYOff = 0x10u;
constexpr u32 kBcFinishPosZOff = 0x14u;
constexpr u32 kBcFinishZeroEa = 0x1017BA90u;
constexpr u32 kBcFinishMaxEa = 0x1017BA94u;
constexpr u32 kBcFinishMinEa = 0x1017BA98u;
constexpr u32 kBcFinishHalfOff = 0x10u;
constexpr u32 kBcFinishFlag12Off = 0x12u;
constexpr u32 kBcFinishFlag13Off = 0x13u;
constexpr u32 kBcFinishFlag14Off = 0x14u;
constexpr u32 kBcFinishFlag15Off = 0x15u;
constexpr u32 kBcFinishFlag16Off = 0x16u;
constexpr u32 kBcFinishFlag17Off = 0x17u;
constexpr u32 kBcFinishVecXOff = 0x18u;
constexpr u32 kBcFinishVecYOff = 0x1Cu;
constexpr u32 kBcFinishVecZOff = 0x20u;
constexpr u32 kBcFinishLiveCountOff = 0x24u;
constexpr u32 kBcFinishFlagCountOff = 0x28u;
constexpr u32 kBcFinishMinXOff = 0x2Cu;
constexpr u32 kBcFinishMaxXOff = 0x30u;
constexpr u32 kBcFinishMinYOff = 0x34u;
constexpr u32 kBcFinishMaxYOff = 0x38u;
constexpr u32 kBcFinishRing0Off = 0x3Cu;
constexpr u32 kBcFinishRing1Off = 0x6Cu;
constexpr u32 kBcFinishRingBufOff = 0x00u;
constexpr u32 kBcFinishRingCapOff = 0x04u;
constexpr u32 kBcFinishRingStartOff = 0x08u;
constexpr u32 kBcFinishRingCountOff = 0x0Cu;
constexpr u32 kBcFinishProfileLiftEa = 0x10004034u;
constexpr u32 kBcFinishProfileParentEa = 0x10004038u;
constexpr u32 kBcFinishProfileChildEa = 0x1000403Cu;
constexpr u32 kBcFinishGetPlayer = 0x029ADD04u;
constexpr u32 kBcFinishActorMgrEa = 0x101C30C8u;
constexpr u32 kBcFinishActorPtrCacheOff = 0x6A20u;
constexpr u32 kBcFinishGetActorPtr = 0x0200A5C8u;
constexpr u32 kBcFinishGetProfileID = 0x02002C80u;
constexpr u32 kBcFinishCarryIdOff = 0x1B98u;
constexpr u32 kBcFinishActorRttiVptrOff = 0x4Cu;
constexpr u32 kBcFinishCheckDerivedSlotOff = 0x0Cu;
constexpr u32 kBcFinishActorTypeInfoGuardEa = 0x101E9CBCu;
constexpr u32 kBcFinishActorTypeInfoEa = 0x101E9CC0u;
constexpr u32 kBcFinishActorTypeInfoVtblEa = 0x1017BA80u;
constexpr u32 kBcFinishActorIdOff = 0x04u;
constexpr u32 kBcFinishActorPosXOff = 0x78u;
constexpr u32 kBcFinishActorPosYOff = 0x7Cu;
constexpr u32 kBcFinishActorPosZOff = 0x80u;
constexpr u32 kBcFinishPlayerStatus0Off = 0x49Cu;
constexpr u32 kBcFinishPlayerStatus5Off = 0x4B0u;
constexpr u32 kBcFinishStatus0Bit = 11u;
constexpr u32 kBcFinishStatus5Bit = 24u;
constexpr u32 kBcFinishPlayerPosXOff = 0x27C0u;
constexpr u32 kBcFinishPlayerPosYOff = 0x27C4u;
constexpr u32 kBcFinishUpdateX = 0x029AB0A8u;
constexpr u32 kBcFinishUpdateY = 0x029AB124u;
constexpr u32 kBcFinishSortBounds = 0x029AA18Cu;
constexpr u32 kBcFinishPlayerCount = 4u;

void writeBcFinishByte_(u32 ea, u8 value)
{
    *reinterpret_cast<u8*>(static_cast<uintptr_t>(ea)) = value;
}

u8 readBcFinishByte_(u32 ea)
{
    return *reinterpret_cast<const u8*>(static_cast<uintptr_t>(ea));
}

void walkBcFinishRing_(u32 self_ea, u32 ring_off, u32 helper)
{
    const s32 count = static_cast<s32>(decomp::be32(self_ea + ring_off + kBcFinishRingCountOff));
    if (count <= 0)
        return;

    const u32 ring_ea = self_ea + ring_off;
    u32 index = 0u;
    do
    {
        const u32 start = decomp::be32(ring_ea + kBcFinishRingStartOff);
        const s32 capacity = static_cast<s32>(decomp::be32(ring_ea + kBcFinishRingCapOff));
        s32 slot = static_cast<s32>(start + index);
        if (slot >= capacity)
            slot -= capacity;
        const u32 buffer_ea = decomp::be32(ring_ea + kBcFinishRingBufOff);
        const f32 value = decomp::bef32(buffer_ea + static_cast<u32>(slot) * 4u);
        decomp::call<void>(helper, guestPtr(self_ea), 0u, value);
        index += 1u;
    } while (index != static_cast<u32>(count));
}

}  // namespace

// Address: 0x029AB164
void sub_029AB164(void* self)
{
    const u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(self));
    const u32 frame_sp = decomp::guest_gpr(1) - kBcFinishFrameSize;
    const f32 zero = decomp::bef32(kBcFinishZeroEa);
    const f32 bound_max = decomp::bef32(kBcFinishMaxEa);
    const f32 bound_min = decomp::bef32(kBcFinishMinEa);

    const f32 saved_min_x = decomp::bef32(self_ea + kBcFinishMinXOff);
    const f32 saved_max_x = decomp::bef32(self_ea + kBcFinishMaxXOff);
    const f32 saved_min_y = decomp::bef32(self_ea + kBcFinishMinYOff);
    const f32 saved_max_y = decomp::bef32(self_ea + kBcFinishMaxYOff);

    decomp::bef32(frame_sp + kBcFinishPosZOff) = zero;
    decomp::bef32(frame_sp + kBcFinishPosXOff) = zero;
    decomp::bef32(frame_sp + kBcFinishPosYOff) = zero;

    decomp::bef32(self_ea + kBcFinishVecXOff) = zero;
    writeBcFinishByte_(self_ea + kBcFinishFlag13Off, 1);
    decomp::be32(self_ea + kBcFinishLiveCountOff) = 0u;
    writeBcFinishByte_(self_ea + kBcFinishFlag12Off, 1);
    writeBcFinishByte_(self_ea + kBcFinishFlag17Off, 0);
    writeBcFinishByte_(self_ea + kBcFinishFlag15Off, 1);
    decomp::be16(self_ea + kBcFinishHalfOff) = 0u;
    decomp::bef32(self_ea + kBcFinishMinXOff) = bound_max;
    decomp::bef32(self_ea + kBcFinishVecYOff) = zero;
    writeBcFinishByte_(self_ea + kBcFinishFlag14Off, 1);
    decomp::bef32(self_ea + kBcFinishMaxYOff) = bound_min;
    decomp::be32(self_ea + kBcFinishFlagCountOff) = 0u;
    decomp::bef32(self_ea + kBcFinishMaxXOff) = bound_min;
    decomp::bef32(self_ea + kBcFinishVecZOff) = zero;
    writeBcFinishByte_(self_ea + kBcFinishFlag16Off, 0);
    decomp::bef32(self_ea + kBcFinishMinYOff) = bound_max;

    const u32 profile_lift = decomp::be32(kBcFinishProfileLiftEa);
    const u32 profile_parent = decomp::be32(kBcFinishProfileParentEa);
    const u32 profile_child = decomp::be32(kBcFinishProfileChildEa);

    u32 first_carry_id = 0u;
    u32 carry_mismatch = 0u;

    for (u32 player_no = 0u; player_no < kBcFinishPlayerCount; ++player_no)
    {
        const u32 player_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(
            decomp::call<void*>(kBcFinishGetPlayer, player_no)));
        if (player_ea == 0u)
            continue;

        decomp::be16(self_ea + kBcFinishHalfOff) = static_cast<u16>(
            decomp::be16(self_ea + kBcFinishHalfOff) | static_cast<u16>(1u << player_no));

        u32 actor_ea = 0u;
        const u32 carry_id = decomp::be32(player_ea + kBcFinishCarryIdOff);
        if (carry_id != 0u)
        {
            decomp::be32(frame_sp + kBcFinishIdSlotOff) = carry_id;
            const u32 actor_mgr_ea = decomp::be32(kBcFinishActorMgrEa);
            actor_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(
                decomp::call<void*>(
                    kBcFinishGetActorPtr,
                    guestPtr(actor_mgr_ea + kBcFinishActorPtrCacheOff),
                    guestPtr(frame_sp + kBcFinishIdSlotOff))));
            if (actor_ea != 0u)
            {
                u32 profile_id = decomp::call<u32>(kBcFinishGetProfileID, guestPtr(actor_ea));
                bool profile_ok = profile_id == profile_lift;
                if (!profile_ok)
                {
                    profile_id = decomp::call<u32>(kBcFinishGetProfileID, guestPtr(actor_ea));
                    profile_ok = profile_id == profile_parent;
                }
                if (!profile_ok)
                {
                    profile_id = decomp::call<u32>(kBcFinishGetProfileID, guestPtr(actor_ea));
                    profile_ok = profile_id == profile_child;
                }
                if (profile_ok)
                {
                    if (decomp::be32(kBcFinishActorTypeInfoGuardEa) == 0u)
                    {
                        decomp::be32(kBcFinishActorTypeInfoGuardEa) = 1u;
                        decomp::be32(kBcFinishActorTypeInfoEa) = kBcFinishActorTypeInfoVtblEa;
                    }
                    const u32 vtable_ea = decomp::be32(actor_ea + kBcFinishActorRttiVptrOff);
                    const u32 check_ea =
                        decomp::be32(vtable_ea + kBcFinishCheckDerivedSlotOff);
                    if (decomp::call<s32>(
                            check_ea,
                            guestPtr(actor_ea),
                            guestPtr(kBcFinishActorTypeInfoEa)) == 0)
                    {
                        actor_ea = 0u;
                    }
                }
                else
                {
                    actor_ea = 0u;
                }
            }
        }

        if (actor_ea != 0u)
        {
            decomp::be32(frame_sp + kBcFinishPosXOff) =
                decomp::be32(actor_ea + kBcFinishActorPosXOff);
            decomp::be32(frame_sp + kBcFinishPosYOff) =
                decomp::be32(actor_ea + kBcFinishActorPosYOff);
            decomp::be32(frame_sp + kBcFinishPosZOff) =
                decomp::be32(actor_ea + kBcFinishActorPosZOff);

            if (readBcFinishByte_(self_ea + kBcFinishFlag16Off) == 0u)
            {
                const f32 pos_x = decomp::bef32(frame_sp + kBcFinishPosXOff);
                const f32 pos_y = decomp::bef32(frame_sp + kBcFinishPosYOff);
                if (pos_x != zero || pos_y != zero)
                    writeBcFinishByte_(self_ea + kBcFinishFlag16Off, 1);
            }
        }

        if (carry_mismatch == 0u)
        {
            if (actor_ea == 0u)
            {
                carry_mismatch = 1u;
            }
            else if (first_carry_id == 0u)
            {
                first_carry_id = decomp::be32(actor_ea + kBcFinishActorIdOff);
            }
            else if (first_carry_id != decomp::be32(actor_ea + kBcFinishActorIdOff))
            {
                carry_mismatch = 1u;
            }
        }

        decomp::be32(self_ea + kBcFinishLiveCountOff) =
            decomp::be32(self_ea + kBcFinishLiveCountOff) + 1u;

        const u32 status0 = decomp::be32(player_ea + kBcFinishPlayerStatus0Off);
        bool counted = (status0 & (1u << kBcFinishStatus0Bit)) != 0u;
        if (!counted)
        {
            const u32 status5 = decomp::be32(player_ea + kBcFinishPlayerStatus5Off);
            counted = (status5 & (1u << kBcFinishStatus5Bit)) != 0u;
        }
        if (counted)
        {
            decomp::be32(self_ea + kBcFinishFlagCountOff) =
                decomp::be32(self_ea + kBcFinishFlagCountOff) + 1u;
        }

        decomp::call<void>(
            kBcFinishUpdateX,
            guestPtr(self_ea),
            1u,
            decomp::bef32(player_ea + kBcFinishPlayerPosXOff));
        decomp::call<void>(
            kBcFinishUpdateY,
            guestPtr(self_ea),
            1u,
            decomp::bef32(player_ea + kBcFinishPlayerPosYOff));
    }

    if (static_cast<s32>(decomp::be32(self_ea + kBcFinishLiveCountOff)) == 0)
    {
        decomp::bef32(self_ea + kBcFinishMinXOff) = saved_min_x;
        decomp::bef32(self_ea + kBcFinishMinYOff) = saved_min_y;
        decomp::bef32(self_ea + kBcFinishMaxYOff) = saved_max_y;
        decomp::bef32(self_ea + kBcFinishMaxXOff) = saved_max_x;
        decomp::call<void>(kBcFinishSortBounds, guestPtr(self_ea));
        return;
    }

    walkBcFinishRing_(self_ea, kBcFinishRing0Off, kBcFinishUpdateX);
    walkBcFinishRing_(self_ea, kBcFinishRing1Off, kBcFinishUpdateY);

    if (carry_mismatch == 0u)
    {
        decomp::be32(self_ea + kBcFinishVecYOff) =
            decomp::be32(frame_sp + kBcFinishPosYOff);
        decomp::be32(self_ea + kBcFinishVecXOff) =
            decomp::be32(frame_sp + kBcFinishPosXOff);
        decomp::be32(self_ea + kBcFinishVecZOff) =
            decomp::be32(frame_sp + kBcFinishPosZOff);
        writeBcFinishByte_(self_ea + kBcFinishFlag17Off, 1);
    }

    decomp::call<void>(kBcFinishSortBounds, guestPtr(self_ea));
}

namespace {

constexpr u32 kC0BaseOperatorNew = 0x029F1594u;
constexpr u32 kC0BaseBytes = 0x3Cu;
constexpr u32 kC0BaseIDisposerCtor = 0x02A0A2FCu;
constexpr u32 kC0BaseVtbl = 0x1017B960u;
constexpr u32 kC0BaseVtblOff = 0x0Cu;
constexpr u32 kC0BaseHalfOff = 0x10u;
constexpr u32 kC0BaseFlag12Off = 0x12u;
constexpr u32 kC0BaseFlag13Off = 0x13u;
constexpr u32 kC0BaseFlag14Off = 0x14u;
constexpr u32 kC0BaseFlag15Off = 0x15u;
constexpr u32 kC0BaseFlag16Off = 0x16u;
constexpr u32 kC0BaseFlag17Off = 0x17u;
constexpr u32 kC0BaseVecXOff = 0x18u;
constexpr u32 kC0BaseVecYOff = 0x1Cu;
constexpr u32 kC0BaseVecZOff = 0x20u;
constexpr u32 kC0BaseWord24Off = 0x24u;
constexpr u32 kC0BaseWord28Off = 0x28u;
constexpr u32 kC0BaseFloat2COff = 0x2Cu;
constexpr u32 kC0BaseFloat30Off = 0x30u;
constexpr u32 kC0BaseFloat34Off = 0x34u;
constexpr u32 kC0BaseFloat38Off = 0x38u;

void writeC0BaseByte_(u32 ea, u8 value)
{
    *reinterpret_cast<u8*>(static_cast<uintptr_t>(ea)) = value;
}

}  // namespace

// Address: 0x029AA0AC
void* sub_029AA0AC(void* self, void* bc)
{
    uintptr_t obj = reinterpret_cast<uintptr_t>(self);
    if (obj == 0)
    {
        obj = reinterpret_cast<uintptr_t>(
            decomp::call<void*>(kC0BaseOperatorNew, kC0BaseBytes));
        if (obj == 0)
        {
            decomp::set_guest_gpr(3, 0u);
            return nullptr;
        }
    }

    const u32 self_ea = static_cast<u32>(obj);
    const u32 bc_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(bc));

    decomp::call<void>(kC0BaseIDisposerCtor, guestPtr(self_ea));
    decomp::be32(self_ea + kC0BaseVtblOff) = kC0BaseVtbl;

    decomp::be16(self_ea + kC0BaseHalfOff) = decomp::be16(bc_ea + kC0BaseHalfOff);
    writeC0BaseByte_(self_ea + kC0BaseFlag12Off, guestByte(bc_ea + kC0BaseFlag12Off));
    writeC0BaseByte_(self_ea + kC0BaseFlag13Off, guestByte(bc_ea + kC0BaseFlag13Off));
    writeC0BaseByte_(self_ea + kC0BaseFlag14Off, guestByte(bc_ea + kC0BaseFlag14Off));
    writeC0BaseByte_(self_ea + kC0BaseFlag15Off, guestByte(bc_ea + kC0BaseFlag15Off));
    writeC0BaseByte_(self_ea + kC0BaseFlag16Off, guestByte(bc_ea + kC0BaseFlag16Off));
    writeC0BaseByte_(self_ea + kC0BaseFlag17Off, guestByte(bc_ea + kC0BaseFlag17Off));
    decomp::be32(self_ea + kC0BaseVecXOff) = decomp::be32(bc_ea + kC0BaseVecXOff);
    decomp::be32(self_ea + kC0BaseVecYOff) = decomp::be32(bc_ea + kC0BaseVecYOff);
    decomp::be32(self_ea + kC0BaseVecZOff) = decomp::be32(bc_ea + kC0BaseVecZOff);
    decomp::be32(self_ea + kC0BaseWord24Off) = decomp::be32(bc_ea + kC0BaseWord24Off);
    decomp::be32(self_ea + kC0BaseWord28Off) = decomp::be32(bc_ea + kC0BaseWord28Off);
    decomp::bef32(self_ea + kC0BaseFloat2COff) = decomp::bef32(bc_ea + kC0BaseFloat2COff);
    decomp::bef32(self_ea + kC0BaseFloat30Off) = decomp::bef32(bc_ea + kC0BaseFloat30Off);
    decomp::bef32(self_ea + kC0BaseFloat34Off) = decomp::bef32(bc_ea + kC0BaseFloat34Off);
    decomp::bef32(self_ea + kC0BaseFloat38Off) = decomp::bef32(bc_ea + kC0BaseFloat38Off);

    decomp::set_guest_gpr(3, self_ea);
    return guestPtr(self_ea);
}

namespace {

constexpr u32 kC0OperatorNew = 0x029F1594u;
constexpr u32 kC0Bytes = 0xB8u;
constexpr u32 kC0BaseCtor = 0x029AA0ACu;
constexpr u32 kC0Vtbl = 0x1017B974u;
constexpr u32 kC0MemberCtor = 0x029AAC3Cu;
constexpr u32 kC0ZeroEa = 0x1017B984u;
constexpr u32 kC0HalfEa = 0x1017B988u;
constexpr u32 kC0VtblOff = 0x0Cu;
constexpr u32 kC0Member0Off = 0x3Cu;
constexpr u32 kC0Member1Off = 0x4Cu;
constexpr u32 kC0Member2Off = 0x5Cu;
constexpr u32 kC0Member3Off = 0x6Cu;
constexpr u32 kC0FlagOff = 0x7Cu;
constexpr u32 kC0Pair0Off = 0x80u;
constexpr u32 kC0Pair1Off = 0x88u;
constexpr u32 kC0Float90Off = 0x90u;
constexpr u32 kC0Float94Off = 0x94u;
constexpr u32 kC0Float98Off = 0x98u;
constexpr u32 kC0Float9COff = 0x9Cu;
constexpr u32 kC0Pair2Off = 0xA0u;
constexpr u32 kC0BoundMinXOff = 0x2Cu;
constexpr u32 kC0BoundMaxXOff = 0x30u;
constexpr u32 kC0BoundMinYOff = 0x34u;
constexpr u32 kC0BoundMaxYOff = 0x38u;
constexpr u32 kC0CopyMinXOff = 0xA8u;
constexpr u32 kC0CopyMaxXOff = 0xACu;
constexpr u32 kC0CopyMinYOff = 0xB0u;
constexpr u32 kC0CopyMaxYOff = 0xB4u;
constexpr u32 kC0PairBytes = 0x8u;

void writeC0Byte_(u32 ea, u8 value)
{
    *reinterpret_cast<u8*>(static_cast<uintptr_t>(ea)) = value;
}

void constructC0FloatPair_(uintptr_t member, f32 first, f32 second)
{
    if (static_cast<u32>(member) == 0u)
    {
        member = reinterpret_cast<uintptr_t>(
            decomp::call<void*>(kC0OperatorNew, kC0PairBytes));
        if (member == 0)
            return;
    }

    const u32 member_ea = static_cast<u32>(member);
    decomp::bef32(member_ea + 0x4u) = second;
    decomp::bef32(member_ea + 0x0u) = first;
}

}  // namespace

// Address: 0x029AA214
void* sub_029AA214(void* self, void* bc, void* scroll_mgr)
{
    (void)scroll_mgr;

    uintptr_t obj = reinterpret_cast<uintptr_t>(self);
    if (obj == 0)
    {
        obj = reinterpret_cast<uintptr_t>(
            decomp::call<void*>(kC0OperatorNew, kC0Bytes));
        if (obj == 0)
        {
            decomp::set_guest_gpr(3, 0u);
            return nullptr;
        }
    }

    const u32 self_ea = static_cast<u32>(obj);

    decomp::call<void>(kC0BaseCtor, guestPtr(self_ea), bc);
    decomp::be32(self_ea + kC0VtblOff) = kC0Vtbl;

    decomp::call<void>(kC0MemberCtor, guestPtr(self_ea + kC0Member0Off), 1u);
    decomp::call<void>(kC0MemberCtor, guestPtr(self_ea + kC0Member1Off), 0u);
    decomp::call<void>(kC0MemberCtor, guestPtr(self_ea + kC0Member2Off), 3u);
    decomp::call<void>(kC0MemberCtor, guestPtr(self_ea + kC0Member3Off), 2u);

    const f32 zero = decomp::bef32(kC0ZeroEa);
    writeC0Byte_(self_ea + kC0FlagOff, 0);

    constructC0FloatPair_(obj + kC0Pair0Off, zero, zero);
    constructC0FloatPair_(obj + kC0Pair1Off, zero, zero);

    const f32 min_y = decomp::bef32(self_ea + kC0BoundMinYOff);
    const f32 max_y = decomp::bef32(self_ea + kC0BoundMaxYOff);
    decomp::bef32(self_ea + kC0Float90Off) = zero;
    const f32 half = decomp::bef32(kC0HalfEa);
    const f32 min_x = decomp::bef32(self_ea + kC0BoundMinXOff);
    const f32 mid_y = (min_y + max_y) * half;
    const f32 max_x = decomp::bef32(self_ea + kC0BoundMaxXOff);
    decomp::bef32(self_ea + kC0Float98Off) = zero;
    decomp::bef32(self_ea + kC0Float9COff) = zero;
    decomp::bef32(self_ea + kC0Float94Off) = zero;
    const f32 mid_x = (min_x + max_x) * half;

    constructC0FloatPair_(obj + kC0Pair2Off, mid_x, mid_y);

    decomp::bef32(self_ea + kC0CopyMinYOff) = decomp::bef32(self_ea + kC0BoundMinYOff);
    decomp::bef32(self_ea + kC0CopyMinXOff) = decomp::bef32(self_ea + kC0BoundMinXOff);
    decomp::bef32(self_ea + kC0CopyMaxXOff) = decomp::bef32(self_ea + kC0BoundMaxXOff);
    decomp::bef32(self_ea + kC0CopyMaxYOff) = decomp::bef32(self_ea + kC0BoundMaxYOff);

    decomp::set_guest_gpr(3, self_ea);
    return guestPtr(self_ea);
}

namespace {

constexpr u32 kC0MemberOperatorNew = 0x029F1594u;
constexpr u32 kC0MemberBytes = 0x10u;
constexpr u32 kC0MemberFloatEa = 0x1017B9ACu;
constexpr u32 kC0MemberIdOff = 0x00u;
constexpr u32 kC0MemberFlagOff = 0x04u;
constexpr u32 kC0MemberWordOff = 0x08u;
constexpr u32 kC0MemberFloatOff = 0x0Cu;

void writeC0MemberByte_(u32 ea, u8 value)
{
    *reinterpret_cast<u8*>(static_cast<uintptr_t>(ea)) = value;
}

}  // namespace

// Address: 0x029AAC3C
void* sub_029AAC3C(void* self, u32 id)
{
    uintptr_t obj = reinterpret_cast<uintptr_t>(self);
    if (obj == 0)
    {
        obj = reinterpret_cast<uintptr_t>(
            decomp::call<void*>(kC0MemberOperatorNew, kC0MemberBytes));
        if (obj == 0)
        {
            decomp::set_guest_gpr(3, 0u);
            return nullptr;
        }
    }

    const u32 self_ea = static_cast<u32>(obj);
    writeC0MemberByte_(self_ea + kC0MemberFlagOff, 0);
    const f32 value = decomp::bef32(kC0MemberFloatEa);
    decomp::be32(self_ea + kC0MemberWordOff) = 0u;
    decomp::bef32(self_ea + kC0MemberFloatOff) = value;
    decomp::be32(self_ea + kC0MemberIdOff) = id;

    decomp::set_guest_gpr(3, self_ea);
    return guestPtr(self_ea);
}

namespace {

constexpr u32 kConfigMgrOperatorNew = 0x029F1594u;
constexpr u32 kConfigMgrBytes = 0x2Cu;
constexpr u32 kConfigMgrIDisposerCtor = 0x02A0A2FCu;
constexpr u32 kConfigMgrVtbl = 0x1017BB78u;
constexpr u32 kConfigMgrMemberCtor = 0x029A9BB4u;
constexpr u32 kConfigMgrStackCtor = 0x029AD1E8u;
constexpr u32 kConfigMgrCreateMode3 = 0x029ABD18u;
constexpr u32 kConfigMgrCreateDefault = 0x029AC674u;
constexpr u32 kConfigMgrMode2Check = 0x029ADA48u;
constexpr u32 kConfigMgrCreateMode2 = 0x029AD4A0u;
constexpr u32 kConfigMgrFinish = 0x029AC0ECu;
constexpr u32 kConfigMgrStackDtor = 0x029ABA0Cu;
constexpr u32 kConfigMgrCourseTaskEa = 0x101D15F0u;
constexpr u32 kConfigMgrPlayerModeOff = 0x280u;
constexpr s32 kConfigMgrPlayerModeTwo = 2;
constexpr s32 kConfigMgrPlayerModeThree = 3;
constexpr u32 kConfigMgrFrameSize = 0x50u;
constexpr u32 kConfigMgrPairOff = 0x08u;
constexpr u32 kConfigMgrStackObjOff = 0x10u;
constexpr u32 kConfigMgrVtblOff = 0x0Cu;
constexpr u32 kConfigMgrFileOff = 0x10u;
constexpr u32 kConfigMgrNextGotoOff = 0x14u;
constexpr u32 kConfigMgrMemberOff = 0x18u;
constexpr u32 kConfigMgrNested1COff = 0x1Cu;
constexpr u32 kConfigMgrNested20Off = 0x20u;
constexpr u32 kConfigMgrNested24Off = 0x24u;
constexpr u32 kConfigMgrFlagOff = 0x28u;
constexpr u32 kConfigMgrMemberFloatXOff = 0x10u;
constexpr u32 kConfigMgrMemberFloatYOff = 0x14u;

void writeConfigMgrByte_(u32 ea, u8 value)
{
    *reinterpret_cast<u8*>(static_cast<uintptr_t>(ea)) = value;
}

}  // namespace

// Address: 0x029AC114
void* sub_029AC114(void* self, void* pack, void* file, void* next_goto, void* scroll_mgr)
{
    uintptr_t obj = reinterpret_cast<uintptr_t>(self);
    if (obj == 0)
    {
        obj = reinterpret_cast<uintptr_t>(
            decomp::call<void*>(kConfigMgrOperatorNew, kConfigMgrBytes));
        if (obj == 0)
        {
            decomp::set_guest_gpr(3, 0u);
            return nullptr;
        }
    }

    const u32 self_ea = static_cast<u32>(obj);

    decomp::call<void>(kConfigMgrIDisposerCtor, guestPtr(self_ea));
    decomp::be32(self_ea + kConfigMgrFileOff) =
        static_cast<u32>(reinterpret_cast<uintptr_t>(file));
    decomp::be32(self_ea + kConfigMgrVtblOff) = kConfigMgrVtbl;
    decomp::be32(self_ea + kConfigMgrNextGotoOff) =
        static_cast<u32>(reinterpret_cast<uintptr_t>(next_goto));

    const u32 member_ea = decomp::call<u32>(
        kConfigMgrMemberCtor, 0u, next_goto, scroll_mgr);
    decomp::be32(self_ea + kConfigMgrMemberOff) = member_ea;
    decomp::be32(self_ea + kConfigMgrNested24Off) = 0u;
    decomp::be32(self_ea + kConfigMgrNested20Off) = 0u;
    writeConfigMgrByte_(self_ea + kConfigMgrFlagOff, 0);
    decomp::be32(self_ea + kConfigMgrNested1COff) = 0u;

    const u32 frame_sp = decomp::guest_gpr(1) - kConfigMgrFrameSize;
    const f32 member_y = decomp::bef32(member_ea + kConfigMgrMemberFloatYOff);
    const f32 member_x = decomp::bef32(member_ea + kConfigMgrMemberFloatXOff);
    decomp::bef32(frame_sp + kConfigMgrPairOff) = member_x;
    decomp::bef32(frame_sp + kConfigMgrPairOff + 4u) = -member_y;

    decomp::call<void>(
        kConfigMgrStackCtor,
        guestPtr(frame_sp + kConfigMgrStackObjOff),
        pack,
        guestPtr(frame_sp + kConfigMgrPairOff));

    const u32 course_task_ea = decomp::be32(kConfigMgrCourseTaskEa);
    const s32 player_mode =
        static_cast<s32>(decomp::be32(course_task_ea + kConfigMgrPlayerModeOff));

    if (player_mode == kConfigMgrPlayerModeThree)
    {
        decomp::be32(self_ea + kConfigMgrNested1COff) = decomp::call<u32>(
            kConfigMgrCreateMode3,
            0u,
            pack,
            guestPtr(frame_sp + kConfigMgrStackObjOff));
    }
    else
    {
        decomp::be32(self_ea + kConfigMgrNested20Off) = decomp::call<u32>(
            kConfigMgrCreateDefault,
            0u,
            pack,
            guestPtr(frame_sp + kConfigMgrStackObjOff),
            scroll_mgr);

        const s32 mode_again =
            static_cast<s32>(decomp::be32(course_task_ea + kConfigMgrPlayerModeOff));
        if (mode_again == kConfigMgrPlayerModeTwo &&
            decomp::call<s32>(kConfigMgrMode2Check) != 0)
        {
            decomp::be32(self_ea + kConfigMgrNested24Off) = decomp::call<u32>(
                kConfigMgrCreateMode2, 0u, pack, scroll_mgr);
        }
    }

    decomp::call<void>(kConfigMgrFinish, guestPtr(self_ea));
    decomp::call<void>(
        kConfigMgrStackDtor, guestPtr(frame_sp + kConfigMgrStackObjOff), 0u);

    decomp::set_guest_gpr(3, self_ea);
    return guestPtr(self_ea);
}
