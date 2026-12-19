#pragma once

#include <graphics/RenderObjRenderMgr.h>

#include <common/aglRenderBuffer.h>
#include <common/aglRenderTarget.h>
#include <container/seadSafeArray.h>
#include <heap/seadDisposer.h>
#include <utility/aglDebugTexturePage.h>

class BgTexMgr
{
    // Returns the BgTexMgr singleton, constructing it on first use from heap.
    // Live guest slots: sInstance 0x101DB014 and
    // SingletonDisposer_::sStaticDisposer 0x101DB018. A null slot allocates
    // 0xF88 bytes, constructs the disposer (vtable 0x100E5BFC), then runs
    // BgTexMgr::BgTexMgr at 0x02693668. AreaTask::prepare calls this.
    // createInstance()                             Address: 0x0269383C
    // deleteInstance()                             Address: Deleted
    // sInstance                                    Address: 0x101DB014
    // SingletonDisposer_::~SingletonDisposer_()    Address: 0x02694EE4
    // SingletonDisposer_::sStaticDisposer          Address: 0x101DB018
    // SingletonDisposer_::vtbl                     Address: 0x100E5BFC
    SEAD_SINGLETON_DISPOSER(BgTexMgr)

private:
    class RenderCallback : public RenderObjRenderMgr::CallbackBase
    {
    public:
        void preDrawOpa(s32 view_index, s32 render_pass, const agl::lyr::RenderInfo& render_info) override;
        void preDrawXlu(s32 view_index, s32 render_pass, const agl::lyr::RenderInfo& render_info) override;
        void postDrawOpa(s32 view_index, s32 render_pass, const agl::lyr::RenderInfo& render_info) override;
        void postDrawXlu(s32 view_index, s32 render_pass, const agl::lyr::RenderInfo& render_info) override;
    };
    static_assert(sizeof(RenderCallback) == 4);

    struct AnimeParam
    {
        bool    playing;
        bool    reverse;
        u32*    frame_delays;
        u32     frame_max;
        u32     frame;
        u32     delay_timer;
    };
    static_assert(sizeof(AnimeParam) == 0x14);

    enum PaType
    {
        cPaType_Sub = 0,
        cPaType_Main
    };
    static_assert(sizeof(PaType) == 4);

public:
    // Constructs the BG and normal-map texture slots, 2048x512 render
    // buffers, ortho camera, anime slots, and debug texture page. A null
    // this allocates 0xF88 bytes first. createInstance calls this after
    // allocating the singleton.
    // Address: 0x02693668
    BgTexMgr();
    // Address: 0x026938BC
    ~BgTexMgr();

    // Loads course BG, normal-map, and anime textures for file_no, sets
    // mPaType from the layer-0 tileset name, then builds the 2048x512 ortho
    // projection and camera. AreaTask::prepare calls this with heap 0.
    // Address: 0x02693A24
    void initialize(u32 file_no, sead::Heap* heap);

    // Clears the BG-update layer render-manager draw callback.
    // AreaTask::exit calls this on the BgTexMgr singleton.
    // Address: 0x026945F8
    void sub_026945F8();

    const agl::RenderBuffer& getTexRenderBuffer() const
    {
        return mTexRenderBuffer;
    }

private:
    RenderCallback                          mRenderCallback;
    sead::SafeArray<agl::TextureData, 4>    mTex;
    sead::BitFlag32                         mFlag;
    u32                                     _288[4 / sizeof(u32)];
    sead::SafeArray<agl::TextureData, 4>    mNml;
    agl::RenderTargetColor                  mTexColorTarget;
    agl::RenderBuffer                       mTexRenderBuffer;
    agl::RenderTargetColor                  mNmlColorTarget;
    agl::RenderBuffer                       mNmlRenderBuffer;
    sead::OrthoProjection                   mProjection;
    sead::OrthoCamera                       mCamera;
    sead::SafeArray<agl::TextureData, 6>    mAnimeTex;
    sead::SafeArray<AnimeParam, 9>          mAnimeParam;
    PaType                                  mPaType;
    agl::utl::DebugTexturePage              mDebugTexturePage;
    bool                                    _f84;
};
static_assert(sizeof(BgTexMgr) == 0xF88);

// Constructs one agl::TextureData. A null this allocates 0x9C bytes
// through 0x029F1594 and returns null when that allocation fails. Sets
// min width, min height, min slice, and max mip to 1, sets the four
// component selectors to 0, writes the vtable at +0x98, and zeros the
// GX2 surface. Returns the constructed texture. BgTexMgr create and
// initialize construct the BG, normal-map, and anime texture arrays
// with this.
// Address: 0x02A249A0
agl::TextureData* sub_02A249A0(agl::TextureData* texture);

// Loads the archive file named by filename from the archive keyed by
// archive_key into texture. Asks ResMgr for the file, locks the heap at
// 0x101E8000, fills texture from those bytes, then unlocks the heap.
// heap is unused. BgTexMgr::initialize calls this for BG, normal-map, and
// anime textures.
// Address: 0x026939B4
void sub_026939B4(agl::TextureData* texture, void* archive_key, void* filename, sead::Heap* heap);

// Walks the GTX blocks in file, copies the GX2 surface for texture index
// onto the stack, patches that texture's image and mip pointers, then
// applies the surface to texture. BgTexMgr's archive loader calls this
// with index 0.
// Address: 0x02A24F38
void sub_02A24F38(agl::TextureData* texture, void* file, u32 index);

// Copies the GX2 surface onto texture, converts the GX2 surface format to
// an AGL texture format, rebuilds min width, min height, min slice, and
// max mip from the surface size, clamps the mip count from the source
// surface, then fills the four default component selectors from that
// format. This is agl::TextureData initialize from surface. TextureData
// load sub_02A24F38 reaches this through thunk 0x02A2DDF8.
// Address: 0x02A24E80
void sub_02A24E80(agl::TextureData* texture, void* surface);

// Tail entry that applies surface to texture by entering 0x02A24E80.
// TextureData load sub_02A24F38 calls this after filling the stack surface.
// Address: 0x02A2DDF8
void sub_02A2DDF8(agl::TextureData* texture, void* surface);

// Converts a GX2 surface format to the matching AGL texture format by
// scanning the 60-entry table at 0x101E88F0. Returns the first matching
// index, or Invalid (0) when no entry matches. TextureData initialize
// from surface sub_02A24E80 stores the result as the AGL format.
// Address: 0x02A2DDAC
u32 sub_02A2DDAC(u32 format);

// Stores width, height, and depth on the texture surface, sets min width
// to 1, sets min height to height only for a 1D-array surface, sets min
// slice to depth for cube and 2D-array surfaces, then sets max mip to 1
// for a 2D MSAA surface or walks mip levels until width, height, and
// slice stop shrinking. This is agl::TextureData initialize size.
// TextureData initialize from surface sub_02A24E80 calls this with the
// texture, width, height, and depth.
// Address: 0x02A24BF0
void sub_02A24BF0(agl::TextureData* texture, u32 width, u32 height, u32 depth);

// Clamps mip_level_num into 1 through the texture max mip, stores that
// count as the surface mip-level number, then recalculates GX2 surface
// size and alignment. This is agl::TextureData set mip level num.
// TextureData initialize from surface sub_02A24E80 calls this after
// initialize size sub_02A24BF0.
// Address: 0x02A24A24
void sub_02A24A24(agl::TextureData* texture, u32 mip_level_num);

// Returns whether AGL texture format is compressed by reading the
// byte at 0x101E810A + format * 0x11 from the 60-entry format-param
// table. TextureData compressed query thunk 0x02A24A5C loads the
// texture format from this+0 and branches here.
// Address: 0x02A25850
u8 sub_02A25850(u32 format);

// Constructs one agl::TextureSampler. A null this allocates 0x1A0 bytes
// through 0x029F1594 and returns null when that allocation fails. Writes
// vtable 0x101A4EFC at +0x19C, constructs the TextureData at +0 through
// 0x02A249A0, sets linear mag/min/mip filters, clamp wrap on X/Y/Z,
// border color (0, 0, 0, 1), LOD min 0, LOD max 14, LOD bias 0, aniso
// 1:1, identity component selectors, then inits the GX2 sampler at +0xF0
// and sets the dirty flag at +0x199. Returns the constructed sampler.
// BgRenderer::initialize allocates six of these.
// Address: 0x02A2587C
agl::TextureSampler* sub_02A2587C(agl::TextureSampler* sampler);

// Copies texture onto sampler's embedded TextureData from the format
// through the four component selectors, leaving the vtable in place.
// Marks the texture as set, copies the GX2 surface onto the sampler
// GX2 texture through OSBlockMove, sets view first mip and first slice
// to 0, sets view mip count from the surface mip count and view slice
// count from the surface depth, then sets dirty flag bits 0 and 2.
// This is agl::TextureSampler::applyTextureData. TextureRenderer
// loadTexture calls this when a sampler is passed.
// Address: 0x02A25990
void sub_02A25990(agl::TextureSampler* sampler, const agl::TextureData* texture);

// Constructs one sead::LookAtCamera from pos, at, and up. A null this
// allocates 0x58 bytes through 0x029F1594 and returns null when that
// allocation fails. Writes the Camera vtable at +0x30, copies the
// identity view matrix from 0x105EA258, writes the LookAtCamera vtable
// at +0x30, copies pos, at, and up, then normalizes up through
// 0x0205A5F4. Returns the constructed camera. OrthoCamera constructor
// sub_02A04D54 calls this with this, pos, at, and up.
// Address: 0x02A04A90
sead::LookAtCamera* sub_02A04A90(
    sead::LookAtCamera* camera,
    const sead::Vector3f* pos,
    const sead::Vector3f* at,
    const sead::Vector3f* up);

// Constructs one agl::RenderTargetColor. A null this allocates 0x154
// bytes through 0x029F1594 and returns null when that allocation fails.
// Constructs the TextureData base through 0x02A249A0, sets update-regs
// true and mip and slice to 0, clears MSAA, zeros aux size and aux
// pointer, sets aux align to 0x800, zeros the GX2 color buffer through
// OSBlockSet, and clears the color-buffer aux pointer. Returns the
// constructed target. BgTexMgr::BgTexMgr constructs the BG and
// normal-map color-target members with this.
// Address: 0x02A1EFDC
agl::RenderTargetColor* sub_02A1EFDC(agl::RenderTargetColor* target);

// Constructs one sead::OrthoProjection. A null this allocates 0xAC
// bytes through 0x029F1594 and returns null when that allocation fails.
// Constructs the Projection base through 0x02A05900, writes dirty byte
// 1, stores vtable 0x10190A08 at +0x90, and seeds near 0, far 1, top
// 0.5, bottom -0.5, left -0.5, and right 0.5. Returns the constructed
// projection. BgTexMgr::BgTexMgr constructs the projection member with
// this.
// Address: 0x02A06518
sead::OrthoProjection* sub_02A06518(sead::OrthoProjection* projection);

// Constructs one agl::RenderBuffer from virtual_size and a physical
// origin and extent. A null this allocates 0x50 bytes through
// 0x029F1594 and returns null when that allocation fails. Runs the
// IDisposer constructor at 0x02A0A2FC, copies the virtual size, sets
// the physical bound box from origin plus width and height, writes
// vtables 0x101A498C at +0x0C and 0x101A49C4 at +0x28, then clears
// the eight color targets and the depth target through 0x02A1E9B4.
// Returns the constructed buffer. BgTexMgr::BgTexMgr constructs the
// BG and normal-map render buffers with this.
// Address: 0x02A1EADC
agl::RenderBuffer* sub_02A1EADC(
    agl::RenderBuffer* buffer,
    const sead::Vector2f* virtual_size,
    f32 physical_x,
    f32 physical_y,
    f32 physical_w,
    f32 physical_h);

// Zeros the eight color-target pointers on buffer, starting at +0x2C.
// This is agl::RenderBuffer setRenderTargetColorNullAll. RenderBuffer
// initialize 0x02A1E9B4 calls this before clearing the depth target.
// Address: 0x02A1E974
void sub_02A1E974(agl::RenderBuffer* buffer);

// Constructs one agl::utl::DebugTexturePage. A null this allocates 0x1DC
// bytes through 0x029F1594 and returns null when that allocation fails.
// Runs the IDisposer constructor at 0x02A0A2FC, constructs the TListNode
// at +0x10, copies the empty string at 0x101A9718 into the FixedSafeString
// at +0x20 through OSBlockMove, clears the strings at +0xBC and +0x148,
// zeros the context buffer, and sets the tail flags. Returns the
// constructed page. BgTexMgr::BgTexMgr constructs mDebugTexturePage with
// this.
// Address: 0x02A50420
agl::utl::DebugTexturePage* sub_02A50420(agl::utl::DebugTexturePage* page);

// Clears the eight color-target pointers on buffer through 0x02A1E974,
// then stores 0 at the depth-target slot at +0x4C. RenderBuffer
// constructor 0x02A1EADC calls this after writing the buffer vtables.
// Address: 0x02A1E9B4
void sub_02A1E9B4(agl::RenderBuffer* buffer);

// Constructs one sead::OrthoCamera. A null this allocates 0x58 bytes
// through 0x029F1594 and returns null when that allocation fails. Seeds
// look-at position (0, 0, 1), at (0, 0, 0), and up (0, 1, 0) from the
// 0.0 and 1.0 constants, constructs the LookAtCamera base through
// 0x02A04A90, then writes the OrthoCamera vtable at +0x30. Returns the
// constructed camera. BgTexMgr::BgTexMgr constructs the camera member
// with this.
// Address: 0x02A04D54
sead::OrthoCamera* sub_02A04D54(sead::OrthoCamera* camera);

// Returns the default component selector for AGL texture format and
// channel by indexing the 60-by-4 table at 0x101E84FC. TextureData
// initialize from surface sub_02A24E80 calls this once for each of
// channels 0 through 3.
// Address: 0x02A25864
u32 sub_02A25864(u32 format, u32 channel);

// Returns the Bg meta entry for file and layer by indexing the table at
// mgr+0xF0 with a 0xB0 file stride and a 0x2C layer stride. A file or
// layer of 4 or greater leaves that axis at the table base. BgTexMgr
// texture load and Bg area setup call this.
// Address: 0x0268E3A0
void* sub_0268E3A0(void* mgr, u32 file, u32 layer);
