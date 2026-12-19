#pragma once

#include <map/BgDeco.h>
#include <collision/BgUnitCode.h>
#include <utility/Direction.h>

#include <heap/seadDisposer.h>
#include <math/seadVector.h>

class Bg
{
    // Returns the Bg singleton, constructing it on first use from heap.
    // Live guest slots: sInstance 0x101DAB94 and
    // SingletonDisposer_::sStaticDisposer 0x101DAB98. A null slot allocates
    // 0x9B88 bytes, constructs the disposer (vtable 0x100E4FF0), then runs
    // Bg::Bg at 0x02684480. AreaTask::prepare calls this.
    // createInstance() Address: 0x02684EF0
    // sInstance        Address: 0x101DAB94
    // SingletonDisposer_::sStaticDisposer Address: 0x101DAB98
    // SingletonDisposer_::vtbl Address: 0x100E4FF0
    // Bg::createInstance is declared by SEAD_SINGLETON_DISPOSER.
    SEAD_SINGLETON_DISPOSER(Bg)

public:
    struct DecorationInfo
    {
        sead::Vector3f pos;
        union
        {
            struct
            {
                u8 _c;
                u8 _d;
                u8 _e;
            } grass_settings;

            struct
            {
                u8 color;
                u8 index;
                u8 _e;
            } flower_settings;

            struct
            {
                u8 _c;
                u8 index;
                u8 _e;
            } butterfly_settings;
        };
    };

    enum GustType : u8
    {
        cGustType_Invalid   = 0,
        cGustType_1         = 1,
        cGustType_2         = 2,
        cGustType_Spin      = 3,
        cGustType_Run       = 4
    };
    static_assert(sizeof(GustType) == 1, "Bg::GustType size mismatch");

    struct Gust
    {
        sead::Vector3f pos;
        f32 radius;
        u8 _11;
        s8 direction;
    };
    static_assert(sizeof(Gust) == 0x14, "Bg::Gust size mismatch");

    enum WaveType : u8
    {
        cWaveType_None      = 0,
        cWaveType_Lava      = 1,
        cWaveType_Water     = 2,
        cWaveType_Poison    = 3,
        cWaveType_Quicksand = 4
    };

public:
    // Constructs the Bg singleton. A null this allocates 0x9B88 bytes and
    // returns without constructing when that allocation fails. Writes the Bg
    // vtable, seeds the wave floats, builds the three embedded node pools,
    // default-constructs the flower-index words and gust slots, constructs
    // the four TexQuadDeco renderers and the TextureData slots, then clears
    // gusts, flower positions, and flower flags. Bg::createInstance calls
    // this after it allocates the singleton.
    // Address: 0x02684480
    Bg();
    // Address: 0x0268BB9C
    virtual ~Bg();

    // Address: 0x02684F74
    static u16* getUnit(u16 x, u16 y, u32 file, u8 layer, s32* block_idx = nullptr);
    // Address: 0x02685000
    static u16* getUnitCurrentCdFile(u16 x, u16 y, u8 layer, s32* block_idx = nullptr);

    // Address: 0x026850F0
    u64 getBgCheckData(u16 x, u16 y, u8 layer, bool with_p_sw = true);  // See BgUnitCode
    u64 getBgCheckData(f32 x, f32 y, u8 layer, bool with_p_sw = true)   // ^^^
    {
        return getBgCheckData(u16(x), u16(-y), layer, with_p_sw);
    }

    BgUnitCode::HitType getUnitHitType(u16 x, u16 y, u8 layer);
    BgUnitCode::HitType getUnitHitType(f32 x, f32 y, u8 layer)
    {
        return getUnitHitType(u16(x), u16(-y), layer);
    }

    BgUnitCode::Type getUnitType(u16 x, u16 y, u8 layer);
    BgUnitCode::Type getUnitType(f32 x, f32 y, u8 layer)
    {
        return getUnitType(u16(x), u16(-y), layer);
    }

    BgUnitCode::TypeInfo getUnitTypeInfo(u16 x, u16 y, u8 layer);
    BgUnitCode::TypeInfo getUnitTypeInfo(f32 x, f32 y, u8 layer)
    {
        return getUnitTypeInfo(u16(x), u16(-y), layer);
    }

    // Address: 0x0268ED74
    static u32 remapUnitProbe_(u32 cell_value, u32 out_index_ea);

    // Address: 0x02685288
    void fillRefreshUnitCellScratch_(
        u16 x, u16 y, u8 layer, void* out_first, void* out_second, void* out_index);

    // Address: 0x02685310
    void refreshUnitCell_(u16 x, u16 y, u8 layer);

    // Address: 0x026953B0
    static u16 encodeUnitCode_(u32 unit_index);

    // Address: 0x02695984
    static u16 lookupRefreshUnitNibbleHalfword_(u32 x_nibble_key);

    // Address: 0x02685378
    void setUnit(u16 x, u16 y, u32 file, u8 layer, u16 unit);
    // Address: 0x026854A8
    void setUnitCurrentCdFile(u16 x, u16 y, u8 layer, u16 unit);

    // Address: 0x0268B71C
    void setWaterInWave(const sead::Vector2f& pos, u8 wave_scale);

    // Address: 0x0268B8E4
    u8 getNextFlowerIndex();

    // Address: 0x0268B964
    void registerGrass(f32 x, f32 y, f32 z, u8, u8 index, u8);

    // Address: 0x0268B96C
    void registerFlower(f32 x, f32 y, f32 z, u8 color, u8 index, u8);

    // Negates y and tail-calls Bg::sub_02685878 to place a butterfly.
    // Address: 0x02685914
    void registerButterfly(f32 x, f32 y, f32 z, u8, u8 index, u8);

    // Address: 0x0268B974
    void updateFlower(f32 x, f32 y, u8 index, bool enabled);

    // Address: 0x0268B908
    void deleteFlower(u8 index);

    // Address: 0x02686080
    void registerGust(GustType type, const sead::Vector3f& pos, u8, s8 direction);

    /**
     * @brief Checks for gusts of wind caused by players affecting grass/flowers.
     * @return @c 0 for nothing, otherwise @c -1 or @c 1 for left and right respectively.
     * @par Address: 0x02685FB0
     */
    s8 checkGust(GustType type, const sead::Vector3f& pos, f32* dist);

    // Address: 0x026854C0
    u32 FUN_026854c0(u16, u16, u8 layer, bool);

    f32 getWaveSurfaceX(s32 index) const
    {
        return mWaveSurfaceX[index];
    }

    f32 getWaveSurfaceY(s32 index) const
    {
        return mWaveSurfaceY[index];
    }

    DecorationInfo& getGrassDecorationInfo(u32 index)
    {
        return mGrassDecorationInfo[index];
    }

    DecorationInfo& getFlowerDecorationInfo(u32 index)
    {
        return mFlowerDecorationInfo[index];
    }

    DecorationInfo& getButterflyDecorationInfo(u32 index)
    {
        return mButterflyDecorationInfo[index];
    }

    u32 getFlowerCount() const
    {
        return mFlowerNo;
    }

    u8 getFlowerType() const
    {
        return mFlowerType;
    }

    void setFlowerType(u8 type)
    {
        mFlowerType = type;
    }

    BgDeco& getBgDeco()
    {
        return mBgDeco;
    }

    bool getHasLavaWaves() const
    {
        return mHasLavaWaves;
    }

    void setHasLavaWaves(u8 has_waves)
    {
        mHasLavaWaves = has_waves;
    }

    bool getHasLiquid() const
    {
        return mHasLiquid;
    }

    void setHasLiquid(bool has_liquid)
    {
        mHasLiquid = has_liquid;
    }

    // Current-file unit type at (x, y) on `layer`: calls 0x02685018 with remap
    // enabled, returns 0xFFFF when that lookup misses, otherwise the low 10 bits
    // of the unit code. `this` is unused. ActorCreateMgr area-enter tails call this.
    // Address: 0x02685078
    u32 sub_02685078(u16 x, u16 y, u8 layer);

    // Current-file unit halfword at tile (x, y) on `layer`. Calls
    // getUnitCurrentCdFile with a null block index and returns 0xFFFF when that
    // pointer is null; otherwise returns the cell halfword, remapped through
    // 0x0268EEF0 when `remap` is nonzero. Used by sub_02685078.
    // Address: 0x02685018
    static u32 sub_02685018(u16 x, u16 y, u8 layer, u32 remap);

    // Area-enter init: sets up unit tables, resets wave surfaces, clears flower
    // scratch, allocates decoration buffers, and zeros trailing flags.
    // AreaTask::prepare calls this on Bg::sInstance.
    // Address: 0x02685D44
    void initArea();

    // Allocates the 0x2000-byte bg-check unit table at this+0x10. For each of
    // four layers, loads BG_chk/d_bgchk_<meta>.bin when the layer name is
    // non-empty and writes 256 endian-converted 8-byte records. Bg::initArea
    // calls this first.
    // Address: 0x02685594
    void setupUnitTables_();

    // Walks the 40 gust slots at this+0x38E4. A slot whose timer byte at +0x11
    // is nonzero has that timer decremented; a slot whose timer is already 0
    // has position and radius set to the 0.0 constant at 0x100E48BC and its
    // type byte at +0x10 cleared. Bg::setupDecorations_ calls this after
    // allocating the decoration buffers.
    // Address: 0x026856E0
    void sub_026856E0();

    // Finds the first grass decoration slot whose type byte at +0xC is 0xFF
    // or 0xFE among the 256 entries in the buffer at this+0x38D4, then writes
    // position (x+8, -(y+16), z) and the three setting bytes. Returns without
    // writing when every slot is occupied. Bg::setupDecorations_ calls this
    // to place grass; Bg::registerGrass negates y and tail-calls this body.
    // Address: 0x02685740
    void sub_02685740(f32 x, f32 y, f32 z, u8, u8 index, u8);

    // Finds the first flower decoration slot whose type byte at +0xC is 0xFF
    // or 0xFE among the 256 entries in the buffer at this+0x38D8, then writes
    // position (x+8, -(y+16), z) and the three setting bytes. Returns without
    // writing when every slot is occupied. Bg::setupDecorations_ calls this
    // to place flowers; Bg::registerFlower negates y and tail-calls this body.
    // Address: 0x026857DC
    void sub_026857DC(f32 x, f32 y, f32 z, u8, u8 index, u8);

    // Finds the first butterfly decoration slot whose type byte at +0xC is 0xFF
    // or 0xFE among the 256 entries in the buffer at this+0x38DC, then writes
    // position (x+8, -(y+16), z) and the three setting bytes. Returns without
    // writing when every slot is occupied. Bg::setupDecorations_ places
    // butterflies through Bg::registerButterfly, which negates y and branches
    // to this body.
    // Address: 0x02685878
    void sub_02685878(f32 x, f32 y, f32 z, u8, u8 index, u8);

    // Allocates the grass, flower, and butterfly decoration buffers, resets
    // gust slots and flower scratch, then walks the current area tile box and
    // registers grass, flowers, and occasional butterflies from layer-0 unit
    // types. Bg::initArea calls this after the wave and flower clears.
    // Address: 0x0268591C
    void setupDecorations_();

    // After MapActor area-enter, AreaTask::prepare calls this on Bg::sInstance.
    // Tail-calls BgDeco::initialize on the decoration object at this+0x3F90.
    // Address: 0x0268B674
    void sub_0268B674();

private:
    u32             _10;
    f32             _14;
    f32             _18;
    f32             mWaveSurfaceX[1280];
    f32             mWaveSurfaceY[1280];
    union
    {
        bool     mHasLavaWaves;
        WaveType mWaveType;
    };
    bool            mHasLiquid;
    u32             _2820;
    u8              _2824[0x558];
    u8              _2d7c[0x558];
    u8              _32d4[0x88];
    u8              _335c[800];
    u8              _367c[100];
    u8              _36e0[100];
    u32             _3744[100];
    DecorationInfo* mGrassDecorationInfo;
    DecorationInfo* mFlowerDecorationInfo;
    DecorationInfo* mButterflyDecorationInfo;
    u32             mFlowerNo;
    Gust            mGust[40];
    sead::Vector2f  mFlowerPositions[100];
    u8              _3f24[100];
    u32             _3f88;
    u8              mFlowerType;
    bool            mHasFlowers;
    BgDeco          mBgDeco;
    u8              _7e20[0x1D64];
};
static_assert(sizeof(Bg) == 0x9B88, "Bg size mismatch");

// Constructs one 4-byte flower-index word. A null this allocates 4 bytes
// through operator new at 0x029F1594; when the resulting pointer is
// non-null it stores 0 into that word. Bg::Bg uses this as the array
// element constructor for the 100 words at this+0x3744.
// Address: 0x0268BAD0
void* sub_0268BAD0(void* self);

// Constructs one 0xC-byte object. A null this allocates 0xC bytes
// through operator new at 0x029F1594 and returns the resulting pointer.
// A non-null this is returned unchanged. Makes no field writes.
// BgDeco::updateGrassAndFlowers uses this as the array-construct
// element constructor for four 0xC-byte stack slots.
// Address: 0x0268BB0C
void* sub_0268BB0C(void* self);

// Constructs an 8-byte SafeString from a text pointer. A null this
// allocates 8 bytes through operator new at 0x029F1594. When the
// object pointer is non-null it stores the text pointer at +0 and
// vtable 0x100E4800 at +4. BgDecoInit uses this to construct
// decoration resource names.
// Address: 0x0268BD10
void* sub_0268BD10(void* self, void* text);

// SafeString deleting destructor. A null this returns immediately.
// When destroy-flag bit 0 is clear it returns without freeing. Otherwise
// it tail-calls heap free at 0x029F1748. The complete destructor is empty
// because SafeString has no owned members. BgDecoInit calls this with
// flag 2 on decoration resource names. Nested heap free stays as
// decomp::call.
// Address: 0x0268BAA8
void sub_0268BAA8(void* self, u32 destroy_flag);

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
    s32 mode);

// Constructs one 0x14-byte gust slot. A null this allocates 0x14 bytes
// through operator new at 0x029F1594 and returns null when that allocation
// fails. If the object pointer is still null it allocates a 0xC-byte
// member through the same operator new without storing the result. Makes
// no field writes. Bg::Bg uses this as the array element constructor for
// the 40 gust slots at this+0x38E4.
// Address: 0x0268BB38
void* sub_0268BB38(void* self);
