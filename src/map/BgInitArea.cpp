#include <map/Bg.h>

namespace {

constexpr u32 kWaveSurfaceYInitEa = 0x100E48B8u;
constexpr u32 kWaveSurfaceXInitEa = 0x100E48BCu;
constexpr u32 kSetupUnitTables = 0x02685594u;
constexpr u32 kSetupDecorations = 0x0268591Cu;
constexpr u32 kWaveSurfaceCount = 1280u;
constexpr u32 kFlowerScratchCount = 100u;
constexpr u32 kTailFlagCount = 5u;

constexpr u32 kHeapAlloc = 0x029F1630u;
constexpr u32 kBgCheckTableBytes = 0x2000u;
constexpr u32 kBgUnitTableMgrEa = 0x101DAFC0u;
constexpr u32 kCourseInfoInstanceEa = 0x101D18ECu;
constexpr u32 kResMgrInstanceEa = 0x101E7D94u;
constexpr u32 kMetaEntryForFileLayer = 0x0268E3A0u;
constexpr u32 kEmptySafeStringVtableEa = 0x100E4848u;
constexpr u32 kBgCheckPathFormatEa = 0x100E48C8u;
constexpr u32 kFixedSafeStringFormat = 0x02A0F1E4u;
constexpr u32 kGetFileFromArchiveRes = 0x029D3CF4u;
constexpr u32 kEndianFlagEa = 0x105EAA78u;
constexpr u32 kEndianConvertTableEa = 0x101929C0u;
constexpr u32 kLayerCount = 4u;
constexpr u32 kUnitsPerLayer = 256u;
constexpr u32 kUnitRecordBytes = 8u;
constexpr u32 kSafeStringCapacity = 0x40u;
constexpr u32 kSetupUnitTablesFrame = 0x98u;

constexpr u32 kSetupDecorationsFrame = 0xE8u;
constexpr u32 kDecorationBufferBytes = 0x1000u;
constexpr u32 kGrassDecorationInfoOff = 0x38D4u;
constexpr u32 kFlowerDecorationInfoOff = 0x38D8u;
constexpr u32 kButterflyDecorationInfoOff = 0x38DCu;
constexpr u32 kFlowerNoOff = 0x38E0u;
constexpr u32 kFlowerIndexScratchOff = 0x3F24u;
constexpr u32 kFlowerScratchWordOff = 0x3F88u;
constexpr u32 kTickGusts = 0x026856E0u;
constexpr u32 kGustOff = 0x38E4u;
constexpr u32 kGustCount = 40u;
constexpr u32 kGustBytes = 0x14u;
constexpr u32 kGustResetFloatEa = 0x100E48BCu;
constexpr u32 kGustTypeOff = 0x10u;
constexpr u32 kGustTimerOff = 0x11u;
constexpr u32 kAddGrassDecoration = 0x02685740u;
constexpr u32 kAddFlowerDecoration = 0x026857DCu;
constexpr u32 kAddButterflyDecoration = 0x02685878u;
constexpr u32 kGrassSlotXBiasEa = 0x100E48E0u;
constexpr u32 kGrassSlotYBiasEa = 0x100E48E4u;
constexpr u32 kGrassSlotCount = 256u;
constexpr u32 kGrassSlotBytes = 0x10u;
constexpr u32 kAddGrassFrame = 0x20u;
constexpr u8 kGrassSlotEmpty = 0xFFu;
constexpr u8 kGrassSlotFreed = 0xFEu;
constexpr u32 kFlowerSlotCount = 256u;
constexpr u32 kFlowerSlotBytes = 0x10u;
constexpr u32 kAddFlowerFrame = 0x20u;
constexpr u8 kFlowerSlotEmpty = 0xFFu;
constexpr u8 kFlowerSlotFreed = 0xFEu;
constexpr u32 kButterflySlotCount = 256u;
constexpr u32 kButterflySlotBytes = 0x10u;
constexpr u32 kAddButterflyFrame = 0x20u;
constexpr u8 kButterflySlotEmpty = 0xFFu;
constexpr u8 kButterflySlotFreed = 0xFEu;
constexpr u32 kRegisterButterfly = 0x02685914u;
constexpr u32 kGetUnitType = 0x02685018u;
constexpr u32 kOsBlockSet = 0xF0D46869u;
constexpr u32 kCourseDataInstanceEa = 0x101DB048u;
constexpr u32 kCourseDataGetFile = 0x0269A2DCu;
constexpr u32 kCourseDataGetAreaData = 0x02699D00u;
constexpr u32 kInputMgrInstanceEa = 0x101D2DF8u;
constexpr u32 kInputMgrRandomOff = 0x52Cu;
constexpr u32 kRandomGetU32 = 0x02A13780u;
constexpr u32 kBgInstanceEa = 0x101DAB94u;
constexpr u32 kBoundMinInitEa = 0x100E48E8u;
constexpr u32 kBoundMaxInitEa = 0x100E48ECu;
constexpr u32 kTileToWorldEa = 0x100E48E4u;
constexpr u32 kWorldToTileEa = 0x100E48F0u;
constexpr u32 kButterflyYBiasEa = 0x100E48F4u;
constexpr u32 kGrassZEa = 0x100E48F8u;
constexpr u32 kFlowerZEa = 0x100E48FCu;
constexpr u32 kGrassUnitFirst = 0xB2u;
constexpr u32 kGrassUnitCount = 6u;
constexpr u32 kFlowerUnitFirst = 0xD2u;
constexpr u32 kFlowerUnitCount = 4u;
constexpr u32 kMixedUnitFirst = 0xD5u;
constexpr u32 kMixedUnitCount = 4u;
constexpr u32 kCourseInfoAreaOff = 0x14u;

constexpr u32 kBgDecoInitialize = 0x0268A038u;
constexpr u32 kBgDecoOff = 0x3F90u;

constexpr u32 kOperatorNew = 0x029F1594u;
constexpr u32 kHeapFree = 0x029F1748u;
constexpr u32 kTexQuadDecoDrawMgrEa = 0x101D2DB0u;
constexpr u32 kTexQuadDecoBindSlot = 0x0250A9DCu;
constexpr u32 kTexQuadDecoSetDrawWords = 0x0250AB50u;
constexpr u32 kTexQuadDecoApplyDrawState = 0x0250AA24u;
constexpr u32 kTexQuadDecoDrawStateCtor = 0x02A07BBCu;
constexpr u32 kTexQuadDecoCreateFrame = 0xB0u;
constexpr u32 kTexQuadDecoListCount = 0x12Cu;
constexpr u32 kTexQuadDecoVtblOff = 0x98u;
constexpr u32 kTexQuadDecoAllocListsSlot = 0x0Cu;
constexpr u32 kTexQuadDecoZeroFloatEa = 0x100BE578u;
constexpr u32 kTexQuadDecoStateFloatEa = 0x100BE640u;
constexpr u32 kTexQuadDecoFlagBytesOff = 0xA20u;
constexpr u32 kSafeStringBytes = 8u;
constexpr u32 kSafeStringVtableEa = 0x100E4800u;
constexpr u32 kArrayConstruct = 0x02AFA350u;
constexpr u32 kBgObjectBytes = 0x9B88u;
constexpr u32 kBgVtblOff = 0x9B84u;
constexpr u32 kBgVtblEa = 0x100E48A8u;
constexpr u32 kWaveSeedEa = 0x100E48B8u;
constexpr u32 kNodePoolBytes48 = 0x558u;
constexpr u32 kNodePoolBytes4 = 0x88u;
constexpr u32 kNodePoolOff0 = 0x2824u;
constexpr u32 kNodePoolOff1 = 0x2D7Cu;
constexpr u32 kNodePoolOff2 = 0x32D4u;
constexpr u32 kFlowerIndexWordsOff = 0x3744u;
constexpr u32 kFlowerIndexWordCtor = 0x0268BAD0u;
constexpr u32 kGustCtor = 0x0268BB38u;
constexpr u32 kTextureRendererBaseCtor = 0x02500304u;
constexpr u32 kTextureRendererVtblMidEa = 0x100CE698u;
constexpr u32 kTextureRendererVtblEa = 0x100E4890u;
constexpr u32 kTexQuadDecoBytes = 0xC78u;
constexpr u32 kTexQuadDecoCount = 4u;
constexpr u32 kTextureDataCtor = 0x02A249A0u;
constexpr u32 kTextureDataBytes = 0x9Cu;
constexpr u32 kBgDecoTextureDataOff = 0x31E4u;
constexpr u32 kBgDecoTextureDataCount = 20u;
constexpr u32 kBgDecoTailAllocOff0 = 0x3E4Cu;
constexpr u32 kBgDecoTailAllocOff1 = 0x3E7Cu;
constexpr u32 kPostDecoTextureDataOff = 0x7E24u;
constexpr u32 kHighBaseOff = 0x8098u;
constexpr u32 kFlowerPositionsBaseOff = 0x3BFCu;

u32 selfEa(const Bg* self)
{
    return static_cast<u32>(reinterpret_cast<uintptr_t>(self));
}

void guestByte(u32 ea, u8 value)
{
    *reinterpret_cast<u8*>(static_cast<uintptr_t>(ea)) = value;
}

u8 guestLoadByte(u32 ea)
{
    return *reinterpret_cast<const u8*>(static_cast<uintptr_t>(ea));
}

s32 guestFctiwz_(f32 value)
{
    if (value != value || value >= 2147483648.0f || value < -2147483648.0f)
        return static_cast<s32>(0x80000000u);
    return static_cast<s32>(value);
}

u32 maybeAlloc_(u32 ea, u32 bytes)
{
    if (ea != 0u)
        return ea;
    return decomp::call<u32>(kOperatorNew, bytes);
}

void constructEmbeddedNodePool_(u32 pool_ea, u32 node_count)
{
    const u32 nodes_ea = pool_ea + 0x18u;

    decomp::be32(pool_ea + 8u) = 0u;
    decomp::be32(pool_ea + 4u) = pool_ea;
    decomp::be32(pool_ea + 0u) = pool_ea;
    decomp::be32(pool_ea + 0xCu) = nodes_ea;
    for (u32 i = 0; i + 1u < node_count; ++i)
        decomp::be32(nodes_ea + i * 0x1Cu) = nodes_ea + (i + 1u) * 0x1Cu;
    decomp::be32(nodes_ea + (node_count - 1u) * 0x1Cu) = 0u;
    decomp::be32(pool_ea + 0x10u) = nodes_ea;
    decomp::be32(pool_ea + 0x14u) = node_count;
}

void maybeConstructNodePool_(u32 obj_ea, u32 offset, u32 bytes, u32 node_count)
{
    const u32 pool_ea = maybeAlloc_(obj_ea + offset, bytes);
    if (pool_ea == 0u)
        return;
    constructEmbeddedNodePool_(pool_ea, node_count);
}

void maybeZeroBuffer_(u32 ea)
{
    const u32 buf_ea = maybeAlloc_(ea, 8u);
    if (buf_ea == 0u)
        return;
    decomp::be32(buf_ea + 4u) = 0u;
    decomp::be32(buf_ea + 0u) = 0u;
}

void constructTexQuadDeco_(u32 deco_ea)
{
    decomp::call<void>(
        kTextureRendererBaseCtor, reinterpret_cast<void*>(static_cast<uintptr_t>(deco_ea)));
    decomp::be32(deco_ea + 0x98u) = kTextureRendererVtblMidEa;
    for (u32 off = 0x40u; off <= 0x90u; off += 8u)
        maybeZeroBuffer_(deco_ea + off);
    decomp::be32(deco_ea + 0x98u) = kTextureRendererVtblEa;
}

void constructTextureData_(u32 ea)
{
    decomp::call<void>(kTextureDataCtor, reinterpret_cast<void*>(static_cast<uintptr_t>(ea)));
}

void* guestPtr_(u32 ea)
{
    return reinterpret_cast<void*>(static_cast<uintptr_t>(ea));
}

u32 bufferSlotEa_(u32 self_ea, u32 size_off, u32 ptr_off, u32 index, u32 stride)
{
    u32 ea = decomp::be32(self_ea + ptr_off);
    if (index < decomp::be32(self_ea + size_off))
        ea += index * stride;
    return ea;
}

void constructTextureDataArray_(u32 ea, u32 count)
{
    decomp::call<void>(
        kArrayConstruct,
        reinterpret_cast<void*>(static_cast<uintptr_t>(ea)),
        count,
        kTextureDataBytes,
        reinterpret_cast<void*>(static_cast<uintptr_t>(kTextureDataCtor)));
}

void initBgCheckPathString_(u32 frame_sp)
{
    const u32 str_obj = frame_sp + 0x0Cu;
    const u32 str_buf = frame_sp + 0x18u;

    decomp::be32(str_obj + 0u) = str_buf;
    guestByte(str_buf + (kSafeStringCapacity - 1u), 0u);
    decomp::be32(str_obj + 8u) = kSafeStringCapacity;
    decomp::be32(str_obj + 4u) = kEmptySafeStringVtableEa;
    guestByte(str_buf, 0u);
}

}  // namespace

// Address: 0x02685594
void Bg::setupUnitTables_()
{
    const u32 self_ea = selfEa(this);
    const u32 table_ea = decomp::call<u32>(kHeapAlloc, kBgCheckTableBytes);
    decomp::be32(self_ea + 0x10u) = table_ea;

    const u32 endian_flag = decomp::be32(kEndianFlagEa);
    const u32 convert_slot_ea = kEndianConvertTableEa + ((endian_flag ^ 1u) << 2);
    const u32 course_info_ea = decomp::be32(kCourseInfoInstanceEa);
    const u32 file = static_cast<u32>(guestLoadByte(course_info_ea + 0x12u));
    const u32 frame_sp = decomp::guest_gpr(1) - kSetupUnitTablesFrame;

    for (u32 layer = 0; layer < kLayerCount; ++layer)
    {
        void* const mgr =
            reinterpret_cast<void*>(static_cast<uintptr_t>(decomp::be32(kBgUnitTableMgrEa)));
        void* const meta_obj = decomp::call<void*>(kMetaEntryForFileLayer, mgr, file, layer);
        const u32 meta_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(meta_obj));
        const u32 name_ptr = decomp::be32(meta_ea);
        if (guestLoadByte(name_ptr) == 0u)
            continue;

        initBgCheckPathString_(frame_sp);

        const u32 meta_vt = decomp::be32(meta_ea + 4u);
        const u32 prepare_fn = decomp::be32(meta_vt + 0x14u);
        decomp::call<void>(prepare_fn, meta_obj, file);

        void* const str_obj = reinterpret_cast<void*>(static_cast<uintptr_t>(frame_sp + 0x0Cu));
        decomp::call<void>(
            kFixedSafeStringFormat,
            str_obj,
            reinterpret_cast<const void*>(static_cast<uintptr_t>(kBgCheckPathFormatEa)),
            decomp::be32(meta_ea));

        void* const res_mgr =
            reinterpret_cast<void*>(static_cast<uintptr_t>(decomp::be32(kResMgrInstanceEa)));
        void* const length_out =
            reinterpret_cast<void*>(static_cast<uintptr_t>(frame_sp + 8u));
        const u32 file_ea = decomp::call<u32>(
            kGetFileFromArchiveRes, res_mgr, meta_obj, str_obj, length_out);

        const u32 convert_fn = decomp::be32(convert_slot_ea);
        const u32 layer_base = layer * kUnitsPerLayer;
        for (u32 i = 0; i < kUnitsPerLayer; ++i)
        {
            const u32 rec_ea = file_ea + i * kUnitRecordBytes;
            const u32 word0 = decomp::be32(rec_ea);
            const u32 word1 = decomp::be32(rec_ea + 4u);
            decomp::call<void>(convert_fn, word0, word1);

            const u32 dest_ea = table_ea + (layer_base + i) * kUnitRecordBytes;
            decomp::be32(dest_ea) = decomp::guest_gpr(3);
            decomp::be32(dest_ea + 4u) = decomp::guest_gpr(4);
        }
    }
}

// Address: 0x026856E0
void Bg::sub_026856E0()
{
    const u32 self_ea = selfEa(this);
    const f32 reset = decomp::bef32(kGustResetFloatEa);

    for (u32 i = 0; i < kGustCount; ++i)
    {
        const u32 gust_ea = self_ea + kGustOff + i * kGustBytes;
        const u8 timer = guestLoadByte(gust_ea + kGustTimerOff);
        if (timer != 0u)
        {
            guestByte(gust_ea + kGustTimerOff, static_cast<u8>(timer - 1u));
            continue;
        }

        decomp::bef32(gust_ea + 0x00u) = reset;
        decomp::bef32(gust_ea + 0x04u) = reset;
        decomp::bef32(gust_ea + 0x0Cu) = reset;
        guestByte(gust_ea + kGustTypeOff, 0u);
        decomp::bef32(gust_ea + 0x08u) = reset;
    }
}

// Address: 0x02685740
void Bg::sub_02685740(f32 x, f32 y, f32 z, u8 settings, u8 index, u8 extra)
{
    const u32 frame_sp = decomp::guest_gpr(1) - kAddGrassFrame;
    const f32 stored_x = x + decomp::bef32(kGrassSlotXBiasEa);
    const f32 stored_y = -(y + decomp::bef32(kGrassSlotYBiasEa));

    decomp::bef32(frame_sp + 0x10u) = z;
    guestByte(frame_sp + 0x16u, extra);
    guestByte(frame_sp + 0x15u, index);
    guestByte(frame_sp + 0x14u, settings);
    decomp::bef32(frame_sp + 0x0Cu) = stored_y;
    decomp::bef32(frame_sp + 0x08u) = stored_x;

    const u32 buffer_ea = decomp::be32(selfEa(this) + kGrassDecorationInfoOff);
    for (u32 i = 0; i < kGrassSlotCount; ++i)
    {
        const u32 slot_ea = buffer_ea + i * kGrassSlotBytes;
        const u8 type = guestLoadByte(slot_ea + 0x0Cu);
        if (type != kGrassSlotEmpty && type != kGrassSlotFreed)
            continue;

        decomp::be32(slot_ea + 0x00u) = decomp::be32(frame_sp + 0x08u);
        decomp::be32(slot_ea + 0x04u) = decomp::be32(frame_sp + 0x0Cu);
        decomp::be32(slot_ea + 0x08u) = decomp::be32(frame_sp + 0x10u);
        decomp::be32(slot_ea + 0x0Cu) = decomp::be32(frame_sp + 0x14u);
        return;
    }
}

// Address: 0x026857DC
void Bg::sub_026857DC(f32 x, f32 y, f32 z, u8 settings, u8 index, u8 extra)
{
    const u32 frame_sp = decomp::guest_gpr(1) - kAddFlowerFrame;
    const f32 stored_x = x + decomp::bef32(kGrassSlotXBiasEa);
    const f32 stored_y = -(y + decomp::bef32(kGrassSlotYBiasEa));

    decomp::bef32(frame_sp + 0x10u) = z;
    guestByte(frame_sp + 0x16u, extra);
    guestByte(frame_sp + 0x15u, index);
    guestByte(frame_sp + 0x14u, settings);
    decomp::bef32(frame_sp + 0x0Cu) = stored_y;
    decomp::bef32(frame_sp + 0x08u) = stored_x;

    const u32 buffer_ea = decomp::be32(selfEa(this) + kFlowerDecorationInfoOff);
    for (u32 i = 0; i < kFlowerSlotCount; ++i)
    {
        const u32 slot_ea = buffer_ea + i * kFlowerSlotBytes;
        const u8 type = guestLoadByte(slot_ea + 0x0Cu);
        if (type != kFlowerSlotEmpty && type != kFlowerSlotFreed)
            continue;

        decomp::be32(slot_ea + 0x00u) = decomp::be32(frame_sp + 0x08u);
        decomp::be32(slot_ea + 0x04u) = decomp::be32(frame_sp + 0x0Cu);
        decomp::be32(slot_ea + 0x08u) = decomp::be32(frame_sp + 0x10u);
        decomp::be32(slot_ea + 0x0Cu) = decomp::be32(frame_sp + 0x14u);
        return;
    }
}

// Address: 0x02685878
void Bg::sub_02685878(f32 x, f32 y, f32 z, u8 settings, u8 index, u8 extra)
{
    const u32 frame_sp = decomp::guest_gpr(1) - kAddButterflyFrame;
    const f32 stored_x = x + decomp::bef32(kGrassSlotXBiasEa);
    const f32 stored_y = -(y + decomp::bef32(kGrassSlotYBiasEa));

    decomp::bef32(frame_sp + 0x10u) = z;
    guestByte(frame_sp + 0x16u, extra);
    guestByte(frame_sp + 0x15u, index);
    guestByte(frame_sp + 0x14u, settings);
    decomp::bef32(frame_sp + 0x0Cu) = stored_y;
    decomp::bef32(frame_sp + 0x08u) = stored_x;

    const u32 buffer_ea = decomp::be32(selfEa(this) + kButterflyDecorationInfoOff);
    for (u32 i = 0; i < kButterflySlotCount; ++i)
    {
        const u32 slot_ea = buffer_ea + i * kButterflySlotBytes;
        const u8 type = guestLoadByte(slot_ea + 0x0Cu);
        if (type != kButterflySlotEmpty && type != kButterflySlotFreed)
            continue;

        decomp::be32(slot_ea + 0x00u) = decomp::be32(frame_sp + 0x08u);
        decomp::be32(slot_ea + 0x04u) = decomp::be32(frame_sp + 0x0Cu);
        decomp::be32(slot_ea + 0x08u) = decomp::be32(frame_sp + 0x10u);
        decomp::be32(slot_ea + 0x0Cu) = decomp::be32(frame_sp + 0x14u);
        return;
    }
}

// Address: 0x0268591C
void Bg::setupDecorations_()
{
    const u32 self_ea = selfEa(this);

    decomp::be32(self_ea + kGrassDecorationInfoOff) =
        decomp::call<u32>(kHeapAlloc, kDecorationBufferBytes);
    decomp::be32(self_ea + kFlowerDecorationInfoOff) =
        decomp::call<u32>(kHeapAlloc, kDecorationBufferBytes);
    decomp::be32(self_ea + kButterflyDecorationInfoOff) =
        decomp::call<u32>(kHeapAlloc, kDecorationBufferBytes);

    decomp::call<void>(kTickGusts, this);

    decomp::call<void>(
        kOsBlockSet,
        reinterpret_cast<void*>(static_cast<uintptr_t>(decomp::be32(self_ea + kGrassDecorationInfoOff))),
        0xFFu,
        kDecorationBufferBytes);
    decomp::call<void>(
        kOsBlockSet,
        reinterpret_cast<void*>(static_cast<uintptr_t>(decomp::be32(self_ea + kFlowerDecorationInfoOff))),
        0xFFu,
        kDecorationBufferBytes);
    decomp::call<void>(
        kOsBlockSet,
        reinterpret_cast<void*>(static_cast<uintptr_t>(decomp::be32(self_ea + kButterflyDecorationInfoOff))),
        0xFFu,
        kDecorationBufferBytes);

    decomp::be32(self_ea + kFlowerNoOff) = 0u;
    for (u32 i = 0; i < kFlowerScratchCount; ++i)
        guestByte(self_ea + kFlowerIndexScratchOff + i, 0xFFu);
    decomp::be32(self_ea + kFlowerScratchWordOff) = 0u;

    const u32 frame_sp = decomp::guest_gpr(1) - kSetupDecorationsFrame;
    const u32 box_ea = frame_sp + 0x10u;
    const f32 bound_min = decomp::bef32(kBoundMinInitEa);
    const f32 bound_max = decomp::bef32(kBoundMaxInitEa);
    decomp::bef32(box_ea + 0u) = bound_min;
    decomp::bef32(box_ea + 4u) = bound_min;
    decomp::bef32(box_ea + 8u) = bound_max;
    decomp::bef32(box_ea + 0xCu) = bound_max;

    const u32 course_info_ea = decomp::be32(kCourseInfoInstanceEa);
    const u32 file_no = static_cast<u32>(guestLoadByte(course_info_ea + 0x12u));
    const u32 course_data_ea = decomp::be32(kCourseDataInstanceEa);
    const u32 course_file_ea = decomp::call<u32>(kCourseDataGetFile, course_data_ea, file_no);
    const u32 area_no =
        static_cast<u32>(guestLoadByte(decomp::be32(kCourseInfoInstanceEa) + kCourseInfoAreaOff));
    decomp::call<void>(
        kCourseDataGetAreaData,
        course_file_ea,
        area_no,
        reinterpret_cast<void*>(static_cast<uintptr_t>(box_ea)));

    const f32 world_to_tile = decomp::bef32(kWorldToTileEa);
    s32 tile_x0 = guestFctiwz_(decomp::bef32(box_ea + 0u) * world_to_tile);
    s32 tile_y0 = guestFctiwz_(-(decomp::bef32(box_ea + 0xCu) * world_to_tile));
    const s32 tile_x1 = guestFctiwz_(decomp::bef32(box_ea + 8u) * world_to_tile);
    const s32 tile_y1 = guestFctiwz_(-(decomp::bef32(box_ea + 4u) * world_to_tile));
    if (tile_x0 < 0)
        tile_x0 = 0;
    if (tile_y0 < 0)
        tile_y0 = 0;
    if (tile_y0 > tile_y1)
        return;

    const f32 tile_to_world = decomp::bef32(kTileToWorldEa);
    const f32 grass_z = decomp::bef32(kGrassZEa);
    const f32 flower_z = decomp::bef32(kFlowerZEa);
    const f32 butterfly_y_bias = decomp::bef32(kButterflyYBiasEa);

    for (s32 tile_y = tile_y0; tile_y <= tile_y1; ++tile_y)
    {
        const f32 world_y = static_cast<f32>(tile_y) * tile_to_world;
        const u16 unit_y = static_cast<u16>(guestFctiwz_(world_y));
        if (tile_x0 > tile_x1)
            continue;

        for (s32 tile_x = tile_x0; tile_x <= tile_x1; ++tile_x)
        {
            const f32 world_x = static_cast<f32>(tile_x) * tile_to_world;
            const u16 unit_x = static_cast<u16>(guestFctiwz_(world_x));
            const u32 unit = decomp::call<u32>(kGetUnitType, unit_x, unit_y, 0u, 1u);

            const u32 grass_delta = unit - kGrassUnitFirst;
            if (grass_delta < kGrassUnitCount)
            {
                decomp::call<void>(
                    kAddGrassDecoration,
                    this,
                    world_x,
                    world_y,
                    grass_z,
                    static_cast<u8>(grass_delta),
                    0xFFu,
                    0u);
                continue;
            }

            const u32 flower_delta = unit - kFlowerUnitFirst;
            if (flower_delta < kFlowerUnitCount)
            {
                decomp::call<void>(
                    kAddFlowerDecoration,
                    this,
                    world_x,
                    world_y,
                    flower_z,
                    static_cast<u8>(flower_delta),
                    0xFFu,
                    0u);
                const u32 random_ea = decomp::be32(kInputMgrInstanceEa) + kInputMgrRandomOff;
                const u32 roll = decomp::call<u32>(kRandomGetU32, random_ea);
                if ((roll & 7u) != 0u)
                    continue;

                decomp::call<void>(
                    kRegisterButterfly,
                    reinterpret_cast<void*>(static_cast<uintptr_t>(decomp::be32(kBgInstanceEa))),
                    world_x,
                    butterfly_y_bias - world_y,
                    flower_z,
                    0u,
                    0xFFu,
                    0u);
                continue;
            }

            const u32 mixed_delta = unit - kMixedUnitFirst;
            if (mixed_delta >= kMixedUnitCount)
                continue;

            const u32 after_grass = decomp::call<u32>(
                kAddGrassDecoration,
                this,
                world_x,
                world_y,
                grass_z,
                static_cast<u8>(unit - 0xD4u),
                0xFFu,
                0u);
            decomp::call<void>(
                kAddFlowerDecoration,
                after_grass,
                world_x,
                world_y,
                flower_z,
                static_cast<u8>(unit - 0xD5u),
                0xFFu,
                0u);
            const u32 random_ea = decomp::be32(kInputMgrInstanceEa) + kInputMgrRandomOff;
            const u32 roll = decomp::call<u32>(kRandomGetU32, random_ea);
            if ((roll & 7u) > 1u)
                continue;

            decomp::call<void>(
                kRegisterButterfly,
                reinterpret_cast<void*>(static_cast<uintptr_t>(decomp::be32(kBgInstanceEa))),
                world_x,
                butterfly_y_bias - world_y,
                flower_z,
                0u,
                0xFFu,
                0u);
        }
    }
}

// Address: 0x02685D44
void Bg::initArea()
{
    const u32 self_ea = selfEa(this);

    decomp::call<void>(kSetupUnitTables, this);

    const f32 wave_y = decomp::bef32(kWaveSurfaceYInitEa);
    const f32 wave_x = decomp::bef32(kWaveSurfaceXInitEa);
    decomp::bef32(self_ea + 0x14u) = wave_y;
    decomp::bef32(self_ea + 0x18u) = wave_y;

    for (u32 i = 0; i < kWaveSurfaceCount; ++i)
    {
        decomp::bef32(self_ea + 0x1Cu + i * 4u) = wave_x;
        decomp::bef32(self_ea + 0x141Cu + i * 4u) = decomp::bef32(self_ea + 0x14u);
    }

    for (u32 i = 0; i < kFlowerScratchCount; ++i)
        guestByte(self_ea + 0x367Cu + i, 0u);

    decomp::call<void>(kSetupDecorations, this);

    guestByte(self_ea + 0x7FF8u, 0u);
    guestByte(self_ea + 0x7E20u, 0u);
    guestByte(self_ea + 0x83A4u, 0u);
    guestByte(self_ea + 0x94C4u, 0u);
    guestByte(self_ea + 0x8AF8u, 0u);
    guestByte(self_ea + 0x8D70u, 0u);
    guestByte(self_ea + 0x8CD0u, 0u);
    for (u32 i = 0; i < kTailFlagCount; ++i)
        guestByte(self_ea + 0x9564u + i, 0u);
}

// Address: 0x0268B674
void Bg::sub_0268B674()
{
    decomp::call<void>(
        kBgDecoInitialize,
        reinterpret_cast<void*>(static_cast<uintptr_t>(selfEa(this) + kBgDecoOff)));
}

// Address: 0x02685914
void Bg::registerButterfly(f32 x, f32 y, f32 z, u8 settings, u8 index, u8 extra)
{
    decomp::call<void>(kAddButterflyDecoration, this, x, -y, z, settings, index, extra);
}

// Address: 0x02684EF0
Bg* Bg::createInstance(sead::Heap* heap)
{
    constexpr u32 kSInstanceEa = 0x101DAB94u;
    constexpr u32 kStaticDisposerEa = 0x101DAB98u;
    constexpr u32 kSingletonDisposerVtbl = 0x100E4FF0u;

    const u32 existing = decomp::be32(kSInstanceEa);
    if (existing != 0)
        return reinterpret_cast<Bg*>(static_cast<uintptr_t>(existing));

    void* const allocated = decomp::call<void*>(0x029F18DCu, 0x9B88u, heap, 4u);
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
            reinterpret_cast<uintptr_t>(decomp::call<void*>(0x02684480u, allocated)));

    decomp::be32(kSInstanceEa) = constructed_ea;
    return reinterpret_cast<Bg*>(static_cast<uintptr_t>(constructed_ea));
}

// Constructs one 4-byte flower-index word. A null this allocates 4 bytes
// through operator new at 0x029F1594; when the resulting pointer is
// non-null it stores 0 into that word. Bg::Bg uses this as the array
// element constructor for the 100 words at this+0x3744.
// Address: 0x0268BAD0
void* sub_0268BAD0(void* self)
{
    u32 obj_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(self));
    if (obj_ea == 0u)
        obj_ea = decomp::call<u32>(kOperatorNew, 4u);
    if (obj_ea != 0u)
        decomp::be32(obj_ea) = 0u;
    return reinterpret_cast<void*>(static_cast<uintptr_t>(obj_ea));
}

// Constructs one 0xC-byte object. A null this allocates 0xC bytes
// through operator new at 0x029F1594 and returns the resulting pointer.
// A non-null this is returned unchanged. Makes no field writes.
// BgDeco::updateGrassAndFlowers uses this as the array-construct
// element constructor for four 0xC-byte stack slots.
// Address: 0x0268BB0C
void* sub_0268BB0C(void* self)
{
    u32 obj_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(self));
    if (obj_ea == 0u)
        obj_ea = decomp::call<u32>(kOperatorNew, 0x0Cu);
    return reinterpret_cast<void*>(static_cast<uintptr_t>(obj_ea));
}

// Constructs an 8-byte SafeString from a text pointer. A null this
// allocates 8 bytes through operator new at 0x029F1594. When the
// object pointer is non-null it stores the text pointer at +0 and
// vtable 0x100E4800 at +4. BgDecoInit uses this to construct
// decoration resource names.
// Address: 0x0268BD10
void* sub_0268BD10(void* self, void* text)
{
    u32 obj_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(self));
    const u32 text_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(text));
    if (obj_ea == 0u)
    {
        obj_ea = decomp::call<u32>(kOperatorNew, kSafeStringBytes);
        if (obj_ea == 0u)
            return nullptr;
    }
    decomp::be32(obj_ea) = text_ea;
    decomp::be32(obj_ea + 4u) = kSafeStringVtableEa;
    return reinterpret_cast<void*>(static_cast<uintptr_t>(obj_ea));
}

// SafeString deleting destructor. A null this returns immediately.
// When destroy-flag bit 0 is clear it returns without freeing. Otherwise
// it tail-calls heap free at 0x029F1748. The complete destructor is empty
// because SafeString has no owned members. BgDecoInit calls this with
// flag 2 on decoration resource names. Nested heap free stays as
// decomp::call.
// Address: 0x0268BAA8
void sub_0268BAA8(void* self, u32 destroy_flag)
{
    const u32 obj_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(self));
    if (obj_ea == 0u)
        return;
    if ((destroy_flag & 1u) == 0u)
        return;
    decomp::call<void>(kHeapFree, self);
}

// Creates one TexQuadDeco renderer. Register arguments carry this and the
// first seven texture pointers; the last three normals plus the two
// trailing integers arrive on the caller stack. It programs the draw
// singleton at 0x101D2DB0, stores the five color textures and five
// normals, allocates 300 list slots through the vtable at this+0x98,
// zeros those arrays and the 300 flag bytes at this+0xA20, then applies
// a 0x74-byte draw state. Returns 1. Nested setup stays as decomp::call.
// Address: 0x02503ABC
u32 sub_02503ABC(
    void* self,
    void* tex1,
    void* tex2,
    void* tex3,
    void* tex4,
    void* tex5,
    void* nml1,
    void* nml2,
    void* nml3,
    void* nml4,
    void* nml5,
    u32 flags,
    s32 mode)
{
    (void)nml3;
    (void)nml4;
    (void)nml5;
    (void)flags;
    (void)mode;

    const u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(self));
    const u32 incoming_sp = decomp::guest_gpr(1);
    void* const nml3_ptr = guestPtr_(decomp::be32(incoming_sp + 8u));
    void* const nml4_ptr = guestPtr_(decomp::be32(incoming_sp + 0xCu));
    void* const nml5_ptr = guestPtr_(decomp::be32(incoming_sp + 0x10u));
    const u32 stack_flags = decomp::be32(incoming_sp + 0x14u);
    const s32 stack_mode = static_cast<s32>(decomp::be32(incoming_sp + 0x18u));

    decomp::call<void>(
        kTexQuadDecoBindSlot,
        guestPtr_(decomp::be32(kTexQuadDecoDrawMgrEa)),
        stack_flags,
        stack_mode,
        5u);
    decomp::call<void>(
        kTexQuadDecoSetDrawWords,
        guestPtr_(decomp::be32(kTexQuadDecoDrawMgrEa)),
        2u,
        2u,
        2u,
        1u,
        2u,
        5u);

    decomp::be32(self_ea + 0xA0u) = static_cast<u32>(reinterpret_cast<uintptr_t>(tex4));
    decomp::be32(self_ea + 0x34u) = static_cast<u32>(reinterpret_cast<uintptr_t>(tex1));
    decomp::be32(self_ea + 0xACu) = static_cast<u32>(reinterpret_cast<uintptr_t>(nml2));
    decomp::be32(self_ea + 0xB0u) = static_cast<u32>(reinterpret_cast<uintptr_t>(nml3_ptr));
    decomp::be32(self_ea + 0xA8u) = static_cast<u32>(reinterpret_cast<uintptr_t>(nml1));
    decomp::be32(self_ea + 0x38u) = static_cast<u32>(reinterpret_cast<uintptr_t>(tex2));
    decomp::be32(self_ea + 0x3Cu) = static_cast<u32>(reinterpret_cast<uintptr_t>(tex3));
    decomp::be32(self_ea + 0xA4u) = static_cast<u32>(reinterpret_cast<uintptr_t>(tex5));
    decomp::be32(self_ea + 0xB4u) = static_cast<u32>(reinterpret_cast<uintptr_t>(nml4_ptr));
    decomp::be32(self_ea + 0xB8u) = static_cast<u32>(reinterpret_cast<uintptr_t>(nml5_ptr));

    const u32 vtbl_ea = decomp::be32(self_ea + kTexQuadDecoVtblOff);
    const u32 alloc_lists = decomp::be32(vtbl_ea + kTexQuadDecoAllocListsSlot);
    decomp::call<void>(alloc_lists, self, kTexQuadDecoListCount);

    const f32 zero = decomp::bef32(kTexQuadDecoZeroFloatEa);
    for (u32 i = 0; i < kTexQuadDecoListCount; ++i)
    {
        const u32 pos_ea = bufferSlotEa_(self_ea, 0x40u, 0x44u, i, 0xCu);
        decomp::bef32(pos_ea) = zero;
        decomp::bef32(pos_ea + 4u) = zero;
        decomp::bef32(pos_ea + 8u) = zero;
        decomp::bef32(bufferSlotEa_(self_ea, 0x58u, 0x5Cu, i, 4u)) = zero;
        decomp::bef32(bufferSlotEa_(self_ea, 0x60u, 0x64u, i, 4u)) = zero;
        decomp::be32(bufferSlotEa_(self_ea, 0x70u, 0x74u, i, 4u)) = 0u;
        guestByte(self_ea + kTexQuadDecoFlagBytesOff + i, 0u);
    }

    guestByte(self_ea + 0xBCu, 0u);
    decomp::be32(self_ea + 0x30u) = kTexQuadDecoListCount;

    const u32 frame_sp = incoming_sp - kTexQuadDecoCreateFrame;
    const u32 state_ea = frame_sp + 8u;
    decomp::call<void>(kTexQuadDecoDrawStateCtor, guestPtr_(state_ea));
    guestByte(state_ea + 0x00u, 1u);
    guestByte(state_ea + 0x01u, 1u);
    decomp::be32(state_ea + 0x04u) = 3u;
    decomp::be32(state_ea + 0x08u) = 2u;
    guestByte(state_ea + 0x0Cu, 1u);
    decomp::be32(state_ea + 0x14u) = 4u;
    decomp::be32(state_ea + 0x1Cu) = 5u;
    decomp::be32(state_ea + 0x3Cu) = 6u;
    decomp::bef32(state_ea + 0x40u) = decomp::bef32(kTexQuadDecoStateFloatEa);
    decomp::call<void>(
        kTexQuadDecoApplyDrawState,
        guestPtr_(decomp::be32(kTexQuadDecoDrawMgrEa)),
        guestPtr_(state_ea),
        5u);
    return 1u;
}

// Constructs one 0x14-byte gust slot. A null this allocates 0x14 bytes
// through operator new at 0x029F1594 and returns null when that allocation
// fails. If the object pointer is still null it allocates a 0xC-byte
// member through the same operator new without storing the result. Makes
// no field writes. Bg::Bg uses this as the array element constructor for
// the 40 gust slots at this+0x38E4.
// Address: 0x0268BB38
void* sub_0268BB38(void* self)
{
    u32 obj_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(self));
    if (obj_ea == 0u)
    {
        obj_ea = decomp::call<u32>(kOperatorNew, kGustBytes);
        if (obj_ea == 0u)
            return nullptr;
    }
    if (obj_ea == 0u)
        decomp::call<void>(kOperatorNew, 0x0Cu);
    return reinterpret_cast<void*>(static_cast<uintptr_t>(obj_ea));
}

// Address: 0x02684480
Bg::Bg()
{
    uintptr_t obj = static_cast<uintptr_t>(decomp::guest_gpr(3));
    if (obj == 0)
    {
        obj = reinterpret_cast<uintptr_t>(decomp::call<void*>(kOperatorNew, kBgObjectBytes));
        if (obj == 0)
            return;
    }

    const u32 self_ea = static_cast<u32>(obj);
    const f32 wave_seed = decomp::bef32(kWaveSeedEa);
    decomp::be32(self_ea + kBgVtblOff) = kBgVtblEa;
    decomp::bef32(self_ea + 0x18u) = wave_seed;
    guestByte(self_ea + 0x281Cu, 0u);
    decomp::be32(self_ea + 0x2820u) = 0u;
    decomp::bef32(self_ea + 0x14u) = wave_seed;
    guestByte(self_ea + 0x281Du, 0u);
    decomp::be32(self_ea + 0x10u) = 0u;

    maybeConstructNodePool_(self_ea, kNodePoolOff0, kNodePoolBytes48, 48u);
    maybeConstructNodePool_(self_ea, kNodePoolOff1, kNodePoolBytes48, 48u);
    maybeConstructNodePool_(self_ea, kNodePoolOff2, kNodePoolBytes4, 4u);

    decomp::call<void>(
        kArrayConstruct,
        reinterpret_cast<void*>(static_cast<uintptr_t>(self_ea + kFlowerIndexWordsOff)),
        100u,
        4u,
        reinterpret_cast<void*>(static_cast<uintptr_t>(kFlowerIndexWordCtor)));
    decomp::call<void>(
        kArrayConstruct,
        reinterpret_cast<void*>(static_cast<uintptr_t>(self_ea + kGustOff)),
        kGustCount,
        kGustBytes,
        reinterpret_cast<void*>(static_cast<uintptr_t>(kGustCtor)));

    const u32 bg_deco_ea = self_ea + kBgDecoOff;
    for (u32 i = 0; i < kTexQuadDecoCount; ++i)
        constructTexQuadDeco_(bg_deco_ea + i * kTexQuadDecoBytes);

    for (u32 i = 0; i < kBgDecoTextureDataCount; ++i)
        constructTextureData_(bg_deco_ea + kBgDecoTextureDataOff + i * kTextureDataBytes);

    if (bg_deco_ea + kBgDecoTailAllocOff0 == 0u)
        decomp::call<void>(kOperatorNew, 0x30u);
    if (bg_deco_ea + kBgDecoTailAllocOff1 == 0u)
        decomp::call<void>(kOperatorNew, 0x0Cu);

    constructTextureData_(self_ea + kPostDecoTextureDataOff);
    constructTextureData_(self_ea + kPostDecoTextureDataOff + 0x9Cu);
    constructTextureData_(self_ea + kPostDecoTextureDataOff + 0x138u);
    constructTextureData_(self_ea + 0x7FFCu);
    constructTextureData_(self_ea + kHighBaseOff);
    constructTextureData_(self_ea + kHighBaseOff + 0x9Cu);
    constructTextureData_(self_ea + kHighBaseOff + 0x138u);
    constructTextureData_(self_ea + kHighBaseOff + 0x1D4u);
    constructTextureData_(self_ea + kHighBaseOff + 0x270u);

    constructTextureDataArray_(self_ea + kHighBaseOff + 0x310u, 12u);
    constructTextureDataArray_(self_ea + kHighBaseOff + 0xA64u, 3u);
    constructTextureDataArray_(self_ea + kHighBaseOff + 0xC3Cu, 1u);
    constructTextureDataArray_(self_ea + kHighBaseOff + 0xCDCu, 12u);
    constructTextureDataArray_(self_ea + kHighBaseOff + 0x1430u, 1u);
    constructTextureDataArray_(self_ea + kHighBaseOff + 0x14D4u, 5u);
    constructTextureDataArray_(self_ea + kHighBaseOff + 0x17E0u, 5u);

    const f32 gust_reset = decomp::bef32(kGustResetFloatEa);
    for (u32 i = 0; i < kGustCount; ++i)
    {
        const u32 gust_ea = self_ea + kGustOff + i * kGustBytes;
        guestByte(gust_ea + kGustTimerOff, 0u);
        decomp::bef32(gust_ea + 0x00u) = gust_reset;
        decomp::bef32(gust_ea + 0x04u) = gust_reset;
        decomp::bef32(gust_ea + 0x08u) = gust_reset;
        decomp::bef32(gust_ea + 0x0Cu) = gust_reset;
        guestByte(gust_ea + kGustTypeOff, 0u);
        guestByte(gust_ea + 0x12u, 0u);
    }

    for (u32 i = 0; i < kFlowerScratchCount; ++i)
    {
        const u32 pos_ea = self_ea + kFlowerPositionsBaseOff + 8u + i * 8u;
        decomp::bef32(pos_ea) = gust_reset;
        decomp::bef32(pos_ea + 4u) = gust_reset;
    }

    guestByte(self_ea + 0x3F8Eu, 0u);
    guestByte(self_ea + 0x3F8Du, 0u);
    guestByte(self_ea + 0x3F8Cu, 0u);
}
