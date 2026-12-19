#include <map/BgDeco.h>

namespace {

constexpr u32 kFrameSize = 0x118u;
constexpr u32 kSafeStringVtableEa = 0x100E4800u;
constexpr u32 kZeroFloatEa = 0x100E48BCu;

constexpr u32 kBgInstanceEa = 0x101DAB94u;
constexpr u32 kBgFlowerTypeOff = 0x3F8Cu;
constexpr u32 kResMgrInstanceEa = 0x101E7D94u;

constexpr u32 kLoadArchiveRes = 0x029D34A8u;
constexpr u32 kLoadTexture = 0x02500388u;
constexpr u32 kTexQuadDecoCreate = 0x02503ABCu;
constexpr u32 kSafeStringCtor = 0x0268BD10u;
constexpr u32 kSafeStringDtor = 0x0268BAA8u;
constexpr u32 kUpdateGrassAndFlowers = 0x02686428u;

constexpr u32 kFlowerRendererOff = 0x0000u;
constexpr u32 kFlowerStalkRendererOff = 0x0C78u;
constexpr u32 kGrassRendererOff = 0x18F0u;
constexpr u32 kButterflyRendererOff = 0x2568u;
constexpr u32 kResFileOff = 0x31E0u;
constexpr u32 kFlowerTex0Off = 0x31E4u;
constexpr u32 kFlowerTex1Off = 0x3280u;
constexpr u32 kFlowerTex2Off = 0x331Cu;
constexpr u32 kFlowerTex3Off = 0x33B8u;
constexpr u32 kFlowerTex4Off = 0x3454u;
constexpr u32 kFlowerStalkTexOff = 0x34F0u;
constexpr u32 kButterflyTexOff = 0x358Cu;
constexpr u32 kFlowerNmlOff = 0x3628u;
constexpr u32 kFlowerStalkNmlOff = 0x36C4u;
constexpr u32 kGrassNml0Off = 0x3760u;
constexpr u32 kGrassNml1Off = 0x37FCu;
constexpr u32 kGrassNml2Off = 0x3898u;
constexpr u32 kGrassNml3Off = 0x3934u;
constexpr u32 kGrassNml4Off = 0x39D0u;
constexpr u32 kGrassTex0Off = 0x3B08u;
constexpr u32 kGrassTex1Off = 0x3BA4u;
constexpr u32 kGrassTex2Off = 0x3C40u;
constexpr u32 kGrassTex3Off = 0x3CDCu;
constexpr u32 kGrassTex4Off = 0x3D78u;
constexpr u32 kSettingsCOff = 0x3E20u;
constexpr u32 kSettingsZero4Off = 0x3E1Cu;
constexpr u32 kSettings28Off = 0x3E3Cu;
constexpr u32 kSettings2COff = 0x3E40u;
constexpr u32 kSettings30Off = 0x3E44u;
constexpr u32 kSettings33Off = 0x3E47u;
constexpr u32 kSettings34Off = 0x3E48u;
constexpr u32 kSettings35Off = 0x3E49u;
constexpr u32 kSettings36Off = 0x3E4Au;
constexpr u32 kHasButterfliesOff = 0x3E4Bu;
constexpr u32 kHasBigFlowersOff = 0x3E88u;
constexpr u32 kSettings78Off = 0x3E8Cu;
constexpr u32 kFlowerTypeByteOff = 0x00BCu;
constexpr u32 kFlowerStalkTypeByteOff = 0x0D34u;
constexpr u32 kGrassTypeByteOff = 0x19ACu;
constexpr u32 kButterflyTypeByteOff = 0x2624u;
constexpr u32 kTextureCopyBytes = 0x98u;

constexpr u32 kNameObjHanaEa = 0x100E4AF4u;
constexpr u32 kPathObjHanaEa = 0x100E4B00u;
constexpr u32 kTexHana01Ea = 0x100E4B14u;
constexpr u32 kTexHana02Ea = 0x100E4B20u;
constexpr u32 kTexHana03Ea = 0x100E4B2Cu;
constexpr u32 kTexHanaNmlEa = 0x100E4B38u;
constexpr u32 kTexHanaKukiNmlEa = 0x100E4A88u;
constexpr u32 kTexHanaKukiEa = 0x100E4AB4u;
constexpr u32 kTexButterflyEa = 0x100E4AD8u;

constexpr u32 kNameObjHanaDaiEa = 0x100E4BC4u;
constexpr u32 kPathObjHanaDaiEa = 0x100E4BD8u;
constexpr u32 kTexHanaDai01Ea = 0x100E4BF8u;
constexpr u32 kTexHanaDai02Ea = 0x100E4C08u;
constexpr u32 kTexHanaDai03Ea = 0x100E4C18u;
constexpr u32 kTexHanaDaiNmlEa = 0x100E4C28u;
constexpr u32 kTexHanaDaiKukiNmlEa = 0x100E4A9Cu;
constexpr u32 kTexHanaDaiKukiEa = 0x100E4AC4u;
constexpr u32 kTexButterflyDaiEa = 0x100E4AE4u;

constexpr u32 kNameObjHanaKogenEa = 0x100E4B48u;
constexpr u32 kPathObjHanaKogenEa = 0x100E4B58u;
constexpr u32 kTexHanaKogen01Ea = 0x100E4B74u;
constexpr u32 kTexHanaKogen02Ea = 0x100E4B88u;
constexpr u32 kTexHanaKogen03Ea = 0x100E4B9Cu;
constexpr u32 kTexHanaKogenNmlEa = 0x100E4BB0u;
constexpr u32 kTexHanaKogenKukiNmlEa = 0x100E4A4Cu;
constexpr u32 kTexHanaKogenKukiEa = 0x100E4A74u;
constexpr u32 kTexButterflyKogenEa = 0x100E4A64u;

constexpr u32 kNameObjKusaEa = 0x100E4C3Cu;
constexpr u32 kPathObjKusaEa = 0x100E4C48u;
constexpr u32 kTexKusa01Ea = 0x100E4C5Cu;
constexpr u32 kTexKusa02Ea = 0x100E4C68u;
constexpr u32 kTexKusa03Ea = 0x100E4C74u;
constexpr u32 kTexKusa04Ea = 0x100E4C80u;
constexpr u32 kTexKusa05Ea = 0x100E4C8Cu;
constexpr u32 kTexKusa01NmlEa = 0x100E4C98u;
constexpr u32 kTexKusa02NmlEa = 0x100E4CA8u;
constexpr u32 kTexKusa03NmlEa = 0x100E4CB8u;
constexpr u32 kTexKusa04NmlEa = 0x100E4CC8u;
constexpr u32 kTexKusa05NmlEa = 0x100E4CD8u;

constexpr u32 kNameObjKusaChikaEa = 0x100E4CE8u;
constexpr u32 kPathObjKusaChikaEa = 0x100E4CF8u;
constexpr u32 kTexKusaChika01Ea = 0x100E4D14u;
constexpr u32 kTexKusaChika02Ea = 0x100E4D28u;
constexpr u32 kTexKusaChika03Ea = 0x100E4D3Cu;
constexpr u32 kTexKusaChika04Ea = 0x100E4D50u;
constexpr u32 kTexKusaChika05Ea = 0x100E4D64u;
constexpr u32 kTexKusaChika01NmlEa = 0x100E4D78u;
constexpr u32 kTexKusaChika02NmlEa = 0x100E4D90u;
constexpr u32 kTexKusaChika03NmlEa = 0x100E4DA8u;
constexpr u32 kTexKusaChika04NmlEa = 0x100E4DC0u;
constexpr u32 kTexKusaChika05NmlEa = 0x100E4DD8u;

constexpr u32 kNameObjKusaKogenEa = 0x100E4DF0u;
constexpr u32 kPathObjKusaKogenEa = 0x100E4E00u;
constexpr u32 kTexKusaKogen01Ea = 0x100E4E1Cu;
constexpr u32 kTexKusaKogen02Ea = 0x100E4E30u;
constexpr u32 kTexKusaKogen03Ea = 0x100E4E44u;
constexpr u32 kTexKusaKogen04Ea = 0x100E4E58u;
constexpr u32 kTexKusaKogen05Ea = 0x100E4E6Cu;
constexpr u32 kTexKusaKogen01NmlEa = 0x100E4E80u;
constexpr u32 kTexKusaKogen02NmlEa = 0x100E4E98u;
constexpr u32 kTexKusaKogen03NmlEa = 0x100E4EB0u;
constexpr u32 kTexKusaKogen04NmlEa = 0x100E4EC8u;
constexpr u32 kTexKusaKogen05NmlEa = 0x100E4EE0u;

constexpr u32 kNameObjKusaDaiEa = 0x100E4EF8u;
constexpr u32 kPathObjKusaDaiEa = 0x100E4F0Cu;
constexpr u32 kTexKusaDai01Ea = 0x100E4F2Cu;
constexpr u32 kTexKusaDai02Ea = 0x100E4F3Cu;
constexpr u32 kTexKusaDai03Ea = 0x100E4F4Cu;
constexpr u32 kTexKusaDai04Ea = 0x100E4F5Cu;
constexpr u32 kTexKusaDai05Ea = 0x100E4F6Cu;
constexpr u32 kTexKusaDai01NmlEa = 0x100E4F7Cu;
constexpr u32 kTexKusaDai02NmlEa = 0x100E4F90u;
constexpr u32 kTexKusaDai03NmlEa = 0x100E4FA4u;
constexpr u32 kTexKusaDai04NmlEa = 0x100E4FB8u;
constexpr u32 kTexKusaDai05NmlEa = 0x100E4FCCu;

u32 selfEa(const BgDeco* self)
{
    return static_cast<u32>(reinterpret_cast<uintptr_t>(self));
}

void* guestPtr(u32 ea)
{
    return reinterpret_cast<void*>(static_cast<uintptr_t>(ea));
}

u8 guestLoadByte(u32 ea)
{
    return *reinterpret_cast<const u8*>(static_cast<uintptr_t>(ea));
}

void guestByte(u32 ea, u8 value)
{
    *reinterpret_cast<u8*>(static_cast<uintptr_t>(ea)) = value;
}

void writeSafeString(u32 ea, u32 text_ea)
{
    decomp::be32(ea) = text_ea;
    decomp::be32(ea + 4u) = kSafeStringVtableEa;
}

void copyGuestWords(u32 dst, u32 src, u32 bytes)
{
    for (u32 off = 0; off < bytes; off += 4u)
        decomp::be32(dst + off) = decomp::be32(src + off);
}

void loadArchive(u32 key_ea, u32 path_ea)
{
    decomp::call<void>(
        kLoadArchiveRes,
        guestPtr(decomp::be32(kResMgrInstanceEa)),
        guestPtr(key_ea),
        guestPtr(path_ea),
        0u,
        1u);
}

void loadTexture(u32 archive_ea, u32 name_ea, u32 texture_ea, u32 res_ea)
{
    decomp::call<void>(
        kLoadTexture,
        guestPtr(archive_ea),
        guestPtr(name_ea),
        guestPtr(texture_ea),
        guestPtr(res_ea),
        0u);
}

void destroySafeString(u32 ea)
{
    decomp::call<void>(kSafeStringDtor, guestPtr(ea), 2u);
}

u32 constructSafeString(u32 ea, u32 text_ea)
{
    return decomp::call<u32>(kSafeStringCtor, guestPtr(ea), guestPtr(text_ea));
}

void createDeco(
    u32 renderer_ea,
    u32 tex1,
    u32 tex2,
    u32 tex3,
    u32 tex4,
    u32 tex5,
    u32 nml1,
    u32 nml2,
    u32 nml3,
    u32 nml4,
    u32 nml5)
{
    decomp::call<void>(
        kTexQuadDecoCreate,
        guestPtr(renderer_ea),
        guestPtr(tex1),
        guestPtr(tex2),
        guestPtr(tex3),
        guestPtr(tex4),
        guestPtr(tex5),
        guestPtr(nml1),
        guestPtr(nml2),
        guestPtr(nml3),
        guestPtr(nml4),
        guestPtr(nml5),
        3u,
        static_cast<u32>(-1));
}

void loadFlowerSet(
    u32 self_ea,
    u32 archive_ss,
    u32 name_ss,
    u32 archive_name_ea,
    u32 tex1_ea,
    u32 tex2_ea,
    u32 tex3_ea,
    u32 nml_ea,
    u32 stalk_nml_ea)
{
    writeSafeString(archive_ss, archive_name_ea);
    writeSafeString(name_ss, tex1_ea);
    loadTexture(archive_ss, name_ss, self_ea + kFlowerTex0Off, self_ea + kResFileOff);

    writeSafeString(archive_ss, archive_name_ea);
    writeSafeString(name_ss, tex2_ea);
    loadTexture(archive_ss, name_ss, self_ea + kFlowerTex1Off, self_ea + kResFileOff);

    writeSafeString(archive_ss, archive_name_ea);
    writeSafeString(name_ss, tex3_ea);
    loadTexture(archive_ss, name_ss, self_ea + kFlowerTex2Off, self_ea + kResFileOff);

    writeSafeString(archive_ss, archive_name_ea);
    writeSafeString(name_ss, nml_ea);
    loadTexture(archive_ss, name_ss, self_ea + kFlowerNmlOff, self_ea + kResFileOff);

    writeSafeString(archive_ss, archive_name_ea);
    writeSafeString(name_ss, stalk_nml_ea);
    loadTexture(archive_ss, name_ss, self_ea + kFlowerStalkNmlOff, self_ea + kResFileOff);

    copyGuestWords(self_ea + kFlowerTex3Off, self_ea + kFlowerTex0Off, kTextureCopyBytes);
    copyGuestWords(self_ea + kFlowerTex4Off, self_ea + kFlowerTex1Off, kTextureCopyBytes);

    createDeco(
        self_ea + kFlowerRendererOff,
        self_ea + kFlowerTex0Off,
        self_ea + kFlowerTex1Off,
        self_ea + kFlowerTex2Off,
        self_ea + kFlowerTex3Off,
        self_ea + kFlowerTex4Off,
        self_ea + kFlowerNmlOff,
        self_ea + kFlowerNmlOff,
        self_ea + kFlowerNmlOff,
        self_ea + kFlowerNmlOff,
        self_ea + kFlowerNmlOff);
}

void loadFlowerStalk(
    u32 self_ea,
    u32 archive_ss,
    u32 name_ss,
    u32 archive_name_ea,
    u32 stalk_ea)
{
    writeSafeString(archive_ss, archive_name_ea);
    writeSafeString(name_ss, stalk_ea);
    loadTexture(archive_ss, name_ss, self_ea + kFlowerStalkTexOff, self_ea + kResFileOff);

    createDeco(
        self_ea + kFlowerStalkRendererOff,
        self_ea + kFlowerStalkTexOff,
        self_ea + kFlowerStalkTexOff,
        self_ea + kFlowerStalkTexOff,
        self_ea + kFlowerStalkTexOff,
        self_ea + kFlowerStalkTexOff,
        self_ea + kFlowerStalkNmlOff,
        self_ea + kFlowerStalkNmlOff,
        self_ea + kFlowerStalkNmlOff,
        self_ea + kFlowerStalkNmlOff,
        self_ea + kFlowerStalkNmlOff);

    decomp::be32(self_ea + kSettings28Off) = 0u;
    guestByte(self_ea + kFlowerTypeByteOff, 2u);
    guestByte(self_ea + kFlowerStalkTypeByteOff, 1u);
}

void loadGrassInline(
    u32 self_ea,
    u32 name_ss,
    u32 archive_ss,
    u32 archive_name_ea,
    u32 path_ea,
    const u32* tex_eas)
{
    writeSafeString(name_ss, archive_name_ea);
    writeSafeString(archive_ss, path_ea);
    loadArchive(name_ss, archive_ss);

    const u32 dest[10] = {
        self_ea + kGrassTex0Off,
        self_ea + kGrassTex1Off,
        self_ea + kGrassTex2Off,
        self_ea + kGrassTex3Off,
        self_ea + kGrassTex4Off,
        self_ea + kGrassNml0Off,
        self_ea + kGrassNml1Off,
        self_ea + kGrassNml2Off,
        self_ea + kGrassNml3Off,
        self_ea + kGrassNml4Off,
    };
    for (u32 i = 0; i < 10u; ++i)
    {
        writeSafeString(archive_ss, archive_name_ea);
        writeSafeString(name_ss, tex_eas[i]);
        loadTexture(archive_ss, name_ss, dest[i], self_ea + kResFileOff);
    }
}

void loadGrassChika(u32 self_ea, u32 name_ss, u32 archive_ss)
{
    writeSafeString(name_ss, kNameObjKusaChikaEa);
    writeSafeString(archive_ss, kPathObjKusaChikaEa);
    loadArchive(name_ss, archive_ss);

    const u32 first_tex[6] = {
        kTexKusaChika01Ea,
        kTexKusaChika02Ea,
        kTexKusaChika03Ea,
        kTexKusaChika04Ea,
        kTexKusaChika05Ea,
        kTexKusaChika01NmlEa,
    };
    const u32 first_dest[6] = {
        self_ea + kGrassTex0Off,
        self_ea + kGrassTex1Off,
        self_ea + kGrassTex2Off,
        self_ea + kGrassTex3Off,
        self_ea + kGrassTex4Off,
        self_ea + kGrassNml0Off,
    };
    for (u32 i = 0; i < 6u; ++i)
    {
        writeSafeString(archive_ss, kNameObjKusaChikaEa);
        writeSafeString(name_ss, first_tex[i]);
        loadTexture(archive_ss, name_ss, first_dest[i], self_ea + kResFileOff);
    }

    const u32 rest_tex[4] = {
        kTexKusaChika02NmlEa,
        kTexKusaChika03NmlEa,
        kTexKusaChika04NmlEa,
        kTexKusaChika05NmlEa,
    };
    const u32 rest_dest[4] = {
        self_ea + kGrassNml1Off,
        self_ea + kGrassNml2Off,
        self_ea + kGrassNml3Off,
        self_ea + kGrassNml4Off,
    };
    for (u32 i = 0; i < 4u; ++i)
    {
        destroySafeString(name_ss);
        destroySafeString(archive_ss);
        const u32 name_ret = constructSafeString(name_ss, rest_tex[i]);
        const u32 archive_ret = constructSafeString(archive_ss, kNameObjKusaChikaEa);
        loadTexture(archive_ret, name_ret, rest_dest[i], self_ea + kResFileOff);
    }

    destroySafeString(name_ss);
    destroySafeString(archive_ss);
}

void loadGrassCtor(
    u32 self_ea,
    u32 name_ss,
    u32 archive_ss,
    u32 archive_name_ea,
    u32 path_ea,
    const u32* tex_eas)
{
    const u32 key_ret = constructSafeString(name_ss, archive_name_ea);
    const u32 path_ret = constructSafeString(archive_ss, path_ea);
    loadArchive(key_ret, path_ret);
    destroySafeString(archive_ss);
    destroySafeString(name_ss);

    const u32 dest[10] = {
        self_ea + kGrassTex0Off,
        self_ea + kGrassTex1Off,
        self_ea + kGrassTex2Off,
        self_ea + kGrassTex3Off,
        self_ea + kGrassTex4Off,
        self_ea + kGrassNml0Off,
        self_ea + kGrassNml1Off,
        self_ea + kGrassNml2Off,
        self_ea + kGrassNml3Off,
        self_ea + kGrassNml4Off,
    };
    for (u32 i = 0; i < 10u; ++i)
    {
        const u32 name_ret = constructSafeString(name_ss, tex_eas[i]);
        const u32 archive_ret = constructSafeString(archive_ss, archive_name_ea);
        loadTexture(archive_ret, name_ret, dest[i], self_ea + kResFileOff);
        destroySafeString(name_ss);
        destroySafeString(archive_ss);
    }
}

void loadGrassDai(u32 self_ea, u32 name_ss, u32 archive_ss)
{
    const u32 key_ret = constructSafeString(name_ss, kNameObjKusaDaiEa);
    const u32 path_ret = constructSafeString(archive_ss, kPathObjKusaDaiEa);
    loadArchive(key_ret, path_ret);
    destroySafeString(archive_ss);
    destroySafeString(name_ss);

    const u32 first_tex[8] = {
        kTexKusaDai01Ea,
        kTexKusaDai02Ea,
        kTexKusaDai03Ea,
        kTexKusaDai04Ea,
        kTexKusaDai05Ea,
        kTexKusaDai01NmlEa,
        kTexKusaDai02NmlEa,
        kTexKusaDai03NmlEa,
    };
    const u32 first_dest[8] = {
        self_ea + kGrassTex0Off,
        self_ea + kGrassTex1Off,
        self_ea + kGrassTex2Off,
        self_ea + kGrassTex3Off,
        self_ea + kGrassTex4Off,
        self_ea + kGrassNml0Off,
        self_ea + kGrassNml1Off,
        self_ea + kGrassNml2Off,
    };
    for (u32 i = 0; i < 8u; ++i)
    {
        const u32 name_ret = constructSafeString(name_ss, first_tex[i]);
        const u32 archive_ret = constructSafeString(archive_ss, kNameObjKusaDaiEa);
        loadTexture(archive_ret, name_ret, first_dest[i], self_ea + kResFileOff);
        destroySafeString(name_ss);
        destroySafeString(archive_ss);
    }

    writeSafeString(archive_ss, kNameObjKusaDaiEa);
    const u32 nml3_name = constructSafeString(name_ss, kTexKusaDai04NmlEa);
    loadTexture(archive_ss, nml3_name, self_ea + kGrassNml3Off, self_ea + kResFileOff);

    const u32 nml4_name = constructSafeString(name_ss, kTexKusaDai05NmlEa);
    const u32 nml4_archive = constructSafeString(archive_ss, kNameObjKusaDaiEa);
    loadTexture(nml4_archive, nml4_name, self_ea + kGrassNml4Off, self_ea + kResFileOff);
}

void createGrass(u32 self_ea)
{
    createDeco(
        self_ea + kGrassRendererOff,
        self_ea + kGrassTex0Off,
        self_ea + kGrassTex1Off,
        self_ea + kGrassTex2Off,
        self_ea + kGrassTex3Off,
        self_ea + kGrassTex4Off,
        self_ea + kGrassNml0Off,
        self_ea + kGrassNml1Off,
        self_ea + kGrassNml2Off,
        self_ea + kGrassNml3Off,
        self_ea + kGrassNml4Off);
    guestByte(self_ea + kGrassTypeByteOff, 0u);
}

void loadButterflyInline(
    u32 self_ea,
    u32 archive_ss,
    u32 name_ss,
    u32 archive_name_ea,
    u32 tex_ea)
{
    writeSafeString(archive_ss, archive_name_ea);
    writeSafeString(name_ss, tex_ea);
    loadTexture(archive_ss, name_ss, self_ea + kButterflyTexOff, self_ea + kResFileOff);
}

void finishButterflies(u32 self_ea)
{
    createDeco(
        self_ea + kButterflyRendererOff,
        self_ea + kButterflyTexOff,
        self_ea + kButterflyTexOff,
        self_ea + kButterflyTexOff,
        self_ea + kButterflyTexOff,
        self_ea + kButterflyTexOff,
        self_ea + kGrassNml0Off,
        self_ea + kGrassNml1Off,
        self_ea + kGrassNml2Off,
        self_ea + kGrassNml3Off,
        self_ea + kGrassNml4Off);
    guestByte(self_ea + kButterflyTypeByteOff, 3u);
    guestByte(self_ea + kSettings34Off, 0u);
    decomp::be32(self_ea + kSettings2COff) = 0u;
    decomp::call<void>(kUpdateGrassAndFlowers, guestPtr(self_ea), 1u);
}

}  // namespace

// Address: 0x0268A038
void BgDeco::initialize()
{
    const u32 self_ea = selfEa(this);
    const u32 frame_sp = decomp::guest_gpr(1) - kFrameSize;

    guestByte(self_ea + kSettings36Off, 0u);
    decomp::bef32(self_ea + kSettingsCOff) = decomp::bef32(kZeroFloatEa);
    decomp::be32(self_ea + kSettings78Off) = 0u;
    decomp::be32(self_ea + kResFileOff) = 0u;
    guestByte(self_ea + kSettings35Off, 0u);
    guestByte(self_ea + kSettings33Off, 0u);
    guestByte(self_ea + kHasBigFlowersOff, 0u);
    guestByte(self_ea + kHasButterfliesOff, 1u);
    decomp::be16(self_ea + kSettings30Off) = 0u;
    for (u32 i = 0; i < 4u; ++i)
        guestByte(self_ea + kSettingsZero4Off + i, 0u);

    const u8 flower_type = guestLoadByte(decomp::be32(kBgInstanceEa) + kBgFlowerTypeOff);
    s32 variant = 0;

    if (flower_type < 3u)
    {
        if (flower_type == 1u)
        {
            variant = 1;
            const u32 key_ea = frame_sp + 0x7Cu;
            const u32 path_ea = frame_sp + 0x84u;
            writeSafeString(key_ea, kNameObjHanaDaiEa);
            writeSafeString(path_ea, kPathObjHanaDaiEa);
            loadArchive(key_ea, path_ea);
            loadFlowerSet(
                self_ea,
                path_ea,
                key_ea,
                kNameObjHanaDaiEa,
                kTexHanaDai01Ea,
                kTexHanaDai02Ea,
                kTexHanaDai03Ea,
                kTexHanaDaiNmlEa,
                kTexHanaDaiKukiNmlEa);
        }
        else if (flower_type == 2u)
        {
            guestByte(self_ea + kHasBigFlowersOff, 1u);
            variant = 2;
            const u32 key_ea = frame_sp + 0x7Cu;
            const u32 path_ea = frame_sp + 0x84u;
            writeSafeString(key_ea, kNameObjHanaDaiEa);
            writeSafeString(path_ea, kPathObjHanaDaiEa);
            loadArchive(key_ea, path_ea);
            loadFlowerSet(
                self_ea,
                path_ea,
                key_ea,
                kNameObjHanaDaiEa,
                kTexHanaDai01Ea,
                kTexHanaDai02Ea,
                kTexHanaDai03Ea,
                kTexHanaDaiNmlEa,
                kTexHanaDaiKukiNmlEa);
        }
        else
        {
            const u32 key_ea = frame_sp + 0x5Cu;
            const u32 path_ea = frame_sp + 0x64u;
            writeSafeString(key_ea, kNameObjHanaEa);
            writeSafeString(path_ea, kPathObjHanaEa);
            loadArchive(key_ea, path_ea);
            loadFlowerSet(
                self_ea,
                path_ea,
                key_ea,
                kNameObjHanaEa,
                kTexHana01Ea,
                kTexHana02Ea,
                kTexHana03Ea,
                kTexHanaNmlEa,
                kTexHanaKukiNmlEa);
        }
    }
    else if (flower_type == 3u)
    {
        variant = 3;
        const u32 key_ea = frame_sp + 0x5Cu;
        const u32 path_ea = frame_sp + 0x64u;
        writeSafeString(key_ea, kNameObjHanaEa);
        writeSafeString(path_ea, kPathObjHanaEa);
        loadArchive(key_ea, path_ea);
        loadFlowerSet(
            self_ea,
            path_ea,
            key_ea,
            kNameObjHanaEa,
            kTexHana01Ea,
            kTexHana02Ea,
            kTexHana03Ea,
            kTexHanaNmlEa,
            kTexHanaKukiNmlEa);
    }
    else if (flower_type == 4u || flower_type == 5u)
    {
        if (flower_type == 5u)
            guestByte(self_ea + kHasButterfliesOff, 0u);
        variant = 4;
        const u32 key_ea = frame_sp + 0x6Cu;
        const u32 path_ea = frame_sp + 0x74u;
        writeSafeString(key_ea, kNameObjHanaKogenEa);
        writeSafeString(path_ea, kPathObjHanaKogenEa);
        loadArchive(key_ea, path_ea);
        loadFlowerSet(
            self_ea,
            path_ea,
            key_ea,
            kNameObjHanaKogenEa,
            kTexHanaKogen01Ea,
            kTexHanaKogen02Ea,
            kTexHanaKogen03Ea,
            kTexHanaKogenNmlEa,
            kTexHanaKogenKukiNmlEa);
    }
    else
    {
        const u32 key_ea = frame_sp + 0x5Cu;
        const u32 path_ea = frame_sp + 0x64u;
        writeSafeString(key_ea, kNameObjHanaEa);
        writeSafeString(path_ea, kPathObjHanaEa);
        loadArchive(key_ea, path_ea);
        loadFlowerSet(
            self_ea,
            path_ea,
            key_ea,
            kNameObjHanaEa,
            kTexHana01Ea,
            kTexHana02Ea,
            kTexHana03Ea,
            kTexHanaNmlEa,
            kTexHanaKukiNmlEa);
    }

    if (variant == 0 || variant == 3)
    {
        loadFlowerStalk(
            self_ea,
            frame_sp + 0x8Cu,
            frame_sp + 0x94u,
            kNameObjHanaEa,
            kTexHanaKukiEa);
    }
    else if (variant == 4)
    {
        loadFlowerStalk(
            self_ea,
            frame_sp + 0x9Cu,
            frame_sp + 0xA4u,
            kNameObjHanaKogenEa,
            kTexHanaKogenKukiEa);
    }
    else
    {
        loadFlowerStalk(
            self_ea,
            frame_sp + 0xACu,
            frame_sp + 0xB4u,
            kNameObjHanaDaiEa,
            kTexHanaDaiKukiEa);
    }

    if (variant == 0)
    {
        const u32 tex_eas[10] = {
            kTexKusa01Ea, kTexKusa02Ea, kTexKusa03Ea, kTexKusa04Ea, kTexKusa05Ea,
            kTexKusa01NmlEa, kTexKusa02NmlEa, kTexKusa03NmlEa, kTexKusa04NmlEa, kTexKusa05NmlEa,
        };
        loadGrassInline(
            self_ea,
            frame_sp + 0x1Cu,
            frame_sp + 0x24u,
            kNameObjKusaEa,
            kPathObjKusaEa,
            tex_eas);
    }
    else if (variant == 3)
    {
        loadGrassChika(self_ea, frame_sp + 0x2Cu, frame_sp + 0x34u);
    }
    else if (variant == 4)
    {
        const u32 tex_eas[10] = {
            kTexKusaKogen01Ea, kTexKusaKogen02Ea, kTexKusaKogen03Ea, kTexKusaKogen04Ea, kTexKusaKogen05Ea,
            kTexKusaKogen01NmlEa, kTexKusaKogen02NmlEa, kTexKusaKogen03NmlEa, kTexKusaKogen04NmlEa, kTexKusaKogen05NmlEa,
        };
        loadGrassCtor(
            self_ea,
            frame_sp + 0x3Cu,
            frame_sp + 0x44u,
            kNameObjKusaKogenEa,
            kPathObjKusaKogenEa,
            tex_eas);
    }
    else
    {
        loadGrassDai(self_ea, frame_sp + 0x54u, frame_sp + 0x4Cu);
    }

    createGrass(self_ea);

    if (variant == 0 || variant == 3)
    {
        loadButterflyInline(
            self_ea,
            frame_sp + 0xBCu,
            frame_sp + 0xC4u,
            kNameObjHanaEa,
            kTexButterflyEa);
    }
    else if (variant == 4)
    {
        loadButterflyInline(
            self_ea,
            frame_sp + 0xCCu,
            frame_sp + 0xD4u,
            kNameObjHanaKogenEa,
            kTexButterflyKogenEa);
    }
    else
    {
        const u32 archive_ss = constructSafeString(frame_sp + 0xDCu, kNameObjHanaDaiEa);
        const u32 name_ss = constructSafeString(frame_sp + 0xE4u, kTexButterflyDaiEa);
        loadTexture(archive_ss, name_ss, self_ea + kButterflyTexOff, self_ea + kResFileOff);
    }

    finishButterflies(self_ea);
}
