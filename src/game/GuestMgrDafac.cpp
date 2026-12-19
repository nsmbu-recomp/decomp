#include <game/GuestMgrDafac.h>

namespace {

constexpr u32 kResMgrInstanceEa = 0x101E7D94u;
constexpr u32 kModelResourceMgrInstanceEa = 0x101D2D50u;

constexpr u32 kSafeStringVtableEa = 0x100E5008u;
constexpr u32 kRailKeyEa = 0x100E5000u;
constexpr u32 kChikuwaKeyEa = 0x100E5098u;
constexpr u32 kRailArchivePathEa = 0x100E50ACu;
constexpr u32 kChikuwaArchivePathEa = 0x100E50BCu;

constexpr u32 kLoadArchiveRes = 0x029D34A8u;
constexpr u32 kLoadResFile = 0x024F6140u;
constexpr u32 kGetResource = 0x024F60ECu;
constexpr u32 kSub_0268BEE8 = 0x0268BEE8u;
constexpr u32 kSub_0268C8E4 = 0x0268C8E4u;

constexpr u32 kCourseInfoInstanceEa = 0x101D18ECu;
constexpr u32 kCourseDataInstanceEa = 0x101DB048u;
constexpr u32 kCourseDataGetFile = 0x0269A2DCu;
constexpr u32 kCourseDataFileGetBg2Data = 0x02699BA8u;
constexpr u32 kScrollDataCountOff = 0x84u;
constexpr u32 kScrollDataBlockOff = 0x0Cu;
constexpr u32 kScrollDataStride = 0x1Cu;
constexpr u32 kScrollDataIdOff = 0x10u;
constexpr u32 kRegisterStaticDtor = 0x02AFA52Cu;
constexpr u32 kFormatV = 0x02A0F1CCu;
constexpr u32 kVsnprintf = 0x02AFB954u;
constexpr u32 kSaveVsnprintfGpRs = 0x02AFF5F4u;
constexpr u32 kRestoreVsnprintfGpRs = 0x02AFF64Cu;
constexpr u32 kVsnprintfFormat = 0x02AFB3C8u;
constexpr u32 kVsnprintfPutc = 0x02AFB928u;
constexpr u32 kSaveFormatGpRs = 0x02AFF5E0u;
constexpr u32 kRestoreFormatGpRs = 0x02AFF638u;
constexpr u32 kVaArg = 0x02AFF0A8u;
constexpr u32 kFormatSigned64 = 0x02AFA784u;
constexpr u32 kFormatUnsigned64 = 0x02AFA7ACu;
constexpr u32 kFormatDecimal = 0x02AFB2C4u;
constexpr u32 kFormatRadix = 0x02AFB364u;
constexpr u32 kFormatString = 0x02AFB000u;
constexpr u32 kFormatDecimalConvert = 0x02AFAF98u;
constexpr u32 kFormatDecimalFrameSize = 0x18u;
constexpr u32 kFormatDecimalBufOff = 0x17u;
constexpr u32 kFormatStateHashOff = 0x13u;
constexpr u32 kFormatFloat = 0x02AFABA8u;
constexpr u32 kNullFormatEa = 0x101C1560u;
constexpr u32 kFloatFallbackEa = 0x101C1577u;
constexpr u32 kVsnprintfFormatFrameSize = 0x48u;
constexpr u32 kFormatStateOff = 0x08u;
constexpr u32 kFormatWidthOff = 0x08u;
constexpr u32 kFormatPrecisionOff = 0x0Cu;
constexpr u32 kFormatDestOff = 0x10u;
constexpr u32 kFormatPutcOff = 0x14u;
constexpr u32 kFormatFlagZeroOff = 0x18u;
constexpr u32 kFormatFlagMinusOff = 0x19u;
constexpr u32 kFormatFlagSignOff = 0x1Au;
constexpr u32 kFormatFlagHashOff = 0x1Bu;
constexpr u32 kFormatFlagStringOff = 0x1Cu;
constexpr u32 kFormatFlagCharOff = 0x1Du;
constexpr u32 kFormatFlagLongOff = 0x1Eu;
constexpr u32 kFormatFlagLongLongOff = 0x1Fu;
constexpr u32 kFormatFlagShortOff = 0x22u;
constexpr u32 kFormatFlagCharLenOff = 0x23u;
constexpr u32 kFormatConvOff = 0x25u;
constexpr u32 kFormatCharBufOff = 0x28u;
constexpr u32 kFormatWideCharOff = 0x2Au;
constexpr u32 kFormatFlagBytes = 0x0Eu;
constexpr s32 kFormatPrecisionNone = -32000;
constexpr u32 kVaArgWord = 1u;
constexpr u32 kVaArgLongLong = 2u;
constexpr u32 kVaArgDouble = 3u;
constexpr u32 kVaArgFprOff = 1u;
constexpr u32 kVaArgOverflowOff = 4u;
constexpr u32 kVaArgSaveOff = 8u;
constexpr u32 kVaArgFprSaveOff = 0x20u;
constexpr u32 kVaArgRegLimit = 8u;
constexpr u32 kVsnprintfFrameSize = 0x18u;
constexpr u32 kVsnprintfStateOff = 0x08u;
constexpr u32 kFormatFrameSize = 0x78u;
constexpr u32 kCallScratchSize = 0x40u;
constexpr u32 kVaListOff = 0x08u;
constexpr u32 kGprSaveOff = 0x18u;
constexpr u32 kNamedGprCount = 2u;
constexpr u32 kGprSaveCount = 8u;

constexpr u32 kNameKumonakaEa = 0x100E512Cu;
constexpr u32 kNameKumonakaTateEa = 0x100E5110u;
constexpr u32 kNameKumoUeEa = 0x100E50E8u;
constexpr u32 kNameTikaEa = 0x100E50F0u;
constexpr u32 kNameTorideEa = 0x100E50F8u;
constexpr u32 kNameKumonakaArashiEa = 0x100E5100u;
constexpr u32 kNamePicture2Ea = 0x100E5120u;

constexpr u32 kStaticKumonakaEa = 0x1021E5C4u;
constexpr u32 kStaticKumonakaTateEa = 0x1021E5CCu;
constexpr u32 kStaticKumoUeEa = 0x1021E5D4u;
constexpr u32 kStaticTikaEa = 0x1021E5DCu;
constexpr u32 kStaticTorideEa = 0x1021E5E4u;
constexpr u32 kStaticKumonakaArashiEa = 0x1021E5ECu;
constexpr u32 kStaticPicture2Ea = 0x1021E5F4u;

constexpr u32 kGuardKumonakaEa = 0x1021E854u;
constexpr u32 kGuardKumonakaTateEa = 0x1021E858u;
constexpr u32 kGuardKumoUeEa = 0x1021E85Cu;
constexpr u32 kGuardTikaEa = 0x1021E860u;
constexpr u32 kGuardTorideEa = 0x1021E864u;
constexpr u32 kGuardKumonakaArashiEa = 0x1021E868u;
constexpr u32 kGuardPicture2Ea = 0x1021E86Cu;

constexpr u32 kDtorKumonakaEa = 0x101DAEC8u;
constexpr u32 kDtorKumonakaTateEa = 0x101DAED4u;
constexpr u32 kDtorKumoUeEa = 0x101DAEE0u;
constexpr u32 kDtorTikaEa = 0x101DAEECu;
constexpr u32 kDtorTorideEa = 0x101DAEF8u;
constexpr u32 kDtorKumonakaArashiEa = 0x101DAF04u;
constexpr u32 kDtorPicture2Ea = 0x101DAF10u;

constexpr u32 kCloudNameTableEa = 0x101DABACu;
constexpr u32 kOtherNameTableEa = 0x101DAB9Cu;
constexpr u32 kCloudNameCount = 3u;
constexpr u32 kOtherNameCount = 4u;

constexpr u32 kFrameSize = 0x40u;
constexpr u32 kBee8FrameSize = 0x30u;
constexpr u32 kReadyFlagOff = 0x30u;
constexpr u32 kChikuwaResOff = 0x34u;
constexpr u32 kRailResOff = 0x38u;
constexpr u32 kDistantViewModeOff = 0x3Cu;
constexpr u32 kCourseInfoFileNoOff = 0x12u;
constexpr u32 kDistantViewNameOff = 8u;
constexpr u32 kSafeStringCstrOff = 0u;
constexpr u32 kSafeStringVtableOff = 4u;
constexpr u32 kSafeStringAssureSlotOff = 0x14u;
constexpr u32 kStackSafeStringOff = 8u;
constexpr u32 kSafeStringMaxLength = 0x40000u;
constexpr u32 kDistantViewCloud = 1u;
constexpr u32 kDistantViewOther = 2u;
constexpr u32 kDistantViewNone = 0u;

constexpr u32 kBgScrollMgrInstanceEa = 0x101E7C54u;
constexpr u32 kBgInstanceEa = 0x101DAB94u;
constexpr u32 kBgUnitTableMgrInstanceEa = 0x101DAFC0u;
constexpr u32 kUnitTableEa = 0x101DABB8u;
constexpr u32 kFloatToIntBiasEa = 0x100E5138u;

constexpr u32 kGetBoundUnitArchive = 0x0268E944u;
constexpr u32 kBgGetUnit = 0x02685078u;
constexpr u32 kArrayNew = 0x02AFA350u;
constexpr u32 kSlotCtor = 0x0268DD30u;
constexpr u32 kSlotReset = 0x0268C88Cu;
constexpr u32 kSlotFill = 0x0268C298u;

constexpr u32 kScrollMinXOff = 0x18u;
constexpr u32 kScrollMinYOff = 0x1Cu;
constexpr u32 kScrollMaxXOff = 0x20u;
constexpr u32 kScrollMaxYOff = 0x24u;
constexpr u32 kSlotArrayOff = 0x28u;
constexpr u32 kSlotCountOff = 0x2Cu;
constexpr u32 kSlotSize = 0x38u;
constexpr u32 kOperatorNew = 0x029F1594u;
constexpr u32 kVec3Bytes = 0xCu;
constexpr u32 kUnitTableStride = 0x1Cu;
constexpr u32 kTileShift = 4u;
constexpr u32 kTileMask = 0xFu;
constexpr u32 kLayerCount = 3u;
constexpr u32 kEmptyUnit = 0xFFFFu;
constexpr u32 kEmptySlot = 0xFFFFu;
constexpr u32 kFloatToIntHighBit = 0x80000000u;

constexpr u32 kChallengeResCacheMgrInstanceEa = 0x101E7D54u;
constexpr u32 kIsEnableCacheHeap = 0x029C6810u;
constexpr u32 kCacheHeapEnableOff = 0xD0u;
constexpr u32 kGetCacheHeap = 0x029C67F0u;
constexpr u32 kCacheHeapOff = 0xCCu;
constexpr u32 kResHolderTreeOff = 0x14u;
constexpr u32 kSZSDecompressorOff = 0x4428u;
constexpr u32 kTreeFind = 0x024F7944u;
constexpr u32 kTreeInsert = 0x024F7A40u;
constexpr u32 kLoadArchiveResImplDecomp = 0x029D2634u;
constexpr u32 kLoadArchiveResImpl = 0x029D280Cu;
constexpr u32 kHeapNew = 0x029F1858u;
constexpr u32 kResHolderCtor = 0x029D24D0u;
constexpr u32 kOSBlockMove = 0x02B07410u;
constexpr u32 kTreeRootOff = 0x00u;
constexpr u32 kTreeFreeOff = 0x04u;
constexpr u32 kTreeSizeOff = 0x0Cu;
constexpr u32 kTreeMaxOff = 0x10u;
constexpr u32 kTreeNodeValueOff = 0x18u;
constexpr u32 kTreeNodeMapOff = 0x1Cu;
constexpr u32 kTreeNodeVtableOff = 0x14u;
constexpr u32 kTreeNodeKeyOff = 0x0Cu;
constexpr u32 kTreeNodeKeyVtableOff = 0x10u;
constexpr u32 kTreeNodeColorOff = 0x08u;
constexpr u32 kTreeNodeLeftOff = 0x00u;
constexpr u32 kTreeNodeRightOff = 0x04u;
constexpr u32 kTreeNodeEraseSlotOff = 0x14u;
constexpr u32 kTreeNodeKeyBufOff = 0x20u;
constexpr u32 kTreeNodeKeyLastOff = 0x40u;
constexpr u32 kTreeNodeVtableEa = 0x1018A548u;
constexpr u32 kBufferedSafeStringVtableEa = 0x1018A3B0u;
constexpr u32 kPlainSafeStringVtableEa = 0x10000044u;
constexpr u32 kResHolderSize = 0x40u;
constexpr u32 kResHolderAlign = 4u;
constexpr u32 kKeyBufSize = 0x21u;
constexpr u32 kKeyCopyMax = 0x20u;

constexpr u32 kGuestMgrDafacInstanceEa = 0x101DAFACu;
constexpr u32 kModelNameTableEa = 0x101DAF1Cu;
constexpr u32 kPaletteTableEa = 0x101DAFB4u;
constexpr u32 kRailMatNameEa = 0x100E50DCu;
constexpr u32 kLayer1ZBiasEa = 0x100E514Cu;
constexpr u32 kDefaultZEa = 0x100E5148u;
constexpr u32 kHalfExtentEa = 0x100E5150u;
constexpr u32 kUnitScaleEa = 0x105FA790u;
constexpr u32 kTexSrtScaleEa = 0x105FA758u;
constexpr u32 kTexSrtGuardEa = 0x101EAF74u;
constexpr u32 kTexSrtIndexEa = 0x101EAF78u;

constexpr u32 kSlotOffset = 0x0268C260u;
constexpr u32 kSlotSizeXY = 0x0268C27Cu;
constexpr u32 kCreateG3d = 0x024EE440u;
constexpr u32 kMakeTranslate = 0x02AF9AD4u;

constexpr u32 kSlotFillFrameSize = 0x98u;
constexpr u32 kSlotTileXOff = 0x02u;
constexpr u32 kSlotTileYOff = 0x04u;
constexpr u32 kSlotLayerOff = 0x06u;
constexpr u32 kSlotPosXOff = 0x0Cu;
constexpr u32 kSlotPosYOff = 0x10u;
constexpr u32 kSlotPosZOff = 0x14u;
constexpr u32 kSlotBoundMinXOff = 0x18u;
constexpr u32 kSlotBoundMinYOff = 0x1Cu;
constexpr u32 kSlotBoundMaxXOff = 0x24u;
constexpr u32 kSlotBoundMaxYOff = 0x28u;
constexpr u32 kSlotModelOff = 0x30u;
constexpr u32 kSlotKindOff = 0x34u;
constexpr u32 kSlotResetByteOff = 0x08u;
constexpr u32 kSlotBoundMinZOff = 0x20u;
constexpr u32 kSlotBoundMaxZOff = 0x2Cu;
constexpr u32 kDefaultSlotVecEa = 0x105EA760u;
constexpr u32 kUnitOffsetOff = 0x04u;
constexpr u32 kUnitSizeOff = 0x10u;
constexpr u32 kUnitKindOff = 0x18u;
constexpr u32 kMgrPaletteIndexOff = 0x30u;
constexpr u32 kChikuwaKind = 0x1Au;
constexpr u32 kPaletteStride = 0x28u;
constexpr u32 kPaletteTev1Off = 0x10u;
constexpr u32 kPaletteTranslateOff = 0x20u;
constexpr u32 kModelVtableOff = 0u;
constexpr u32 kSetLocalScaleSlot = 0x8Cu;
constexpr u32 kGetMaterialNumSlot = 0xF4u;
constexpr u32 kSearchMaterialSlot = 0xFCu;
constexpr u32 kGetMaterialSlot = 0x10Cu;
constexpr u32 kSetBaseModelMtxSlot = 0x7Cu;
constexpr u32 kCalcAnmSlot = 0x6Cu;
constexpr u32 kCalcMdlSlot = 0x74u;
constexpr u32 kSetTevColorSlot = 0x24u;
constexpr u32 kSetTexSrtMtxSlot = 0x0Cu;
constexpr u32 kRailMatTexIndex = 3u;
constexpr u32 kStackHeapOff = 0x08u;
constexpr u32 kStackAngleOff = 0x0Cu;
constexpr u32 kStackPosXOff = 0x18u;
constexpr u32 kStackPosYOff = 0x1Cu;
constexpr u32 kStackChikuwaNameOff = 0x24u;
constexpr u32 kStackRailNameOff = 0x2Cu;
constexpr u32 kStackRailMatNameOff = 0x34u;
constexpr u32 kStackMatrixOff = 0x48u;
constexpr u32 kStackPosCopyOff = 0x3Cu;

u32 self_ea(const void* self)
{
    return static_cast<u32>(reinterpret_cast<uintptr_t>(self));
}

void* guest_ptr(u32 ea)
{
    return reinterpret_cast<void*>(static_cast<uintptr_t>(ea));
}

u32 guest_word(u32 ea)
{
    return decomp::be32(ea);
}

void* guest_object(u32 instance_ea)
{
    return guest_ptr(guest_word(instance_ea));
}

void write_safe_string(u32 ea, u32 text_ea)
{
    decomp::be32(ea) = text_ea;
    decomp::be32(ea + 4u) = kSafeStringVtableEa;
}

void guest_store_byte(u32 ea, u8 value)
{
    *reinterpret_cast<u8*>(static_cast<uintptr_t>(ea)) = value;
}

void guest_store_half(u32 ea, u16 value)
{
    decomp::be16(ea) = value;
}

u32 model_method(u32 model_ea, u32 slot_off)
{
    const u32 vtable_ea = guest_word(model_ea + kModelVtableOff);
    return guest_word(vtable_ea + slot_off);
}

u32 material_method(u32 material_ea, u32 slot_off)
{
    const u32 vtable_ea = guest_word(material_ea);
    return guest_word(vtable_ea + slot_off);
}

u32 resource_ea(void* resource)
{
    return static_cast<u32>(reinterpret_cast<uintptr_t>(resource));
}

u8 guest_byte(u32 ea)
{
    return *reinterpret_cast<const u8*>(static_cast<uintptr_t>(ea));
}

f64 guest_double(u32 ea)
{
    union
    {
        u64 bits;
        f64 value;
    } conv;
    conv.bits = (static_cast<u64>(guest_word(ea)) << 32) | guest_word(ea + 4u);
    return conv.value;
}

u32 format_va_arg(u32 varg_ea, u32 kind)
{
    return resource_ea(decomp::call<void*>(kVaArg, guest_ptr(varg_ea), kind));
}

s32 format_emit_string(u32 state_ea, u32 text_ea)
{
    return decomp::call<s32>(kFormatString, guest_ptr(state_ea), guest_ptr(text_ea));
}

void init_static_safe_string(u32 guard_ea, u32 string_ea, u32 text_ea, u32 dtor_ea)
{
    if (guest_word(guard_ea) != 0u)
        return;
    decomp::be32(guard_ea) = 1u;
    write_safe_string(string_ea, text_ea);
    decomp::call<void>(kRegisterStaticDtor, guest_ptr(dtor_ea));
}

void assure_safe_string(u32 string_ea)
{
    const u32 vtable_ea = guest_word(string_ea + kSafeStringVtableOff);
    const u32 method_ea = guest_word(vtable_ea + kSafeStringAssureSlotOff);
    decomp::call<void>(method_ea, guest_ptr(string_ea));
}

bool safe_string_equal(u32 lhs_ea, u32 rhs_ea)
{
    assure_safe_string(lhs_ea);
    assure_safe_string(lhs_ea);
    const u32 lhs_cstr = guest_word(lhs_ea + kSafeStringCstrOff);
    assure_safe_string(rhs_ea);
    const u32 rhs_cstr = guest_word(rhs_ea + kSafeStringCstrOff);
    if (lhs_cstr == rhs_cstr)
        return true;

    u32 lhs = lhs_cstr;
    u32 rhs = rhs_cstr;
    for (u32 index = 0; index <= kSafeStringMaxLength; ++index)
    {
        const u8 left = guest_byte(lhs);
        const u8 right = guest_byte(rhs);
        if (left != right)
            return false;
        if (left == 0u)
            return true;
        lhs += 1u;
        rhs += 1u;
    }
    return false;
}

bool name_in_table(u32 table_ea, u32 count, u32 rhs_ea)
{
    for (u32 index = 0; index < count; ++index)
    {
        const u32 name_ea = guest_word(table_ea + index * 4u);
        if (safe_string_equal(name_ea, rhs_ea))
            return true;
    }
    return false;
}

u16 guest_half(u32 ea)
{
    return decomp::be16(ea);
}

u32 guest_fctiwz_bits(f32 value)
{
    if (value != value || value >= 2147483648.0f || value < -2147483648.0f)
        return kFloatToIntHighBit;
    return static_cast<u32>(static_cast<s32>(value));
}

u32 convert_world_units(f32 value, f32 bias)
{
    if (value >= bias)
        return guest_fctiwz_bits(value - bias) + kFloatToIntHighBit;
    return guest_fctiwz_bits(value);
}

u32 tile_span(u16 pixel_span)
{
    u32 tiles = static_cast<u32>(pixel_span) >> kTileShift;
    if ((pixel_span & kTileMask) != 0u)
        tiles += 1u;
    return tiles & 0xFFFFu;
}

u32 tree_find_node(u32 tree_ea, u32 key_ea)
{
    return resource_ea(decomp::call<void*>(
        kTreeFind,
        guest_ptr(tree_ea),
        guest_ptr(guest_word(tree_ea + kTreeRootOff)),
        guest_ptr(key_ea)));
}

bool tree_holds_key(u32 tree_ea, u32 key_ea)
{
    const u32 node_ea = tree_find_node(tree_ea, key_ea);
    return node_ea != 0u && node_ea + kTreeNodeValueOff != 0u;
}

s32 safe_string_compare(u32 lhs_ea, u32 rhs_ea)
{
    assure_safe_string(lhs_ea);
    assure_safe_string(lhs_ea);
    const u32 lhs_cstr = guest_word(lhs_ea + kSafeStringCstrOff);
    assure_safe_string(rhs_ea);
    const u32 rhs_cstr = guest_word(rhs_ea + kSafeStringCstrOff);
    if (lhs_cstr == rhs_cstr)
        return 0;

    u32 lhs = lhs_cstr;
    u32 rhs = rhs_cstr;
    for (u32 index = 0; index < kSafeStringMaxLength; ++index)
    {
        const u8 left = guest_byte(lhs);
        const u8 right = guest_byte(rhs);
        if (left == 0u)
        {
            if (right == 0u)
                return 0;
            return -1;
        }
        if (right == 0u)
            return 1;
        if (right > left)
            return -1;
        if (right < left)
            return 1;
        lhs += 1u;
        rhs += 1u;
    }
    return 0;
}

bool tree_node_is_red(u32 node_ea)
{
    return node_ea != 0u && guest_byte(node_ea + kTreeNodeColorOff) != 0u;
}

u32 tree_rotate_left(u32 node_ea)
{
    const u32 right_ea = guest_word(node_ea + kTreeNodeRightOff);
    decomp::be32(node_ea + kTreeNodeRightOff) = guest_word(right_ea + kTreeNodeLeftOff);
    decomp::be32(right_ea + kTreeNodeLeftOff) = node_ea;
    guest_store_byte(right_ea + kTreeNodeColorOff, guest_byte(node_ea + kTreeNodeColorOff));
    guest_store_byte(node_ea + kTreeNodeColorOff, 1u);
    return right_ea;
}

u32 tree_rotate_right(u32 node_ea)
{
    const u32 left_ea = guest_word(node_ea + kTreeNodeLeftOff);
    decomp::be32(node_ea + kTreeNodeLeftOff) = guest_word(left_ea + kTreeNodeRightOff);
    decomp::be32(left_ea + kTreeNodeRightOff) = node_ea;
    guest_store_byte(left_ea + kTreeNodeColorOff, guest_byte(node_ea + kTreeNodeColorOff));
    guest_store_byte(node_ea + kTreeNodeColorOff, 1u);
    return left_ea;
}

void tree_flip_colors(u32 node_ea)
{
    const u32 left_ea = guest_word(node_ea + kTreeNodeLeftOff);
    const u32 right_ea = guest_word(node_ea + kTreeNodeRightOff);
    guest_store_byte(
        node_ea + kTreeNodeColorOff,
        static_cast<u8>(guest_byte(node_ea + kTreeNodeColorOff) ^ 1u));
    guest_store_byte(
        left_ea + kTreeNodeColorOff,
        static_cast<u8>(guest_byte(left_ea + kTreeNodeColorOff) ^ 1u));
    guest_store_byte(
        right_ea + kTreeNodeColorOff,
        static_cast<u8>(guest_byte(right_ea + kTreeNodeColorOff) ^ 1u));
}

void tree_node_erase(u32 node_ea)
{
    const u32 vtable_ea = guest_word(node_ea + kTreeNodeVtableOff);
    const u32 method_ea = guest_word(vtable_ea + kTreeNodeEraseSlotOff);
    decomp::call<void>(method_ea, guest_ptr(node_ea));
}

u32 tree_insert_walk(u32 tree_ea, u32 current_ea, u32 node_ea)
{
    return resource_ea(decomp::call<void*>(
        kTreeInsert,
        guest_ptr(tree_ea),
        guest_ptr(current_ea),
        guest_ptr(node_ea)));
}

void copy_tree_node_key(u32 node_ea, u32 key_ea)
{
    const u32 buf_ea = node_ea + kTreeNodeKeyBufOff;
    assure_safe_string(key_ea);

    u32 text_ea = guest_word(key_ea + kSafeStringCstrOff);
    u32 length = 0u;
    if (guest_byte(text_ea) != 0u)
    {
        for (;;)
        {
            length += 1u;
            text_ea += 1u;
            if (length > kSafeStringMaxLength)
            {
                assure_safe_string(key_ea);
                decomp::call<void>(
                    kOSBlockMove,
                    guest_ptr(buf_ea),
                    guest_ptr(guest_word(key_ea + kSafeStringCstrOff)),
                    0u,
                    0u);
                guest_store_byte(buf_ea, 0u);
                decomp::be32(node_ea + kTreeNodeKeyOff) = buf_ea;
                return;
            }
            if (guest_byte(text_ea) == 0u)
                break;
        }
    }

    if (length >= kKeyBufSize)
        length = kKeyCopyMax;

    assure_safe_string(key_ea);
    decomp::call<void>(
        kOSBlockMove,
        guest_ptr(buf_ea),
        guest_ptr(guest_word(key_ea + kSafeStringCstrOff)),
        length,
        0u);
    guest_store_byte(buf_ea + length, 0u);
    decomp::be32(node_ea + kTreeNodeKeyOff) = buf_ea;
}

void construct_tree_node(u32 node_ea, u32 tree_ea, u32 holder_ea, u32 key_ea)
{
    decomp::be32(node_ea + kTreeNodeValueOff) = holder_ea;
    decomp::be32(node_ea) = 0u;
    decomp::be32(node_ea + kTreeNodeMapOff) = tree_ea;
    decomp::be32(node_ea + kTreeNodeVtableOff) = kTreeNodeVtableEa;
    guest_store_byte(node_ea + kTreeNodeKeyLastOff, 0u);
    decomp::be32(node_ea + kTreeNodeKeyOff) = kPlainSafeStringVtableEa;
    guest_store_byte(node_ea + kTreeNodeColorOff, 1u);
    decomp::be32(node_ea + kTreeNodeKeyVtableOff) = kBufferedSafeStringVtableEa;
    decomp::be32(node_ea + kTreeNodeRightOff) = 0u;
    copy_tree_node_key(node_ea, key_ea);
}

struct ScrollTileGrid
{
    u32 tile_x;
    u32 tile_y;
    u32 cols;
    u32 rows;
};

ScrollTileGrid read_scroll_tile_grid()
{
    const u32 scroll_ea = guest_word(kBgScrollMgrInstanceEa);
    const f32 min_x = decomp::bef32(scroll_ea + kScrollMinXOff);
    const f32 min_y = decomp::bef32(scroll_ea + kScrollMinYOff);
    const f32 max_x = decomp::bef32(scroll_ea + kScrollMaxXOff);
    const f32 max_y = decomp::bef32(scroll_ea + kScrollMaxYOff);
    const f32 bias = decomp::bef32(kFloatToIntBiasEa);

    ScrollTileGrid grid;
    grid.tile_x = convert_world_units(min_x, bias) >> kTileShift;
    grid.tile_y = convert_world_units(-max_y, bias) >> kTileShift;
    grid.cols = tile_span(static_cast<u16>(convert_world_units(max_x - min_x, bias)));
    grid.rows = tile_span(static_cast<u16>(convert_world_units(max_y - min_y, bias)));
    return grid;
}

bool layer_archive_ready(u32 layer)
{
    if (layer == 0u)
        return true;

    const u32 course_info_ea = guest_word(kCourseInfoInstanceEa);
    const u32 file_no = static_cast<u32>(guest_byte(course_info_ea + kCourseInfoFileNoOff));
    return decomp::call<void*>(
               kGetBoundUnitArchive,
               guest_object(kBgUnitTableMgrInstanceEa),
               file_no,
               layer) != nullptr;
}

u32 lookup_unit(u32 pixel_x, u32 pixel_y, u32 layer)
{
    u32 unit = decomp::call<u32>(
        kBgGetUnit,
        guest_object(kBgInstanceEa),
        static_cast<u32>(static_cast<u16>(pixel_x)),
        static_cast<u32>(static_cast<u16>(pixel_y)),
        layer);
    if (unit == kEmptyUnit)
        return 0u;
    return unit;
}

bool find_unit_table_index(u32 unit, u32* index_out)
{
    u32 entry_ea = kUnitTableEa;
    u32 unit_id = guest_word(entry_ea);
    if (unit_id == 0u)
        return false;

    u32 index = 0u;
    for (;;)
    {
        if (unit_id == unit)
        {
            *index_out = index;
            return true;
        }
        entry_ea += kUnitTableStride;
        unit_id = guest_word(entry_ea);
        index += 1u;
        if (unit_id == 0u)
            return false;
    }
}

u32 count_scroll_unit_matches(const ScrollTileGrid& grid)
{
    u32 count = 0u;
    u32 pixel_y = grid.tile_y << kTileShift;
    for (u32 row = 0u; row < grid.rows; ++row)
    {
        u32 pixel_x = grid.tile_x << kTileShift;
        for (u32 col = 0u; col < grid.cols; ++col)
        {
            for (u32 layer = 0u; layer < kLayerCount; ++layer)
            {
                if (!layer_archive_ready(layer))
                    continue;
                const u32 unit = lookup_unit(pixel_x, pixel_y, layer);
                u32 table_index = 0u;
                if (find_unit_table_index(unit, &table_index))
                    count += 1u;
            }
            pixel_x += 1u << kTileShift;
        }
        pixel_y += 1u << kTileShift;
    }
    return count;
}

void fill_scroll_unit_slots(void* self, const ScrollTileGrid& grid)
{
    const u32 mgr_ea = self_ea(self);
    u32 pixel_y = grid.tile_y << kTileShift;
    for (u32 row = 0u; row < grid.rows; ++row)
    {
        u32 pixel_x = grid.tile_x << kTileShift;
        for (u32 col = 0u; col < grid.cols; ++col)
        {
            for (u32 layer = 0u; layer < kLayerCount; ++layer)
            {
                if (!layer_archive_ready(layer))
                    continue;

                const u32 unit = lookup_unit(pixel_x, pixel_y, layer);
                u32 table_index = 0u;
                if (!find_unit_table_index(unit, &table_index))
                    continue;

                const s32 slot_count = static_cast<s32>(guest_word(mgr_ea + kSlotCountOff));
                const u32 array_ea = guest_word(mgr_ea + kSlotArrayOff);
                for (s32 slot = 0; slot < slot_count; ++slot)
                {
                    const u32 slot_ea = array_ea + static_cast<u32>(slot) * kSlotSize;
                    if (guest_half(slot_ea) != kEmptySlot)
                        continue;

                    decomp::call<void>(
                        kSlotFill,
                        guest_ptr(slot_ea),
                        static_cast<u32>(static_cast<u16>(table_index)),
                        static_cast<u32>(static_cast<u16>(col)),
                        static_cast<u32>(static_cast<u16>(row)),
                        layer);
                    break;
                }
            }
            pixel_x += 1u << kTileShift;
        }
        pixel_y += 1u << kTileShift;
    }
}

}  // namespace

// Address: 0x0268CEE8
void sub_0268CEE8(void* self)
{
    const u32 mgr_ea = self_ea(self);
    const u32 frame_sp = decomp::guest_gpr(1) - kFrameSize;
    const u32 rail_path_ea = frame_sp + 0x08u;
    const u32 chikuwa_path_ea = frame_sp + 0x10u;
    const u32 rail_key_ea = frame_sp + 0x18u;
    const u32 chikuwa_key_ea = frame_sp + 0x20u;

    write_safe_string(rail_key_ea, kRailKeyEa);
    decomp::be32(mgr_ea + kReadyFlagOff) = 1u;
    write_safe_string(rail_path_ea, kRailArchivePathEa);

    decomp::call<void>(
        kLoadArchiveRes,
        guest_object(kResMgrInstanceEa),
        guest_ptr(rail_key_ea),
        guest_ptr(rail_path_ea),
        0u,
        1u);

    write_safe_string(rail_path_ea, kRailKeyEa);
    write_safe_string(rail_key_ea, kRailKeyEa);
    decomp::call<void>(
        kLoadResFile,
        guest_object(kModelResourceMgrInstanceEa),
        guest_ptr(rail_path_ea),
        guest_ptr(rail_key_ea),
        0u);

    write_safe_string(rail_path_ea, kRailKeyEa);
    decomp::be32(mgr_ea + kRailResOff) = resource_ea(decomp::call<void*>(
        kGetResource, guest_object(kModelResourceMgrInstanceEa), guest_ptr(rail_path_ea)));

    write_safe_string(chikuwa_path_ea, kChikuwaArchivePathEa);
    write_safe_string(chikuwa_key_ea, kChikuwaKeyEa);
    decomp::call<void>(
        kLoadArchiveRes,
        guest_object(kResMgrInstanceEa),
        guest_ptr(chikuwa_key_ea),
        guest_ptr(chikuwa_path_ea),
        0u,
        0u);

    write_safe_string(chikuwa_path_ea, kChikuwaKeyEa);
    write_safe_string(chikuwa_key_ea, kChikuwaKeyEa);
    decomp::call<void>(
        kLoadResFile,
        guest_object(kModelResourceMgrInstanceEa),
        guest_ptr(chikuwa_path_ea),
        guest_ptr(chikuwa_key_ea),
        0u);

    write_safe_string(chikuwa_path_ea, kChikuwaKeyEa);
    decomp::be32(mgr_ea + kChikuwaResOff) = resource_ea(decomp::call<void*>(
        kGetResource, guest_object(kModelResourceMgrInstanceEa), guest_ptr(chikuwa_path_ea)));

    decomp::call<void>(kSub_0268BEE8, self);
    decomp::call<void>(kSub_0268C8E4, self);
}

// Address: 0x0268BEE8
void sub_0268BEE8(void* self)
{
    const u32 mgr_ea = self_ea(self);

    init_static_safe_string(
        kGuardKumonakaEa, kStaticKumonakaEa, kNameKumonakaEa, kDtorKumonakaEa);
    init_static_safe_string(
        kGuardKumonakaTateEa, kStaticKumonakaTateEa, kNameKumonakaTateEa, kDtorKumonakaTateEa);
    init_static_safe_string(
        kGuardKumoUeEa, kStaticKumoUeEa, kNameKumoUeEa, kDtorKumoUeEa);
    init_static_safe_string(kGuardTikaEa, kStaticTikaEa, kNameTikaEa, kDtorTikaEa);
    init_static_safe_string(kGuardTorideEa, kStaticTorideEa, kNameTorideEa, kDtorTorideEa);
    init_static_safe_string(
        kGuardKumonakaArashiEa,
        kStaticKumonakaArashiEa,
        kNameKumonakaArashiEa,
        kDtorKumonakaArashiEa);
    init_static_safe_string(
        kGuardPicture2Ea, kStaticPicture2Ea, kNamePicture2Ea, kDtorPicture2Ea);

    const u32 course_info_ea = guest_word(kCourseInfoInstanceEa);
    const u32 file_no = static_cast<u32>(guest_byte(course_info_ea + kCourseInfoFileNoOff));
    const u32 course_file_ea = resource_ea(decomp::call<void*>(
        kCourseDataGetFile, guest_object(kCourseDataInstanceEa), file_no));
    const u32 distant_view_ea = resource_ea(
        decomp::call<void*>(kCourseDataFileGetBg2Data, guest_ptr(course_file_ea), 0u));

    const u32 frame_sp = decomp::guest_gpr(1) - kBee8FrameSize;
    const u32 stack_name_ea = frame_sp + kStackSafeStringOff;
    write_safe_string(stack_name_ea, distant_view_ea + kDistantViewNameOff);

    if (name_in_table(kCloudNameTableEa, kCloudNameCount, stack_name_ea))
    {
        decomp::be32(mgr_ea + kDistantViewModeOff) = kDistantViewCloud;
        return;
    }
    if (name_in_table(kOtherNameTableEa, kOtherNameCount, stack_name_ea))
    {
        decomp::be32(mgr_ea + kDistantViewModeOff) = kDistantViewOther;
        return;
    }
    decomp::be32(mgr_ea + kDistantViewModeOff) = kDistantViewNone;
}

// Address: 0x0268C8E4
void sub_0268C8E4(void* self)
{
    const u32 mgr_ea = self_ea(self);
    const ScrollTileGrid grid = read_scroll_tile_grid();
    const u32 count = count_scroll_unit_matches(grid);
    decomp::be32(mgr_ea + kSlotCountOff) = count;
    if (static_cast<s32>(count) <= 0)
        return;

    void* const slots = decomp::call<void*>(
        kArrayNew, nullptr, count, kSlotSize, guest_ptr(kSlotCtor));
    decomp::be32(mgr_ea + kSlotArrayOff) = resource_ea(slots);

    const s32 slot_count = static_cast<s32>(count);
    for (s32 slot = 0; slot < slot_count; ++slot)
    {
        const u32 array_ea = guest_word(mgr_ea + kSlotArrayOff);
        decomp::call<void>(
            kSlotReset, guest_ptr(array_ea + static_cast<u32>(slot) * kSlotSize));
    }

    fill_scroll_unit_slots(self, read_scroll_tile_grid());
}

// Address: 0x0268C298
void sub_0268C298(void* slot, u32 table_index, u32 col, u32 row, u32 layer)
{
    const u32 slot_ea = self_ea(slot);
    const u32 frame_sp = decomp::guest_gpr(1) - kSlotFillFrameSize;
    guest_store_half(slot_ea, static_cast<u16>(table_index));
    guest_store_byte(slot_ea + kSlotLayerOff, static_cast<u8>(layer));

    const u32 scroll_ea = guest_word(kBgScrollMgrInstanceEa);
    const f32 bias = decomp::bef32(kFloatToIntBiasEa);
    const u32 origin_tile_x = convert_world_units(decomp::bef32(scroll_ea + kScrollMinXOff), bias) >> kTileShift;
    const u32 origin_tile_y =
        convert_world_units(-decomp::bef32(scroll_ea + kScrollMaxYOff), bias) >> kTileShift;
    const u32 world_tile_x = col + origin_tile_x;
    const u32 world_tile_y = row + origin_tile_y;
    guest_store_half(slot_ea + kSlotTileXOff, static_cast<u16>(world_tile_x));
    guest_store_half(slot_ea + kSlotTileYOff, static_cast<u16>(world_tile_y));

    f32 pos_x = static_cast<f32>(world_tile_x << kTileShift);
    f32 pos_y = -static_cast<f32>(world_tile_y << kTileShift);
    decomp::bef32(frame_sp + kStackPosXOff) = pos_x;
    decomp::bef32(frame_sp + kStackPosYOff) = pos_y;

    const u32 offset_ea = resource_ea(decomp::call<void*>(kSlotOffset, guest_ptr(slot_ea)));
    pos_x += decomp::bef32(offset_ea);
    pos_y += decomp::bef32(offset_ea + 4u);
    decomp::bef32(frame_sp + kStackPosXOff) = pos_x;
    decomp::bef32(frame_sp + kStackPosYOff) = pos_y;

    const u32 slot_layer = static_cast<u32>(guest_byte(slot_ea + kSlotLayerOff));
    f32 pos_z = decomp::bef32(kDefaultZEa);
    if (slot_layer == 0u || slot_layer == 2u)
        pos_z = decomp::bef32(offset_ea + 8u);
    else if (slot_layer == 1u)
        pos_z = decomp::bef32(offset_ea + 8u) + decomp::bef32(kLayer1ZBiasEa);

    decomp::bef32(slot_ea + kSlotPosXOff) = pos_x;
    decomp::bef32(slot_ea + kSlotPosYOff) = pos_y;
    decomp::bef32(slot_ea + kSlotPosZOff) = pos_z;

    const f32 half = decomp::bef32(kHalfExtentEa);
    u32 size_ea = resource_ea(decomp::call<void*>(kSlotSizeXY, guest_ptr(slot_ea)));
    decomp::bef32(slot_ea + kSlotBoundMinXOff) =
        pos_x - decomp::bef32(size_ea) * half;
    size_ea = resource_ea(decomp::call<void*>(kSlotSizeXY, guest_ptr(slot_ea)));
    decomp::bef32(slot_ea + kSlotBoundMinYOff) =
        pos_y - decomp::bef32(size_ea + 4u) * half;
    size_ea = resource_ea(decomp::call<void*>(kSlotSizeXY, guest_ptr(slot_ea)));
    decomp::bef32(slot_ea + kSlotBoundMaxXOff) =
        pos_x + decomp::bef32(size_ea) * half;
    size_ea = resource_ea(decomp::call<void*>(kSlotSizeXY, guest_ptr(slot_ea)));
    decomp::bef32(slot_ea + kSlotBoundMaxYOff) =
        pos_y + decomp::bef32(size_ea + 4u) * half;

    const u32 kind_index = static_cast<u32>(guest_half(slot_ea));
    const u32 kind = guest_word(kUnitTableEa + kind_index * kUnitTableStride + kUnitKindOff);
    decomp::be32(slot_ea + kSlotKindOff) = kind;

    const u32 mgr_ea = guest_word(kGuestMgrDafacInstanceEa);
    decomp::be32(frame_sp + kStackHeapOff) = 0u;
    u32 model_ea = 0u;
    if (kind == kChikuwaKind)
    {
        const u32 name_ea = frame_sp + kStackChikuwaNameOff;
        write_safe_string(name_ea, guest_word(kModelNameTableEa + kChikuwaKind * 4u));
        model_ea = resource_ea(decomp::call<void*>(
            kCreateG3d,
            guest_ptr(guest_word(mgr_ea + kChikuwaResOff)),
            guest_ptr(name_ea),
            0u,
            0u,
            0u,
            0u,
            0u,
            0u));
    }
    else
    {
        const u32 name_ea = frame_sp + kStackRailNameOff;
        write_safe_string(name_ea, guest_word(kModelNameTableEa + kind * 4u));
        model_ea = resource_ea(decomp::call<void*>(
            kCreateG3d,
            guest_ptr(guest_word(mgr_ea + kRailResOff)),
            guest_ptr(name_ea),
            0u,
            0u,
            0u,
            0u,
            0u,
            0u));
    }
    decomp::be32(slot_ea + kSlotModelOff) = model_ea;

    decomp::call<void>(
        model_method(model_ea, kSetLocalScaleSlot), guest_ptr(model_ea), guest_ptr(kUnitScaleEa));

    if (guest_word(slot_ea + kSlotKindOff) != kChikuwaKind)
    {
        model_ea = guest_word(slot_ea + kSlotModelOff);
        const s32 material_count =
            static_cast<s32>(decomp::call<u32>(model_method(model_ea, kGetMaterialNumSlot), guest_ptr(model_ea)));
        const u32 palette_mgr_ea = guest_word(kGuestMgrDafacInstanceEa);
        const u32 palette_index = guest_word(palette_mgr_ea + kMgrPaletteIndexOff);
        const u32 view_mode = guest_word(palette_mgr_ea + kDistantViewModeOff);
        const u32 palette_ea =
            guest_word(kPaletteTableEa + view_mode * 4u) + palette_index * kPaletteStride;

        for (s32 material_index = 0; material_index < material_count; ++material_index)
        {
            model_ea = guest_word(slot_ea + kSlotModelOff);
            u32 material_ea = resource_ea(decomp::call<void*>(
                model_method(model_ea, kGetMaterialSlot),
                guest_ptr(model_ea),
                static_cast<u32>(material_index)));
            decomp::call<void>(
                material_method(material_ea, kSetTevColorSlot),
                guest_ptr(material_ea),
                0u,
                guest_ptr(palette_ea));

            model_ea = guest_word(slot_ea + kSlotModelOff);
            material_ea = resource_ea(decomp::call<void*>(
                model_method(model_ea, kGetMaterialSlot),
                guest_ptr(model_ea),
                static_cast<u32>(material_index)));
            decomp::call<void>(
                material_method(material_ea, kSetTevColorSlot),
                guest_ptr(material_ea),
                1u,
                guest_ptr(palette_ea + kPaletteTev1Off));
        }

        if (guest_word(kTexSrtGuardEa) == 0u)
        {
            decomp::be32(kTexSrtGuardEa) = 1u;
            decomp::be32(kTexSrtIndexEa) = kRailMatTexIndex;
        }

        const u32 srt_mgr_ea = guest_word(kGuestMgrDafacInstanceEa);
        const u32 srt_palette_ea =
            guest_word(kPaletteTableEa + guest_word(srt_mgr_ea + kDistantViewModeOff) * 4u) +
            guest_word(srt_mgr_ea + kMgrPaletteIndexOff) * kPaletteStride;
        const u32 rail_mat_ea = frame_sp + kStackRailMatNameOff;
        write_safe_string(rail_mat_ea, kRailMatNameEa);

        model_ea = guest_word(slot_ea + kSlotModelOff);
        const s32 rail_mat_index = static_cast<s32>(decomp::call<u32>(
            model_method(model_ea, kSearchMaterialSlot), guest_ptr(model_ea), guest_ptr(rail_mat_ea)));
        model_ea = guest_word(slot_ea + kSlotModelOff);
        const u32 rail_material_ea = resource_ea(decomp::call<void*>(
            model_method(model_ea, kGetMaterialSlot),
            guest_ptr(model_ea),
            static_cast<u32>(rail_mat_index)));
        decomp::be32(frame_sp + kStackAngleOff) = 0u;
        decomp::call<void>(
            material_method(rail_material_ea, kSetTexSrtMtxSlot),
            guest_ptr(rail_material_ea),
            kRailMatTexIndex,
            guest_ptr(kTexSrtScaleEa),
            guest_ptr(frame_sp + kStackAngleOff),
            guest_ptr(srt_palette_ea + kPaletteTranslateOff));
    }

    decomp::be32(frame_sp + kStackPosCopyOff) = guest_word(slot_ea + kSlotPosXOff);
    decomp::be32(frame_sp + kStackPosCopyOff + 4u) = guest_word(slot_ea + kSlotPosYOff);
    decomp::be32(frame_sp + kStackPosCopyOff + 8u) = guest_word(slot_ea + kSlotPosZOff);
    decomp::call<void>(
        kMakeTranslate,
        guest_ptr(frame_sp + kStackMatrixOff),
        decomp::bef32(slot_ea + kSlotPosXOff),
        decomp::bef32(slot_ea + kSlotPosYOff),
        decomp::bef32(slot_ea + kSlotPosZOff));

    model_ea = guest_word(slot_ea + kSlotModelOff);
    decomp::call<void>(
        model_method(model_ea, kSetBaseModelMtxSlot),
        guest_ptr(model_ea),
        guest_ptr(frame_sp + kStackMatrixOff));
    model_ea = guest_word(slot_ea + kSlotModelOff);
    decomp::call<void>(model_method(model_ea, kCalcAnmSlot), guest_ptr(model_ea));
    model_ea = guest_word(slot_ea + kSlotModelOff);
    decomp::call<void>(model_method(model_ea, kCalcMdlSlot), guest_ptr(model_ea));
}

// Address: 0x0268C260
void* sub_0268C260(void* slot)
{
    const u32 table_index = static_cast<u32>(guest_half(self_ea(slot)));
    return guest_ptr(kUnitTableEa + table_index * kUnitTableStride + kUnitOffsetOff);
}

// Address: 0x0268C27C
void* sub_0268C27C(void* slot)
{
    const u32 table_index = static_cast<u32>(guest_half(self_ea(slot)));
    return guest_ptr(kUnitTableEa + table_index * kUnitTableStride + kUnitSizeOff);
}

// Address: 0x0268DD30
void* sub_0268DD30(void* self)
{
    u32 slot_ea = self_ea(self);
    if (slot_ea == 0u)
    {
        slot_ea = resource_ea(decomp::call<void*>(kOperatorNew, kSlotSize));
        if (slot_ea == 0u)
            return nullptr;
    }

    if (slot_ea + kSlotPosXOff == 0u)
        decomp::call<void*>(kOperatorNew, kVec3Bytes);
    if (slot_ea + kSlotBoundMinXOff == 0u)
        decomp::call<void*>(kOperatorNew, kVec3Bytes);
    if (slot_ea + kSlotBoundMaxXOff == 0u)
        decomp::call<void*>(kOperatorNew, kVec3Bytes);

    return guest_ptr(slot_ea);
}

// Address: 0x0268C88C
void sub_0268C88C(void* slot)
{
    const u32 slot_ea = self_ea(slot);
    guest_store_half(slot_ea + kSlotTileXOff, 0u);
    guest_store_half(slot_ea + kSlotTileYOff, 0u);
    guest_store_half(slot_ea, static_cast<u16>(kEmptySlot));
    guest_store_byte(slot_ea + kSlotResetByteOff, 0u);

    const f32 def_x = decomp::bef32(kDefaultSlotVecEa);
    const f32 def_y = decomp::bef32(kDefaultSlotVecEa + 4u);
    const f32 def_z = decomp::bef32(kDefaultSlotVecEa + 8u);

    decomp::bef32(slot_ea + kSlotPosXOff) = def_x;
    decomp::bef32(slot_ea + kSlotPosYOff) = def_y;
    decomp::bef32(slot_ea + kSlotBoundMinXOff) = def_x;
    decomp::bef32(slot_ea + kSlotBoundMaxZOff) = def_z;
    decomp::bef32(slot_ea + kSlotBoundMaxXOff) = def_x;
    decomp::bef32(slot_ea + kSlotBoundMinZOff) = def_z;
    decomp::bef32(slot_ea + kSlotBoundMinYOff) = def_y;
    decomp::bef32(slot_ea + kSlotPosZOff) = def_z;
    decomp::bef32(slot_ea + kSlotBoundMaxYOff) = def_y;
    decomp::be32(slot_ea + kSlotModelOff) = 0u;
}

// Address: 0x029D34A8
bool sub_029D34A8(void* self, void* key, void* archive_path, void* heap, u32 decompress)
{
    const u32 mgr_ea = self_ea(self);
    const u32 key_ea = self_ea(key);
    const u32 path_ea = self_ea(archive_path);
    u32 heap_ea = self_ea(heap);

    const u32 cache_mgr_ea = guest_word(kChallengeResCacheMgrInstanceEa);
    if (cache_mgr_ea != 0u &&
        decomp::call<u32>(kIsEnableCacheHeap, guest_ptr(cache_mgr_ea)) != 0u)
    {
        heap_ea = resource_ea(
            decomp::call<void*>(kGetCacheHeap, guest_ptr(cache_mgr_ea)));
    }

    const u32 tree_ea = mgr_ea + kResHolderTreeOff;
    if (tree_holds_key(tree_ea, key_ea))
        return true;

    u32 archive_ea = 0u;
    if (decompress != 0u)
    {
        archive_ea = resource_ea(decomp::call<void*>(
            kLoadArchiveResImplDecomp,
            guest_ptr(path_ea),
            guest_ptr(heap_ea),
            guest_ptr(guest_word(mgr_ea + kSZSDecompressorOff))));
    }
    else
    {
        archive_ea = resource_ea(decomp::call<void*>(
            kLoadArchiveResImpl, guest_ptr(path_ea), guest_ptr(heap_ea)));
    }
    if (archive_ea == 0u)
        return false;

    u32 holder_ea = resource_ea(decomp::call<void*>(
        kHeapNew, kResHolderSize, guest_ptr(heap_ea), kResHolderAlign));
    if (holder_ea != 0u)
    {
        holder_ea = resource_ea(decomp::call<void*>(
            kResHolderCtor, guest_ptr(holder_ea), guest_ptr(key_ea), guest_ptr(archive_ea)));
    }

    const s32 size = static_cast<s32>(guest_word(tree_ea + kTreeSizeOff));
    const s32 max_size = static_cast<s32>(guest_word(tree_ea + kTreeMaxOff));
    if (size >= max_size)
    {
        const u32 node_ea = tree_find_node(tree_ea, key_ea);
        if (node_ea != 0u)
        {
            const u32 value_ea = node_ea + kTreeNodeValueOff;
            if (value_ea != 0u)
                decomp::be32(value_ea) = holder_ea;
        }
        return true;
    }

    u32 node_ea = guest_word(tree_ea + kTreeFreeOff);
    if (node_ea != 0u)
        decomp::be32(tree_ea + kTreeFreeOff) = guest_word(node_ea);
    if (node_ea != 0u)
        construct_tree_node(node_ea, tree_ea, holder_ea, key_ea);

    decomp::be32(tree_ea + kTreeSizeOff) = guest_word(tree_ea + kTreeSizeOff) + 1u;
    const u32 root_ea = resource_ea(decomp::call<void*>(
        kTreeInsert,
        guest_ptr(tree_ea),
        guest_ptr(guest_word(tree_ea + kTreeRootOff)),
        guest_ptr(node_ea)));
    decomp::be32(tree_ea + kTreeRootOff) = root_ea;
    guest_store_byte(root_ea + kTreeNodeColorOff, 0u);
    return true;
}

// Address: 0x024F7944
void* sub_024F7944(void* tree, void* current, void* key)
{
    (void)tree;
    u32 current_ea = self_ea(current);
    const u32 key_ea = self_ea(key);

    while (current_ea != 0u)
    {
        const s32 cmp = safe_string_compare(key_ea, current_ea + kTreeNodeKeyOff);
        if (cmp == 0)
            return guest_ptr(current_ea);
        if (cmp < 0)
            current_ea = guest_word(current_ea + kTreeNodeLeftOff);
        else
            current_ea = guest_word(current_ea + kTreeNodeRightOff);
    }
    return nullptr;
}

// Address: 0x024F7A40
void* sub_024F7A40(void* tree, void* current, void* node)
{
    const u32 tree_ea = self_ea(tree);
    u32 current_ea = self_ea(current);
    const u32 node_ea = self_ea(node);

    if (current_ea == 0u)
    {
        guest_store_byte(node_ea + kTreeNodeColorOff, 1u);
        decomp::be32(node_ea + kTreeNodeRightOff) = 0u;
        decomp::be32(node_ea + kTreeNodeLeftOff) = 0u;
        return guest_ptr(node_ea);
    }

    const s32 cmp = safe_string_compare(
        node_ea + kTreeNodeKeyOff, current_ea + kTreeNodeKeyOff);
    if (cmp < 0)
    {
        decomp::be32(current_ea + kTreeNodeLeftOff) = tree_insert_walk(
            tree_ea, guest_word(current_ea + kTreeNodeLeftOff), node_ea);
    }
    else if (cmp > 0)
    {
        decomp::be32(current_ea + kTreeNodeRightOff) = tree_insert_walk(
            tree_ea, guest_word(current_ea + kTreeNodeRightOff), node_ea);
    }
    else
    {
        if (current_ea != node_ea)
        {
            decomp::be32(node_ea + kTreeNodeRightOff) =
                guest_word(current_ea + kTreeNodeRightOff);
            decomp::be32(node_ea + kTreeNodeLeftOff) =
                guest_word(current_ea + kTreeNodeLeftOff);
            guest_store_byte(
                node_ea + kTreeNodeColorOff,
                guest_byte(current_ea + kTreeNodeColorOff));
            tree_node_erase(current_ea);
        }
        current_ea = node_ea;
    }

    const u32 left_ea = guest_word(current_ea + kTreeNodeLeftOff);
    const u32 right_ea = guest_word(current_ea + kTreeNodeRightOff);
    if (tree_node_is_red(right_ea) && !tree_node_is_red(left_ea))
        current_ea = tree_rotate_left(current_ea);

    const u32 after_left_ea = guest_word(current_ea + kTreeNodeLeftOff);
    if (tree_node_is_red(after_left_ea) &&
        tree_node_is_red(guest_word(after_left_ea + kTreeNodeLeftOff)))
    {
        current_ea = tree_rotate_right(current_ea);
    }

    const u32 flip_left_ea = guest_word(current_ea + kTreeNodeLeftOff);
    const u32 flip_right_ea = guest_word(current_ea + kTreeNodeRightOff);
    if (tree_node_is_red(flip_left_ea) && tree_node_is_red(flip_right_ea))
        tree_flip_colors(current_ea);

    return guest_ptr(current_ea);
}

// Address: 0x02AFA52C
void sub_02AFA52C(void* chain)
{
    constexpr u32 kGlobalDtorChainEa = 0x10607A2Cu;
    const u32 chain_ea = self_ea(chain);
    if (guest_word(chain_ea) != 0u)
        return;

    const u32 head_ea = guest_word(kGlobalDtorChainEa);
    if (chain_ea == head_ea)
        return;

    decomp::be32(kGlobalDtorChainEa) = chain_ea;
    decomp::be32(chain_ea) = head_ea;
}

// Address: 0x02AF9AD4
void sub_02AF9AD4(void* mtx, f32 x, f32 y, f32 z)
{
    constexpr u32 kZeroEa = 0x101E92E4u;
    constexpr u32 kOneEa = 0x101E92ECu;
    const u32 mtx_ea = self_ea(mtx);
    const f32 zero = decomp::bef32(kZeroEa);
    const f32 one = decomp::bef32(kOneEa);

    decomp::bef32(mtx_ea + 0x00u) = one;
    decomp::bef32(mtx_ea + 0x04u) = zero;
    decomp::bef32(mtx_ea + 0x08u) = zero;
    decomp::bef32(mtx_ea + 0x0Cu) = x;
    decomp::bef32(mtx_ea + 0x10u) = zero;
    decomp::bef32(mtx_ea + 0x14u) = one;
    decomp::bef32(mtx_ea + 0x18u) = zero;
    decomp::bef32(mtx_ea + 0x1Cu) = y;
    decomp::bef32(mtx_ea + 0x20u) = zero;
    decomp::bef32(mtx_ea + 0x24u) = zero;
    decomp::bef32(mtx_ea + 0x28u) = one;
    decomp::bef32(mtx_ea + 0x2Cu) = z;
}

// Address: 0x029C67F0
void* sub_029C67F0(void* self)
{
    return guest_ptr(guest_word(self_ea(self) + kCacheHeapOff));
}

// Address: 0x029C6810
u8 sub_029C6810(void* self)
{
    return guest_byte(self_ea(self) + kCacheHeapEnableOff);
}

// Address: 0x02699B78
void* sub_02699B78(void* self, u16 id)
{
    const u32 file_ea = self_ea(self);
    const s32 count = static_cast<s32>(guest_word(file_ea + kScrollDataCountOff));
    u32 cursor_ea = guest_word(file_ea + kScrollDataBlockOff);
    if (count <= 0)
        return nullptr;

    for (s32 remaining = count; remaining != 0; --remaining)
    {
        if (guest_half(cursor_ea + kScrollDataIdOff) == id)
            return guest_ptr(cursor_ea);
        cursor_ea += kScrollDataStride;
    }

    return nullptr;
}

// Address: 0x02A0F1E4
s32 sub_02A0F1E4(void* string, const void* format)
{
    const u32 incoming_sp = decomp::guest_gpr(1);
    const u32 frame_sp = incoming_sp - kCallScratchSize - kFormatFrameSize;
    const u32 save_ea = frame_sp + kGprSaveOff;
    decomp::be32(save_ea) = self_ea(string);
    decomp::be32(save_ea + 4u) = resource_ea(const_cast<void*>(format));
    for (u32 index = kNamedGprCount; index < kGprSaveCount; ++index)
        decomp::be32(save_ea + index * 4u) = decomp::guest_gpr(3 + static_cast<int>(index));

    const u32 va_ea = frame_sp + kVaListOff;
    guest_store_byte(va_ea, static_cast<u8>(kNamedGprCount));
    guest_store_byte(va_ea + 1u, 0u);
    decomp::be32(va_ea + 4u) = incoming_sp;
    decomp::be32(va_ea + 8u) = save_ea;

    return decomp::call<s32>(kFormatV, string, const_cast<void*>(format), guest_ptr(va_ea));
}

// Address: 0x02A0F174
s32 sub_02A0F174(void* dst, s32 dst_size, const void* format, void* varg)
{
    s32 length = decomp::call<s32>(
        kVsnprintf, dst, dst_size, const_cast<void*>(format), varg);
    if (length < 0 || length >= dst_size)
    {
        guest_store_byte(self_ea(dst) + static_cast<u32>(dst_size) - 1u, 0u);
        length = dst_size - 1;
    }
    return length;
}

// Address: 0x02AFB954
s32 sub_02AFB954(void* dst, s32 dst_size, const void* format, void* varg)
{
    const u32 incoming_sp = decomp::guest_gpr(1);
    decomp::set_guest_gpr(11, incoming_sp);
    decomp::call<void>(kSaveVsnprintfGpRs, dst, static_cast<u32>(dst_size));

    const u32 frame_sp = incoming_sp - kVsnprintfFrameSize;
    const u32 state_ea = frame_sp + kVsnprintfStateOff;
    const u32 dst_ea = self_ea(dst);
    decomp::be32(state_ea) = dst_ea;
    decomp::be32(state_ea + 4u) = static_cast<u32>(dst_size);

    const s32 length = decomp::call<s32>(
        kVsnprintfFormat,
        guest_ptr(state_ea),
        guest_ptr(kVsnprintfPutc),
        const_cast<void*>(format),
        varg);

    const s32 remaining = static_cast<s32>(guest_word(state_ea + 4u));
    u32 cursor_ea = guest_word(state_ea);
    if (remaining <= 0)
        cursor_ea = dst_ea + static_cast<u32>(dst_size) - 1u;
    if (remaining > 0 || dst_size != 0)
        guest_store_byte(cursor_ea, 0u);

    decomp::set_guest_gpr(11, incoming_sp);
    decomp::call<void>(
        kRestoreVsnprintfGpRs, static_cast<u32>(length), guest_ptr(kVsnprintfPutc));
    return length;
}

// Address: 0x02AFB3C8
s32 sub_02AFB3C8(void* state, void* putc, const void* format, void* varg)
{
    const u32 incoming_sp = decomp::guest_gpr(1);
    decomp::set_guest_gpr(11, incoming_sp);
    decomp::call<void>(kSaveFormatGpRs, state, putc);

    const u32 frame_sp = incoming_sp - kVsnprintfFormatFrameSize;
    const u32 fmt_state_ea = frame_sp + kFormatStateOff;
    const u32 state_ea = self_ea(state);
    const u32 putc_ea = self_ea(putc);
    const u32 varg_ea = self_ea(varg);
    u32 format_ea = self_ea(format);
    if (format_ea == 0u)
        format_ea = kNullFormatEa;

    decomp::be32(frame_sp + kFormatDestOff) = state_ea;
    decomp::be32(frame_sp + kFormatPutcOff) = putc_ea;

    s32 length = 0;
    for (;;)
    {
        const u8 ch = guest_byte(format_ea);
        if (ch == 0u)
            break;
        format_ea += 1u;
        if (ch != static_cast<u8>('%'))
        {
            decomp::call<void>(putc_ea, static_cast<u32>(ch), guest_ptr(state_ea));
            length += 1;
            continue;
        }

        decomp::be32(frame_sp + kFormatPrecisionOff) =
            static_cast<u32>(kFormatPrecisionNone);
        for (u32 flag = 0; flag < kFormatFlagBytes; ++flag)
            guest_store_byte(frame_sp + kFormatFlagZeroOff + flag, 0u);

        for (;;)
        {
            const u8 flag = guest_byte(format_ea);
            if (flag == static_cast<u8>('-'))
                guest_store_byte(frame_sp + kFormatFlagMinusOff, flag);
            else if (flag == static_cast<u8>('+'))
                guest_store_byte(frame_sp + kFormatFlagSignOff, flag);
            else if (flag == static_cast<u8>('0'))
                guest_store_byte(frame_sp + kFormatFlagZeroOff, flag);
            else if (flag == static_cast<u8>(' '))
            {
                if (guest_byte(frame_sp + kFormatFlagSignOff) == 0u)
                    guest_store_byte(frame_sp + kFormatFlagSignOff, flag);
            }
            else if (flag == static_cast<u8>('#'))
                guest_store_byte(frame_sp + kFormatFlagHashOff, flag);
            else
                break;
            format_ea += 1u;
        }

        u8 spec = guest_byte(format_ea);
        if (spec == static_cast<u8>('*'))
        {
            const u32 width_ea = format_va_arg(varg_ea, kVaArgWord);
            s32 width = static_cast<s32>(guest_word(width_ea));
            decomp::be32(frame_sp + kFormatWidthOff) = static_cast<u32>(width);
            if (width < 0)
            {
                width = static_cast<s32>(0u - static_cast<u32>(width));
                decomp::be32(frame_sp + kFormatWidthOff) = static_cast<u32>(width);
                guest_store_byte(frame_sp + kFormatFlagMinusOff, spec);
            }
            format_ea += 1u;
        }
        else
        {
            u32 width = 0u;
            format_ea -= 1u;
            for (;;)
            {
                decomp::be32(frame_sp + kFormatWidthOff) = width;
                format_ea += 1u;
                const u8 digit = static_cast<u8>(guest_byte(format_ea) - static_cast<u8>('0'));
                if (digit >= 10u)
                    break;
                width = width * 10u + static_cast<u32>(digit);
            }
        }

        if (guest_byte(format_ea) == static_cast<u8>('.'))
        {
            decomp::be32(frame_sp + kFormatPrecisionOff) = 0u;
            format_ea += 1u;
            if (guest_byte(format_ea) == static_cast<u8>('*'))
            {
                const u32 precision_ea = format_va_arg(varg_ea, kVaArgWord);
                s32 precision = static_cast<s32>(guest_word(precision_ea));
                if (precision < 0)
                    precision = kFormatPrecisionNone;
                decomp::be32(frame_sp + kFormatPrecisionOff) = static_cast<u32>(precision);
                format_ea += 1u;
            }
            else
            {
                while (static_cast<u8>(guest_byte(format_ea) - static_cast<u8>('0')) < 10u)
                {
                    const u32 precision =
                        guest_word(frame_sp + kFormatPrecisionOff) * 10u +
                        static_cast<u32>(guest_byte(format_ea) - static_cast<u8>('0'));
                    decomp::be32(frame_sp + kFormatPrecisionOff) = precision;
                    format_ea += 1u;
                }
            }
        }

        while (guest_byte(format_ea) == static_cast<u8>(' '))
            format_ea += 1u;

        spec = guest_byte(format_ea);
        format_ea += 1u;
        if (spec == static_cast<u8>('L') || spec == static_cast<u8>('j'))
            guest_store_byte(frame_sp + kFormatFlagLongLongOff, spec);
        else if (spec == static_cast<u8>('h'))
        {
            if (guest_byte(format_ea) == static_cast<u8>('h'))
            {
                guest_store_byte(frame_sp + kFormatFlagCharLenOff, spec);
                format_ea += 1u;
            }
            else
                guest_store_byte(frame_sp + kFormatFlagShortOff, static_cast<u8>('h'));
        }
        else if (spec == static_cast<u8>('l'))
        {
            guest_store_byte(frame_sp + kFormatFlagLongOff, spec);
            if (guest_byte(format_ea) == static_cast<u8>('l'))
            {
                guest_store_byte(frame_sp + kFormatFlagLongLongOff, static_cast<u8>('l'));
                format_ea += 1u;
            }
        }
        else if (spec == static_cast<u8>('t') || spec == static_cast<u8>('z'))
            guest_store_byte(frame_sp + kFormatFlagLongLongOff, spec);
        else
            format_ea -= 1u;

        spec = guest_byte(format_ea);
        if (spec == 0u)
            break;
        format_ea += 1u;
        guest_store_byte(frame_sp + kFormatConvOff, spec);

        const u8 kind = static_cast<u8>(spec | 0x20u);
        u32 text_ea = frame_sp + kFormatCharBufOff;
        s32 written = 0;
        bool count_only = false;

        if (kind < static_cast<u8>('a') || kind > static_cast<u8>('x'))
        {
            guest_store_byte(frame_sp + kFormatFlagLongOff, 0u);
            guest_store_byte(frame_sp + kFormatCharBufOff, spec);
            guest_store_byte(frame_sp + kFormatFlagCharOff, 1u);
            written = format_emit_string(fmt_state_ea, text_ea);
        }
        else if (kind == static_cast<u8>('d') || kind == static_cast<u8>('i'))
        {
            if (guest_byte(frame_sp + kFormatFlagLongLongOff) != 0u)
            {
                const u32 value_ea = format_va_arg(varg_ea, kVaArgLongLong);
                written = decomp::call<s32>(
                    kFormatSigned64,
                    guest_ptr(fmt_state_ea),
                    kVaArgLongLong,
                    guest_word(value_ea),
                    guest_word(value_ea + 4u));
            }
            else
            {
                const u32 value_ea = format_va_arg(varg_ea, kVaArgWord);
                s32 value = static_cast<s32>(guest_word(value_ea));
                if (guest_byte(frame_sp + kFormatFlagShortOff) != 0u)
                    value = static_cast<s16>(value);
                else if (guest_byte(frame_sp + kFormatFlagCharLenOff) != 0u)
                    value = static_cast<s8>(value);
                u32 sign = guest_byte(frame_sp + kFormatFlagSignOff);
                if (value < 0)
                {
                    value = static_cast<s32>(0u - static_cast<u32>(value));
                    sign = static_cast<u8>('-');
                }
                written = decomp::call<s32>(
                    kFormatDecimal, guest_ptr(fmt_state_ea), value, sign);
            }
        }
        else if (kind == static_cast<u8>('o') || kind == static_cast<u8>('u') ||
                 kind == static_cast<u8>('x'))
        {
            if (guest_byte(frame_sp + kFormatFlagLongLongOff) != 0u)
            {
                const u32 value_ea = format_va_arg(varg_ea, kVaArgLongLong);
                written = decomp::call<s32>(
                    kFormatUnsigned64,
                    guest_ptr(fmt_state_ea),
                    kVaArgLongLong,
                    guest_word(value_ea),
                    guest_word(value_ea + 4u));
            }
            else
            {
                const u32 value_ea = format_va_arg(varg_ea, kVaArgWord);
                u32 value = guest_word(value_ea);
                if (guest_byte(frame_sp + kFormatFlagShortOff) != 0u)
                    value &= 0xFFFFu;
                else if (guest_byte(frame_sp + kFormatFlagCharLenOff) != 0u)
                    value &= 0xFFu;
                if (guest_byte(frame_sp + kFormatConvOff) != static_cast<u8>('u'))
                    written = decomp::call<s32>(
                        kFormatRadix, guest_ptr(fmt_state_ea), value);
                else
                    written = decomp::call<s32>(
                        kFormatDecimal, guest_ptr(fmt_state_ea), value, 0u);
            }
        }
        else if (kind == static_cast<u8>('p'))
        {
            guest_store_byte(
                frame_sp + kFormatConvOff, static_cast<u8>(spec + 8u));
            const u32 value_ea = format_va_arg(varg_ea, kVaArgWord);
            written = decomp::call<s32>(
                kFormatRadix, guest_ptr(fmt_state_ea), guest_word(value_ea));
        }
        else if (kind == static_cast<u8>('a') || kind == static_cast<u8>('e') ||
                 kind == static_cast<u8>('f') || kind == static_cast<u8>('g'))
        {
            if (kFormatFloat != 0u)
            {
                const u32 value_ea = format_va_arg(varg_ea, kVaArgDouble);
                written = decomp::call<s32>(
                    kFormatFloat,
                    guest_ptr(fmt_state_ea),
                    kVaArgDouble,
                    guest_double(value_ea));
            }
            else
                written = format_emit_string(fmt_state_ea, kFloatFallbackEa);
        }
        else if (kind == static_cast<u8>('n'))
        {
            const u32 value_ea = format_va_arg(varg_ea, kVaArgWord);
            const u32 dest_ea = guest_word(value_ea);
            if (guest_byte(frame_sp + kFormatFlagCharLenOff) != 0u)
                guest_store_byte(dest_ea, static_cast<u8>(length));
            else if (guest_byte(frame_sp + kFormatFlagShortOff) != 0u)
                decomp::be16(dest_ea) = static_cast<u16>(length);
            else if (guest_byte(frame_sp + kFormatFlagLongLongOff) != 0u)
            {
                decomp::be32(dest_ea) = length < 0 ? 0xFFFFFFFFu : 0u;
                decomp::be32(dest_ea + 4u) = static_cast<u32>(length);
            }
            else
                decomp::be32(dest_ea) = static_cast<u32>(length);
            count_only = true;
        }
        else if (kind == static_cast<u8>('s'))
        {
            guest_store_byte(frame_sp + kFormatFlagStringOff, spec);
            guest_store_byte(frame_sp + kFormatFlagZeroOff, 0u);
            const u32 value_ea = format_va_arg(varg_ea, kVaArgWord);
            written = format_emit_string(fmt_state_ea, guest_word(value_ea));
        }
        else if (kind == static_cast<u8>('c'))
        {
            const u32 value_ea = format_va_arg(varg_ea, kVaArgWord);
            const u32 value = guest_word(value_ea);
            decomp::be16(frame_sp + kFormatWideCharOff) = static_cast<u16>(value);
            if (guest_byte(frame_sp + kFormatFlagLongOff) != 0u)
            {
                decomp::be32(frame_sp + kFormatPrecisionOff) =
                    static_cast<u32>(kFormatPrecisionNone);
                text_ea = frame_sp + kFormatWideCharOff;
            }
            guest_store_byte(frame_sp + kFormatCharBufOff, static_cast<u8>(value));
            guest_store_byte(frame_sp + kFormatFlagCharOff, 1u);
            written = format_emit_string(fmt_state_ea, text_ea);
        }
        else
        {
            guest_store_byte(frame_sp + kFormatFlagLongOff, 0u);
            guest_store_byte(frame_sp + kFormatCharBufOff, spec);
            guest_store_byte(frame_sp + kFormatFlagCharOff, 1u);
            written = format_emit_string(fmt_state_ea, text_ea);
        }

        if (!count_only)
            length += written;
    }

    decomp::set_guest_gpr(11, incoming_sp);
    decomp::call<void>(kRestoreFormatGpRs, static_cast<u32>(length), putc);
    return length;
}

// Address: 0x02AFB928
s32 sub_02AFB928(s32 ch, void* state)
{
    const u32 state_ea = self_ea(state);
    const s32 remaining = static_cast<s32>(guest_word(state_ea + 4u));
    if (remaining <= 0)
        return ch;

    decomp::be32(state_ea + 4u) = static_cast<u32>(remaining - 1);
    const u32 cursor_ea = guest_word(state_ea);
    decomp::be32(state_ea) = cursor_ea + 1u;
    guest_store_byte(cursor_ea, static_cast<u8>(ch));
    return ch & 0xFF;
}

// Address: 0x02AFF0A8
void* sub_02AFF0A8(void* varg, s32 kind)
{
    const u32 varg_ea = self_ea(varg);
    if (kind == static_cast<s32>(kVaArgWord))
    {
        const u8 gpr = guest_byte(varg_ea);
        if (gpr < kVaArgRegLimit)
        {
            guest_store_byte(varg_ea, static_cast<u8>(gpr + 1u));
            return guest_ptr(
                guest_word(varg_ea + kVaArgSaveOff) + static_cast<u32>(gpr) * 4u);
        }
        const u32 overflow_ea = guest_word(varg_ea + kVaArgOverflowOff);
        decomp::be32(varg_ea + kVaArgOverflowOff) = overflow_ea + 4u;
        return guest_ptr(overflow_ea);
    }
    if (kind == static_cast<s32>(kVaArgLongLong))
    {
        u8 gpr = guest_byte(varg_ea);
        if ((gpr & 1u) != 0u)
        {
            gpr = static_cast<u8>(gpr + 1u);
            guest_store_byte(varg_ea, gpr);
        }
        if (gpr < kVaArgRegLimit)
        {
            const u32 arg_ea =
                guest_word(varg_ea + kVaArgSaveOff) + static_cast<u32>(gpr) * 4u;
            guest_store_byte(varg_ea, static_cast<u8>(gpr + 2u));
            return guest_ptr(arg_ea);
        }
        const u32 overflow_ea =
            (guest_word(varg_ea + kVaArgOverflowOff) + 7u) & ~7u;
        decomp::be32(varg_ea + kVaArgOverflowOff) = overflow_ea + 8u;
        return guest_ptr(overflow_ea);
    }
    if (kind == static_cast<s32>(kVaArgDouble))
    {
        const u8 fpr = guest_byte(varg_ea + kVaArgFprOff);
        if (fpr < kVaArgRegLimit)
        {
            guest_store_byte(varg_ea + kVaArgFprOff, static_cast<u8>(fpr + 1u));
            return guest_ptr(
                guest_word(varg_ea + kVaArgSaveOff) + kVaArgFprSaveOff +
                static_cast<u32>(fpr) * 8u);
        }
        const u32 overflow_ea =
            (guest_word(varg_ea + kVaArgOverflowOff) + 7u) & ~7u;
        decomp::be32(varg_ea + kVaArgOverflowOff) = overflow_ea + 8u;
        return guest_ptr(overflow_ea);
    }

    const u8 gpr = guest_byte(varg_ea);
    if (gpr < kVaArgRegLimit)
    {
        guest_store_byte(varg_ea, static_cast<u8>(gpr + 1u));
        return guest_ptr(guest_word(
            guest_word(varg_ea + kVaArgSaveOff) + static_cast<u32>(gpr) * 4u));
    }
    const u32 overflow_ea = guest_word(varg_ea + kVaArgOverflowOff);
    decomp::be32(varg_ea + kVaArgOverflowOff) = overflow_ea + 4u;
    return guest_ptr(guest_word(overflow_ea));
}

// Address: 0x02AFB2C4
s32 sub_02AFB2C4(void* state, s32 value, s32 sign)
{
    const u32 state_ea = self_ea(state);
    const u32 frame_sp = decomp::guest_gpr(1) - kFormatDecimalFrameSize;
    const u32 buf_ea = frame_sp + kFormatDecimalBufOff;
    guest_store_byte(buf_ea, 0u);

    u32 text_ea = resource_ea(decomp::call<void*>(
        kFormatDecimalConvert, static_cast<u32>(value), guest_ptr(buf_ea)));
    if (sign != 0)
    {
        text_ea -= 1u;
        guest_store_byte(text_ea, static_cast<u8>(sign));
    }

    guest_store_byte(state_ea + kFormatStateHashOff, 0u);
    return decomp::call<s32>(kFormatString, guest_ptr(state_ea), guest_ptr(text_ea));
}
