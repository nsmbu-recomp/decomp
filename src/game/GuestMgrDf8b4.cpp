#include <game/GuestMgrDf8b4.h>

#include <graphics/TextureRenderer.h>
#include <map_obj/MaskDraw.h>

namespace {

constexpr u32 kCourseInfoInstanceEa = 0x101D18ECu;
constexpr u32 kCourseDataInstanceEa = 0x101DB048u;
constexpr u32 kBgScrollMgrInstanceEa = 0x101E7C54u;
constexpr u32 kResMgrInstanceEa = 0x101E7D94u;
constexpr u32 kAreaOverlapDeltaEa = 0x101376DCu;
constexpr u32 kSafeStringVtableEa = 0x101375F4u;
constexpr u32 kMaskKeyEa = 0x101376E0u;
constexpr u32 kMaskArchivePathEa = 0x101376E8u;

constexpr u32 kCourseDataGetFile = 0x0269A2DCu;
constexpr u32 kFindAreaIdForOverlappingBox = 0x02699D88u;
constexpr u32 kCourseDataGetAreaData = 0x02699D00u;
constexpr u32 kSub_02816AFC = 0x02816AFCu;
constexpr u32 kSub_02816BF4 = 0x02816BF4u;
constexpr u32 kSub_02815854 = 0x02815854u;
constexpr u32 kSub_0281596C = 0x0281596Cu;
constexpr u32 kLoadArchiveRes = 0x029D34A8u;
constexpr u32 kSub_02816B3C = 0x02816B3Cu;
constexpr u32 kMaskDefaultDiameterEa = 0x101376DCu;
constexpr u32 kSub_028161C8 = 0x028161C8u;
constexpr u32 kCircleLightMaskCreate = 0x02815D20u;
constexpr u32 kSub_0281664C = 0x0281664Cu;
constexpr u32 kSub_028164C4 = 0x028164C4u;
constexpr u32 kSub_02816644 = 0x02816644u;
constexpr u32 kOperatorNew = 0x029F1858u;
constexpr u32 kQuadCtor = 0x02814D74u;
constexpr u32 kMaskCtor = 0x028155B0u;
constexpr u32 kHeapAllocBare = 0x029F1594u;
constexpr u32 kTextureDataCtor = 0x02A249A0u;
constexpr u32 kTextureRendererBaseCtor = 0x02500304u;
constexpr u32 kMaskVtableEa = 0x101372F8u;
constexpr u32 kMaskTex0Off = 8u;
constexpr u32 kMaskField4Off = 4u;
constexpr u32 kMaskVtblOff = 0x140u;
constexpr u32 kMaskBind = 0x02815690u;
constexpr u32 kMaskRendererSize = 0x44u;
constexpr u32 kMaskRendererVtblOff = 0x40u;
constexpr u32 kMaskRendererVtblMode0A = 0x101373E8u;
constexpr u32 kMaskRendererVtblMode0B = 0x10137410u;
constexpr u32 kMaskRendererVtblMode1 = 0x10137438u;
constexpr u32 kSub_02815470 = 0x02815470u;
constexpr u32 kSub_02815540 = 0x02815540u;
constexpr u32 kSub_0281554C = 0x0281554Cu;
constexpr u32 kSub_0281555C = 0x0281555Cu;
constexpr u32 kMaskRendererBindValueEa = 0x10137308u;
constexpr u32 kQuadNameEa = 0x10225A7Cu;
constexpr u32 kUserMaskDefaultScaleEa = 0x10137510u;
constexpr u32 kQuadSize = 0x38u;
constexpr u32 kQuadVtableEa = 0x10137398u;
constexpr u32 kQuadVtblOff = 4u;
constexpr u32 kQuadVertsOff = 8u;
constexpr u32 kQuadVertCount = 4u;
constexpr u32 kQuadVertSize = 0xCu;
constexpr u32 kQuadVertCtor = 0x028158CCu;
constexpr u32 kMaskMgrRendererSize = 0x40u;
constexpr u32 kMaskMgrRendererMemberOff = 0x30u;
constexpr u32 kMaskMgrRendererMemberSize = 0xCu;
constexpr u32 kMaskMgrRendererVtblOff = 0x3Cu;
constexpr u32 kMaskMgrRendererVtblEa = 0x10137460u;
constexpr u32 kArrayConstruct = 0x02AFA350u;
constexpr u32 kQuadSetVerts = 0x02814D44u;
constexpr u32 kMaskSize = 0x144u;
constexpr u32 kHeapAlign = 4u;
constexpr u32 kUserMaskMaskOff = 0x60u;
constexpr u32 kUserMaskQuadOff = 0x68u;
constexpr u32 kUserMaskScaleOff = 0x70u;
constexpr u32 kMaskBindMode = 1u;
constexpr u32 kMaskTexFlashlightA = 4u;
constexpr u32 kSub_02814F30 = 0x02814F30u;
constexpr u32 kDeepSeaPosOff = 4u;
constexpr u32 kDeepSeaMaskOff = 0x18u;
constexpr u32 kDeepSeaShapeOff = 0x1Cu;
constexpr u32 kDeepSeaShapeSize = 0x6Cu;
constexpr u32 kDeepSeaShapeVtblOff = 4u;
constexpr u32 kDeepSeaShapeVtblEa = 0x101373C0u;
constexpr u32 kDeepSeaShapePosOff = 8u;
constexpr u32 kDeepSeaShapeMemberSize = 0xCu;
constexpr u32 kDeepSeaShapeZeroAOff = 0x14u;
constexpr u32 kDeepSeaShapeZeroBOff = 0x3Cu;
constexpr u32 kDeepSeaShapeZeroCount = 10u;
constexpr u32 kDeepSeaShapeScaleXOff = 0x64u;
constexpr u32 kDeepSeaShapeScaleYOff = 0x68u;
constexpr u32 kCaveMaskMaskOff = 0x14u;
constexpr u32 kCaveMaskQuadOff = 0x18u;
constexpr u32 kCaveMaskBindMode = 0u;
constexpr u32 kCircleMaskMaskOff = 0x18u;
constexpr u32 kCircleMaskQuadOff = 0x1Cu;
constexpr u32 kCircleMaskTexNameOff = 0x20u;
constexpr u32 kCircleMaskField24Off = 0x24u;
constexpr u32 kSub_02815618 = 0x02815618u;
constexpr u32 kSub_02815814 = 0x02815814u;
constexpr u32 kMaskRenderer0Off = 0u;
constexpr u32 kMaskFlagTexOff = 0xA4u;
constexpr u32 kRendererFlagTexOff = 0x30u;
constexpr u32 kMaskRendererShapeOff = 0x34u;
constexpr u32 kMaskRendererValueOff = 0x38u;
constexpr u32 kMaskRendererClearOff = 0x3Cu;
constexpr u32 kLoadTexture = 0x02500388u;
constexpr u32 kMaskTexSafeStringVtableEa = 0x101372E0u;
constexpr u32 kMaskArchiveKeyEa = 0x10137338u;
constexpr u32 kMaskTexNameTableEa = 0x101DF888u;
constexpr u32 kMaskTexLoadFrameSize = 0x20u;
constexpr u32 kMaskTexResOff = 8u;
constexpr u32 kMaskTexArchiveStrOff = 0xCu;
constexpr u32 kMaskTexNameStrOff = 0x14u;

constexpr u32 kLoadTextureFrameSize = 0x130u;
constexpr u32 kLoadTextureFormatStrOff = 8u;
constexpr u32 kFormatFixedSafeStringCtor = 0x025006CCu;
constexpr u32 kFormatV = 0x02A0F1CCu;
constexpr u32 kBfresFormatEa = 0x100BE560u;
constexpr u32 kFormatFixedSafeStringSize = 0x110u;
constexpr u32 kFormatFixedSafeStringBufOff = 0xCu;
constexpr u32 kFormatFixedSafeStringBufSize = 0x104u;
constexpr u32 kFormatFixedSafeStringLastOff = 0x10Fu;
constexpr u32 kBufferedSafeStringSize = 0xCu;
constexpr u32 kBufferedSafeStringVtblEa = 0x100BE500u;
constexpr u32 kFixedSafeStringVtblEa = 0x100BE518u;
constexpr u32 kFormatFixedSafeStringVtblEa = 0x100BE548u;
constexpr u32 kFormatCtorFrameSize = 0x88u;
constexpr u32 kFormatCtorVaListOff = 0x08u;
constexpr u32 kFormatCtorGprSaveOff = 0x18u;
constexpr u32 kFormatCtorNamedGprCount = 2u;
constexpr u32 kFormatCtorGprSaveCount = 8u;
constexpr u32 kGetFileFromArchiveRes = 0x029D3CF4u;
constexpr u32 kResFileCast = 0x02AB1438u;
constexpr u32 kResFileTextureDicOff = 0x24u;
constexpr u32 kFindResDic = 0x02AB1194u;
constexpr u32 kInitTextureFromResTexture = 0x02A373F8u;
constexpr u32 kInitializeFromSurface = 0x02A2DDF8u;
constexpr u32 kMapTextureCompSel = 0x02A373CCu;
constexpr u32 kTextureCompSelTableEa = 0x101A7F78u;
constexpr u32 kResTextureGx2Off = 4u;
constexpr u32 kResTextureGx2Bytes = 0x9Cu;
constexpr u32 kResTextureImageOff = 0xB0u;
constexpr u32 kResTextureMipOff = 0xB4u;
constexpr u32 kGx2ImagePtrOff = 0x24u;
constexpr u32 kGx2MipPtrOff = 0x2Cu;
constexpr u32 kGx2CompSelOff = 0x84u;
constexpr u32 kTextureCompROff = 0x88u;
constexpr u32 kTextureCompGOff = 0x8Cu;
constexpr u32 kTextureCompBOff = 0x90u;
constexpr u32 kTextureCompAOff = 0x94u;
constexpr u32 kInitTextureFromResTextureFrameSize = 0xA8u;
constexpr u32 kInitTextureFromResTextureGx2Off = 8u;
constexpr u32 kGraphicsInstanceEa = 0x101E8000u;
constexpr u32 kLockDrawContext = 0x02A07A54u;
constexpr u32 kUnlockDrawContext = 0x02A07AF8u;
constexpr u32 kInitTextureFromResFileName = 0x02A374D0u;
constexpr u32 kApplyTextureData = 0x02A25990u;
constexpr u32 kSafeStringCStrSlot = 0x14u;
constexpr u32 kSafeStringVptrOff = 4u;
constexpr u32 kTextureDimOff = 4u;
constexpr u32 kTextureWidthOff = 8u;
constexpr u32 kTextureHeightOff = 0xCu;
constexpr u32 kTextureDepthOff = 0x10u;
constexpr u32 kTextureNumMipsOff = 0x14u;
constexpr u32 kTextureFormatOff = 0x18u;
constexpr u32 kTextureAaOff = 0x1Cu;
constexpr u32 kTextureImagePtrOff = 0x28u;
constexpr u32 kTextureMipPtrOff = 0x30u;
constexpr u32 kTextureTileModeOff = 0x34u;
constexpr u32 kTextureSwizzleOff = 0x38u;
constexpr u32 kSamplerTextureSetOff = 0xE8u;
constexpr u32 kSamplerGx2ImagePtrOff = 0x120u;
constexpr u32 kSamplerGx2MipPtrOff = 0x128u;

constexpr u32 kCourseInfoFileNoOff = 0x12u;
constexpr u32 kScrollMinXOff = 0x18u;
constexpr u32 kScrollMaxYOff = 0x24u;
constexpr u32 kAreaMaskOff = 0x11u;
constexpr u32 kMaskMgrMaskOff = 0x10u;
constexpr u32 kMaskMgrFlagOff = 0x14u;
constexpr u32 kMaskMgrRendererOff = 0x18u;
constexpr u32 kPlayerMaskOff = 0x1Cu;
constexpr u32 kPlayerMask2Off = 0x51Cu;
constexpr u32 kPlayerMaskSize = 0x140u;
constexpr u32 kPlayerNum = 4u;
constexpr u32 kPlayerMaskCircle0Off = 0x1Cu;
constexpr u32 kPlayerMaskCircle1Off = 0x44u;
constexpr u32 kPlayerMaskDeepSeaOff = 0x6Cu;
constexpr u32 kPlayerMaskUserOff = 0x8Cu;
constexpr u32 kPlayerMaskCaveDiameterOff = 0x11Cu;
constexpr u32 kPlayerMaskFloat120Off = 0x120u;
constexpr u32 kPlayerMaskFloat124Off = 0x124u;
constexpr u32 kPlayerMaskFloat128Off = 0x128u;
constexpr u32 kPlayerMaskFloat12COff = 0x12Cu;
constexpr u32 kPlayerMaskFloat130Off = 0x130u;
constexpr u32 kPlayerMaskPlayerNoOff = 0x13Cu;
constexpr u32 kPlayerMaskFlagOff = 0x13Du;

constexpr u32 kFrameSize = 0x28u;
constexpr u32 kOutAreaIdOff = 8u;
constexpr u32 kProbeBoxOff = 0xCu;
constexpr u32 kMaskKeyStrOff = 8u;
constexpr u32 kMaskPathStrOff = 0x10u;

void* guest_ptr(u32 ea)
{
    return reinterpret_cast<void*>(static_cast<uintptr_t>(ea));
}

u8 guest_byte(u32 ea)
{
    return *reinterpret_cast<const u8*>(static_cast<uintptr_t>(ea));
}

void guest_byte(u32 ea, u8 value)
{
    *reinterpret_cast<u8*>(static_cast<uintptr_t>(ea)) = value;
}

void assureSafeString_(u32 str_ea)
{
    const u32 vtbl = decomp::be32(str_ea + kSafeStringVptrOff);
    const u32 fn = decomp::be32(vtbl + kSafeStringCStrSlot);
    decomp::call<void>(fn, guest_ptr(str_ea));
}

bool sameTextureSurface_(u32 lhs_ea, u32 rhs_ea)
{
    return decomp::be32(lhs_ea + kTextureDimOff) == decomp::be32(rhs_ea + kTextureDimOff)
        && decomp::be32(lhs_ea + kTextureWidthOff) == decomp::be32(rhs_ea + kTextureWidthOff)
        && decomp::be32(lhs_ea + kTextureHeightOff) == decomp::be32(rhs_ea + kTextureHeightOff)
        && decomp::be32(lhs_ea + kTextureDepthOff) == decomp::be32(rhs_ea + kTextureDepthOff)
        && decomp::be32(lhs_ea + kTextureNumMipsOff) == decomp::be32(rhs_ea + kTextureNumMipsOff)
        && decomp::be32(lhs_ea + kTextureFormatOff) == decomp::be32(rhs_ea + kTextureFormatOff)
        && decomp::be32(lhs_ea + kTextureSwizzleOff) == decomp::be32(rhs_ea + kTextureSwizzleOff)
        && decomp::be32(lhs_ea + kTextureTileModeOff) == decomp::be32(rhs_ea + kTextureTileModeOff)
        && decomp::be32(lhs_ea + kTextureAaOff) == decomp::be32(rhs_ea + kTextureAaOff);
}

u32 resolveResTexturePtr_(u32 res_texture_ea, u32 off)
{
    const u32 rel = decomp::be32(res_texture_ea + off);
    if (static_cast<s32>(rel) == 0)
        return 0u;
    return res_texture_ea + off + rel;
}

}  // namespace

// Address: 0x02816D14
void sub_02816D14(void* mask_mgr)
{
    const u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(mask_mgr));
    const u32 frame_sp = decomp::guest_gpr(1) - kFrameSize;
    const u32 area_id_ea = frame_sp + kOutAreaIdOff;
    const u32 probe_ea = frame_sp + kProbeBoxOff;

    const u32 course_info_ea = decomp::be32(kCourseInfoInstanceEa);
    const u32 file_no = static_cast<u32>(guest_byte(course_info_ea + kCourseInfoFileNoOff));
    const u32 course_file_ea = decomp::call<u32>(
        kCourseDataGetFile, decomp::be32(kCourseDataInstanceEa), file_no);

    const u32 scroll_mgr_ea = decomp::be32(kBgScrollMgrInstanceEa);
    const f32 scroll_min_x = decomp::bef32(scroll_mgr_ea + kScrollMinXOff);
    const f32 scroll_max_y = decomp::bef32(scroll_mgr_ea + kScrollMaxYOff);
    decomp::bef32(probe_ea + 0u) = scroll_min_x;
    decomp::bef32(probe_ea + 4u) = scroll_max_y;
    decomp::bef32(probe_ea + 8u) = scroll_min_x;
    decomp::bef32(probe_ea + 0xCu) = scroll_max_y;

    guest_byte(area_id_ea, 0xFFu);
    const f32 overlap_delta = decomp::bef32(kAreaOverlapDeltaEa);
    decomp::call<u32>(
        kFindAreaIdForOverlappingBox,
        course_file_ea,
        guest_ptr(area_id_ea),
        guest_ptr(probe_ea),
        overlap_delta);

    const u32 area_ea = decomp::call<u32>(
        kCourseDataGetAreaData,
        course_file_ea,
        static_cast<u32>(guest_byte(area_id_ea)),
        0u);

    decomp::be32(self_ea + kMaskMgrMaskOff) = 0u;
    if (area_ea != 0)
        decomp::be32(self_ea + kMaskMgrMaskOff) = static_cast<u32>(guest_byte(area_ea + kAreaMaskOff));

    guest_byte(self_ea + kMaskMgrFlagOff, 0u);
    decomp::call<void>(kSub_02816AFC, mask_mgr);
    decomp::call<void>(kSub_02816BF4, mask_mgr);
}

// Address: 0x02816AFC
void sub_02816AFC(void* mask_mgr)
{
    const u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(mask_mgr));
    const u32 renderer_ea = decomp::call<u32>(kSub_02815854, 0u);
    decomp::be32(self_ea + kMaskMgrRendererOff) = renderer_ea;
    decomp::call<void>(kSub_0281596C, renderer_ea, 0xFFFFFFFFu, 0x12u);
}

// Address: 0x02816BF4
void sub_02816BF4(void* mask_mgr)
{
    const u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(mask_mgr));
    const u32 frame_sp = decomp::guest_gpr(1) - kFrameSize;
    const u32 key_ea = frame_sp + kMaskKeyStrOff;
    const u32 path_ea = frame_sp + kMaskPathStrOff;

    decomp::be32(key_ea) = kMaskKeyEa;
    decomp::be32(key_ea + 4u) = kSafeStringVtableEa;
    decomp::be32(path_ea) = kMaskArchivePathEa;
    decomp::be32(path_ea + 4u) = kSafeStringVtableEa;

    decomp::call<void>(
        kLoadArchiveRes,
        decomp::be32(kResMgrInstanceEa),
        guest_ptr(key_ea),
        guest_ptr(path_ea),
        0u,
        1u);

    for (u32 player_no = 0; player_no < kPlayerNum; player_no++)
    {
        const u32 mask_slot = player_no < kPlayerNum ? player_no : 0u;
        decomp::call<void>(
            kSub_02816B3C,
            self_ea + kPlayerMaskOff + mask_slot * kPlayerMaskSize,
            player_no,
            0u);

        const u32 mask2_slot = player_no < kPlayerNum ? player_no : 0u;
        decomp::call<void>(
            kSub_02816B3C,
            self_ea + kPlayerMask2Off + mask2_slot * kPlayerMaskSize,
            player_no,
            1u);
    }
}

// Address: 0x02816B3C
void sub_02816B3C(void* player_mask, u32 player_no, u32 flag)
{
    const u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(player_mask));
    const f32 default_diameter = decomp::bef32(kMaskDefaultDiameterEa);

    guest_byte(self_ea + kPlayerMaskPlayerNoOff, static_cast<u8>(player_no));
    decomp::bef32(self_ea + kPlayerMaskCaveDiameterOff) = default_diameter;
    decomp::bef32(self_ea + kPlayerMaskFloat120Off) = default_diameter;
    decomp::bef32(self_ea + kPlayerMaskFloat130Off) = default_diameter;
    decomp::bef32(self_ea + kPlayerMaskFloat124Off) = default_diameter;
    decomp::bef32(self_ea + kPlayerMaskFloat12COff) = default_diameter;
    decomp::bef32(self_ea + kPlayerMaskFloat128Off) = default_diameter;
    guest_byte(self_ea + kPlayerMaskFlagOff, static_cast<u8>(flag));

    if ((player_no & 0xFFu) >= kPlayerNum)
        return;

    decomp::call<void>(kSub_028161C8, guest_ptr(self_ea + kPlayerMaskUserOff), 0u, 8u);
    decomp::call<void>(kCircleLightMaskCreate, guest_ptr(self_ea + kPlayerMaskCircle0Off), 0u, 2u);
    decomp::call<void>(kCircleLightMaskCreate, guest_ptr(self_ea + kPlayerMaskCircle1Off), 0u, 2u);
    decomp::call<void>(kSub_0281664C, guest_ptr(self_ea + kPlayerMaskDeepSeaOff), 0u, 3u);
    decomp::call<void>(kSub_028164C4, player_mask, 0u, 0u);
    decomp::call<void>(
        kSub_02816644,
        player_mask,
        static_cast<u32>(guest_byte(self_ea + kPlayerMaskFlagOff)));
}

// Address: 0x028161C8
bool sub_028161C8(void* user_mask, u32 heap, u32 tex_name)
{
    const u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(user_mask));
    (void)tex_name;

    u32 quad_ea = decomp::call<u32>(kOperatorNew, kQuadSize, heap, kHeapAlign);
    if (quad_ea != 0)
        quad_ea = decomp::call<u32>(kQuadCtor, guest_ptr(quad_ea), guest_ptr(kQuadNameEa));
    decomp::be32(self_ea + kUserMaskQuadOff) = quad_ea;

    u32 mask_ea = decomp::call<u32>(kOperatorNew, kMaskSize, heap, kHeapAlign);
    if (mask_ea != 0)
        mask_ea = decomp::call<u32>(kMaskCtor, guest_ptr(mask_ea));
    decomp::be32(self_ea + kUserMaskMaskOff) = mask_ea;
    decomp::call<void>(
        kMaskBind,
        guest_ptr(mask_ea),
        guest_ptr(decomp::be32(self_ea + kUserMaskQuadOff)),
        kMaskBindMode,
        kMaskTexFlashlightA);

    decomp::bef32(self_ea + kUserMaskScaleOff) = decomp::bef32(kUserMaskDefaultScaleEa);
    return true;
}

// Address: 0x0281664C
bool sub_0281664C(void* deep_sea_mask, u32 heap, u32 tex_name)
{
    const u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(deep_sea_mask));
    (void)heap;

    const f32 default_scale = decomp::bef32(kUserMaskDefaultScaleEa);
    const u32 shape_ea = decomp::call<u32>(
        kSub_02814F30,
        0u,
        guest_ptr(self_ea + kDeepSeaPosOff),
        default_scale,
        default_scale);
    decomp::be32(self_ea + kDeepSeaShapeOff) = shape_ea;

    const u32 mask_ea = decomp::call<u32>(kMaskCtor, 0u);
    decomp::be32(self_ea + kDeepSeaMaskOff) = mask_ea;
    decomp::call<void>(
        kMaskBind,
        guest_ptr(mask_ea),
        guest_ptr(decomp::be32(self_ea + kDeepSeaShapeOff)),
        kMaskBindMode,
        tex_name);
    return true;
}

// Address: 0x028164C4
bool sub_028164C4(void* cave_mask, u32 heap, u32 tex_name)
{
    const u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(cave_mask));

    u32 quad_ea = decomp::call<u32>(kOperatorNew, kQuadSize, heap, kHeapAlign);
    if (quad_ea != 0)
        quad_ea = decomp::call<u32>(kQuadCtor, guest_ptr(quad_ea), guest_ptr(kQuadNameEa));
    decomp::be32(self_ea + kCaveMaskQuadOff) = quad_ea;

    u32 mask_ea = decomp::call<u32>(kOperatorNew, kMaskSize, heap, kHeapAlign);
    if (mask_ea != 0)
        mask_ea = decomp::call<u32>(kMaskCtor, guest_ptr(mask_ea));
    decomp::be32(self_ea + kCaveMaskMaskOff) = mask_ea;
    decomp::call<void>(
        kMaskBind,
        guest_ptr(mask_ea),
        guest_ptr(decomp::be32(self_ea + kCaveMaskQuadOff)),
        kCaveMaskBindMode,
        tex_name);
    return true;
}

// Address: 0x02815D20
bool CircleLightMask::create(sead::Heap* heap, Mask::TexName tex_name)
{
    const u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(this));
    const u32 heap_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(heap));
    const u32 tex_name_u = static_cast<u32>(tex_name);

    u32 quad_ea = decomp::call<u32>(kOperatorNew, kQuadSize, heap_ea, kHeapAlign);
    if (quad_ea != 0)
        quad_ea = decomp::call<u32>(kQuadCtor, guest_ptr(quad_ea), guest_ptr(kQuadNameEa));
    decomp::be32(self_ea + kCircleMaskQuadOff) = quad_ea;

    u32 mask_ea = decomp::call<u32>(kOperatorNew, kMaskSize, heap_ea, kHeapAlign);
    if (mask_ea != 0)
        mask_ea = decomp::call<u32>(kMaskCtor, guest_ptr(mask_ea));
    decomp::be32(self_ea + kCircleMaskMaskOff) = mask_ea;
    decomp::call<void>(
        kMaskBind,
        guest_ptr(mask_ea),
        guest_ptr(decomp::be32(self_ea + kCircleMaskQuadOff)),
        kMaskBindMode,
        tex_name_u);

    decomp::be32(self_ea + kCircleMaskTexNameOff) = tex_name_u;
    decomp::be32(self_ea + kCircleMaskField24Off) = 0u;
    return true;
}

// Address: 0x02814D44
void sub_02814D44(void* quad, void* verts)
{
    const u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(quad));
    const u32 src_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(verts));

    for (u32 i = 0; i < kQuadVertCount; i++)
    {
        const u32 dst = self_ea + kQuadVertsOff + i * kQuadVertSize;
        const u32 src = src_ea + i * kQuadVertSize;
        decomp::bef32(dst) = decomp::bef32(src);
        decomp::bef32(dst + 4u) = decomp::bef32(src + 4u);
        decomp::bef32(dst + 8u) = decomp::bef32(src + 8u);
    }
}

// Address: 0x02814D74
void* sub_02814D74(void* quad, void* name)
{
    u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(quad));
    if (self_ea == 0u)
    {
        self_ea = decomp::call<u32>(kHeapAllocBare, kQuadSize);
        if (self_ea == 0u)
            return nullptr;
    }

    decomp::be32(self_ea + kQuadVtblOff) = kQuadVtableEa;
    decomp::call<void>(
        kArrayConstruct,
        guest_ptr(self_ea + kQuadVertsOff),
        kQuadVertCount,
        kQuadVertSize,
        guest_ptr(kQuadVertCtor));
    if (name != nullptr)
        decomp::call<void>(kQuadSetVerts, guest_ptr(self_ea), name);
    return guest_ptr(self_ea);
}

// Address: 0x028158CC
void* sub_028158CC(void* vert)
{
    u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(vert));
    if (self_ea == 0u)
        self_ea = decomp::call<u32>(kHeapAllocBare, kQuadVertSize);
    return guest_ptr(self_ea);
}

// Address: 0x02815854
void* sub_02815854(void* renderer)
{
    u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(renderer));
    if (self_ea == 0u)
    {
        self_ea = decomp::call<u32>(kHeapAllocBare, kMaskMgrRendererSize);
        if (self_ea == 0u)
            return nullptr;
    }

    decomp::call<void>(kTextureRendererBaseCtor, guest_ptr(self_ea));
    decomp::be32(self_ea + kMaskMgrRendererVtblOff) = kMaskMgrRendererVtblEa;
    if (self_ea + kMaskMgrRendererMemberOff == 0u)
        decomp::call<u32>(kHeapAllocBare, kMaskMgrRendererMemberSize);
    return guest_ptr(self_ea);
}

// Address: 0x02814F30
void* sub_02814F30(void* shape, void* pos, f32 scale_x, f32 scale_y)
{
    u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(shape));
    if (self_ea == 0u)
    {
        self_ea = decomp::call<u32>(kHeapAllocBare, kDeepSeaShapeSize);
        if (self_ea == 0u)
            return nullptr;
    }

    decomp::be32(self_ea + kDeepSeaShapeVtblOff) = kDeepSeaShapeVtblEa;
    if (self_ea + kDeepSeaShapePosOff == 0u)
        decomp::call<u32>(kHeapAllocBare, kDeepSeaShapeMemberSize);

    const u32 pos_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(pos));
    decomp::bef32(self_ea + kDeepSeaShapePosOff) = decomp::bef32(pos_ea);
    decomp::bef32(self_ea + kDeepSeaShapePosOff + 4u) = decomp::bef32(pos_ea + 4u);
    decomp::bef32(self_ea + kDeepSeaShapePosOff + 8u) = decomp::bef32(pos_ea + 8u);

    const f32 zero = decomp::bef32(kMaskRendererBindValueEa);
    decomp::bef32(self_ea + kDeepSeaShapeScaleYOff) = scale_y;
    for (u32 i = 0; i < kDeepSeaShapeZeroCount; i++)
    {
        decomp::bef32(self_ea + kDeepSeaShapeZeroBOff + i * 4u) = zero;
        decomp::bef32(self_ea + kDeepSeaShapeZeroAOff + i * 4u) = zero;
    }
    decomp::bef32(self_ea + kDeepSeaShapeScaleXOff) = scale_x;
    return guest_ptr(self_ea);
}

// Address: 0x025006CC
void* sub_025006CC(void* string, const void* format)
{
    u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(string));
    if (self_ea == 0u)
    {
        self_ea = decomp::call<u32>(kHeapAllocBare, kFormatFixedSafeStringSize);
        if (self_ea == 0u)
            return nullptr;
    }

    u32 buffered_ea = self_ea;
    if (buffered_ea == 0u)
        buffered_ea = decomp::call<u32>(kHeapAllocBare, kBufferedSafeStringSize);
    if (buffered_ea != 0u)
    {
        decomp::be32(buffered_ea) = self_ea + kFormatFixedSafeStringBufOff;
        decomp::be32(buffered_ea + 4u) = kBufferedSafeStringVtblEa;
        decomp::be32(buffered_ea + 8u) = kFormatFixedSafeStringBufSize;
        guest_byte(self_ea + kFormatFixedSafeStringLastOff, 0u);
    }

    decomp::be32(self_ea + 4u) = kFixedSafeStringVtblEa;
    guest_byte(decomp::be32(self_ea), 0u);
    decomp::be32(self_ea + 4u) = kFormatFixedSafeStringVtblEa;

    const u32 incoming_sp = decomp::guest_gpr(1);
    const u32 frame_sp = incoming_sp - kFormatCtorFrameSize;
    const u32 save_ea = frame_sp + kFormatCtorGprSaveOff;
    decomp::be32(save_ea) = static_cast<u32>(reinterpret_cast<uintptr_t>(string));
    decomp::be32(save_ea + 4u) =
        static_cast<u32>(reinterpret_cast<uintptr_t>(format));
    for (u32 index = kFormatCtorNamedGprCount; index < kFormatCtorGprSaveCount; ++index)
        decomp::be32(save_ea + index * 4u) = decomp::guest_gpr(3 + static_cast<int>(index));

    const u32 va_ea = frame_sp + kFormatCtorVaListOff;
    guest_byte(va_ea, static_cast<u8>(kFormatCtorNamedGprCount));
    guest_byte(va_ea + 1u, 0u);
    decomp::be32(va_ea + 4u) = incoming_sp;
    decomp::be32(va_ea + 8u) = save_ea;

    decomp::call<void>(
        kFormatV,
        guest_ptr(self_ea),
        const_cast<void*>(format),
        guest_ptr(va_ea));
    return guest_ptr(self_ea);
}

// Address: 0x02A373CC
u32 sub_02A373CC(u32 comp_sel)
{
    if (comp_sel <= 3u)
        return static_cast<u32>(guest_byte(kTextureCompSelTableEa + comp_sel));
    if (comp_sel == 5u)
        return 5u;
    return 4u;
}

// Address: 0x02A373F8
void sub_02A373F8(void* texture, void* res_texture)
{
    const u32 texture_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(texture));
    const u32 res_texture_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(res_texture));
    const u32 frame_sp = decomp::guest_gpr(1) - kInitTextureFromResTextureFrameSize;
    const u32 gx2_ea = frame_sp + kInitTextureFromResTextureGx2Off;

    for (u32 off = 0u; off < kResTextureGx2Bytes; off += 4u)
        decomp::be32(gx2_ea + off) = decomp::be32(res_texture_ea + kResTextureGx2Off + off);

    decomp::be32(gx2_ea + kGx2ImagePtrOff) = resolveResTexturePtr_(res_texture_ea, kResTextureImageOff);
    decomp::be32(gx2_ea + kGx2MipPtrOff) = resolveResTexturePtr_(res_texture_ea, kResTextureMipOff);

    decomp::call<void>(kInitializeFromSurface, texture, guest_ptr(gx2_ea));

    const u32 comp_sel = decomp::be32(gx2_ea + kGx2CompSelOff);
    const u32 comp_r = decomp::call<u32>(kMapTextureCompSel, comp_sel >> 24);
    const u32 comp_g = decomp::call<u32>(kMapTextureCompSel, (comp_sel >> 16) & 0xFFu);
    const u32 comp_b = decomp::call<u32>(kMapTextureCompSel, (comp_sel >> 8) & 0xFFu);
    const u32 comp_a = decomp::call<u32>(kMapTextureCompSel, comp_sel & 0xFFu);
    decomp::be32(texture_ea + kTextureCompROff) = comp_r;
    decomp::be32(texture_ea + kTextureCompGOff) = comp_g;
    decomp::be32(texture_ea + kTextureCompBOff) = comp_b;
    decomp::be32(texture_ea + kTextureCompAOff) = comp_a;
}

// Address: 0x02A374D0
void sub_02A374D0(void* texture, void* res_file, const void* name)
{
    const u32 file_ea = decomp::call<u32>(kResFileCast, res_file);
    const u32 dic_off_ea = file_ea + kResFileTextureDicOff;
    const s32 dic_rel = static_cast<s32>(decomp::be32(dic_off_ea));
    u32 dic_ea = 0u;
    if (dic_rel != 0)
        dic_ea = dic_off_ea + static_cast<u32>(dic_rel);

    const u32 res_texture_ea = decomp::call<u32>(kFindResDic, guest_ptr(dic_ea), name);
    decomp::call<void>(kInitTextureFromResTexture, texture, guest_ptr(res_texture_ea));
}

// Address: 0x028155B0
void* sub_028155B0(void* mask)
{
    u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(mask));
    if (self_ea == 0u)
    {
        self_ea = decomp::call<u32>(kHeapAllocBare, kMaskSize);
        if (self_ea == 0u)
            return nullptr;
    }

    decomp::be32(self_ea + kMaskRenderer0Off) = 0u;
    decomp::be32(self_ea + kMaskField4Off) = 0u;
    decomp::be32(self_ea + kMaskVtblOff) = kMaskVtableEa;
    decomp::call<void>(kTextureDataCtor, guest_ptr(self_ea + kMaskTex0Off));
    decomp::call<void>(kTextureDataCtor, guest_ptr(self_ea + kMaskFlagTexOff));
    return guest_ptr(self_ea);
}

// Address: 0x02815618
void* sub_02815618(u32 flag, void* texture)
{
    const u32 texture_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(texture));
    const u32 frame_sp = decomp::guest_gpr(1) - kMaskTexLoadFrameSize;
    const u32 res_ea = frame_sp + kMaskTexResOff;
    const u32 archive_ea = frame_sp + kMaskTexArchiveStrOff;
    const u32 name_ea = frame_sp + kMaskTexNameStrOff;

    decomp::be32(res_ea) = 0u;
    decomp::be32(archive_ea) = kMaskArchiveKeyEa;
    decomp::be32(archive_ea + 4u) = kMaskTexSafeStringVtableEa;
    decomp::be32(name_ea) = decomp::be32(kMaskTexNameTableEa + flag * 4u);
    decomp::be32(name_ea + 4u) = kMaskTexSafeStringVtableEa;

    decomp::call<void>(
        kLoadTexture,
        guest_ptr(archive_ea),
        guest_ptr(name_ea),
        texture,
        guest_ptr(res_ea),
        0u);
    return guest_ptr(texture_ea);
}

// Address: 0x02815690
bool sub_02815690(void* mask, void* shape, u32 mode, u32 flag)
{
    const u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(mask));
    decomp::call<void>(kSub_02815618, flag, guest_ptr(self_ea + kMaskTex0Off));

    if (mode == 0u)
    {
        u32 renderer_ea = decomp::call<u32>(kHeapAllocBare, kMaskRendererSize);
        if (renderer_ea != 0u)
        {
            decomp::call<void>(kTextureRendererBaseCtor, guest_ptr(renderer_ea));
            decomp::be32(renderer_ea + kMaskRendererVtblOff) = kMaskRendererVtblMode0A;
        }
        decomp::be32(self_ea + kMaskRenderer0Off) = renderer_ea;
        decomp::call<void>(
            kSub_02815540,
            guest_ptr(renderer_ea),
            shape,
            guest_ptr(self_ea + kMaskTex0Off));

        renderer_ea = decomp::call<u32>(kHeapAllocBare, kMaskRendererSize);
        if (renderer_ea != 0u)
        {
            decomp::call<void>(kTextureRendererBaseCtor, guest_ptr(renderer_ea));
            decomp::be32(renderer_ea + kMaskRendererVtblOff) = kMaskRendererVtblMode0B;
        }
        decomp::be32(self_ea + kMaskField4Off) = renderer_ea;
        decomp::call<void>(
            kSub_0281554C,
            guest_ptr(renderer_ea),
            shape,
            guest_ptr(self_ea + kMaskTex0Off));
        return true;
    }

    if (mode == 1u)
    {
        const u32 renderer_ea = decomp::call<u32>(kHeapAllocBare, kMaskRendererSize);
        if (renderer_ea != 0u)
        {
            decomp::call<void>(kTextureRendererBaseCtor, guest_ptr(renderer_ea));
            decomp::be32(renderer_ea + kMaskRendererVtblOff) = kMaskRendererVtblMode1;
        }
        decomp::be32(self_ea + kMaskRenderer0Off) = renderer_ea;
        decomp::call<void>(
            kSub_0281555C,
            guest_ptr(renderer_ea),
            shape,
            guest_ptr(self_ea + kMaskTex0Off));
    }

    return true;
}

// Address: 0x02815470
bool sub_02815470(void* renderer, void* shape, void* texture, f32 value)
{
    const u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(renderer));
    decomp::be32(self_ea + kMaskRendererShapeOff) =
        static_cast<u32>(reinterpret_cast<uintptr_t>(shape));
    decomp::bef32(self_ea + kMaskRendererValueOff) = value;
    guest_byte(self_ea + kMaskRendererClearOff, 0u);
    decomp::be32(self_ea + kRendererFlagTexOff) =
        static_cast<u32>(reinterpret_cast<uintptr_t>(texture));
    return true;
}

// Address: 0x0281555C
bool sub_0281555C(void* renderer, void* shape, void* texture)
{
    const u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(renderer));
    const f32 value = decomp::bef32(kMaskRendererBindValueEa);
    if (!decomp::call<bool>(kSub_02815470, renderer, shape, texture, value))
        return false;
    guest_byte(self_ea + kMaskRendererClearOff, 1u);
    return true;
}

// Address: 0x02815814
void sub_02815814(void* mask, u32 flag)
{
    const u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(mask));
    decomp::call<void>(kSub_02815618, flag, guest_ptr(self_ea + kMaskFlagTexOff));
    const u32 renderer_ea = decomp::be32(self_ea + kMaskRenderer0Off);
    decomp::be32(renderer_ea + kRendererFlagTexOff) = self_ea + kMaskFlagTexOff;
}

// Address: 0x02816644
void sub_02816644(void* player_mask, u32 flag)
{
    const u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(player_mask));
    decomp::call<void>(
        kSub_02815814,
        guest_ptr(decomp::be32(self_ea + kCaveMaskMaskOff)),
        flag);
}

// Address: 0x02500388
void TextureRenderer::loadTexture(
    const sead::SafeString& archive_name,
    const sead::SafeString& texture_name,
    agl::TextureData* texture,
    nw::g3d::res::ResFile*& res,
    agl::TextureSampler* sampler)
{
    const u32 archive_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(&archive_name));
    const u32 name_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(&texture_name));
    const u32 texture_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(texture));
    const u32 res_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(&res));
    const u32 sampler_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(sampler));
    const u32 frame_sp = decomp::guest_gpr(1) - kLoadTextureFrameSize;
    const u32 format_ea = frame_sp + kLoadTextureFormatStrOff;

    assureSafeString_(archive_ea);
    decomp::call<void>(
        kFormatFixedSafeStringCtor,
        guest_ptr(format_ea),
        guest_ptr(kBfresFormatEa),
        guest_ptr(decomp::be32(archive_ea)));

    const u32 file_ea = decomp::call<u32>(
        kGetFileFromArchiveRes,
        guest_ptr(decomp::be32(kResMgrInstanceEa)),
        guest_ptr(archive_ea),
        guest_ptr(format_ea),
        0u);
    decomp::be32(res_ea) = decomp::call<u32>(kResFileCast, guest_ptr(file_ea));

    decomp::call<void>(kLockDrawContext, guest_ptr(decomp::be32(kGraphicsInstanceEa)));
    assureSafeString_(name_ea);
    decomp::call<void>(
        kInitTextureFromResFileName,
        texture,
        guest_ptr(file_ea),
        guest_ptr(decomp::be32(name_ea)));
    decomp::call<void>(kUnlockDrawContext, guest_ptr(decomp::be32(kGraphicsInstanceEa)));

    if (sampler_ea == 0u)
        return;

    if (guest_byte(sampler_ea + kSamplerTextureSetOff) != 0u
        && sameTextureSurface_(sampler_ea, texture_ea))
    {
        const u32 image_ptr = decomp::be32(texture_ea + kTextureImagePtrOff);
        const u32 mip_ptr = decomp::be32(texture_ea + kTextureMipPtrOff);
        decomp::be32(sampler_ea + kTextureImagePtrOff) = image_ptr;
        decomp::be32(sampler_ea + kSamplerGx2MipPtrOff) = mip_ptr;
        decomp::be32(sampler_ea + kSamplerGx2ImagePtrOff) = image_ptr;
        decomp::be32(sampler_ea + kTextureMipPtrOff) = mip_ptr;
        return;
    }

    decomp::call<void>(kApplyTextureData, sampler, texture);
}
