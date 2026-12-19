#pragma once

#include <basis/seadTypes.h>

// Area-enter setup for the MaskMgr singleton stored at 0x101DF8B4.
// Builds a point BoundBox2f from BgScrollMgr scroll min X and max Y, finds
// the overlapping AreaData id on the current CourseInfo file, stores that
// area's mask byte at +0x10 (0 when the area is missing), clears the byte
// at +0x14, then runs 0x02816AFC and 0x02816BF4. AreaTask::prepare calls
// this on the live instance.
// Address: 0x02816D14
void sub_02816D14(void* mask_mgr);

// Creates the MaskMgr renderer after area-enter stores the mask byte.
// Calls 0x02815854 with a null placement pointer, stores the returned
// object at +0x18, then calls 0x0281596C on that object with -1 and 0x12.
// sub_02816D14 runs this on the live MaskMgr instance.
// Address: 0x02816AFC
void sub_02816AFC(void* mask_mgr);

// Loads the Mask archive through ResMgr, then initializes both PlayerMask
// arrays. Builds SafeStrings for key "Mask" and path "actor/Mask.szs",
// calls ResMgr loadArchiveRes with a null heap and decompress set, then
// runs 0x02816B3C on each of the four mPlayerMask slots with flag 0 and
// each of the four mPlayerMask2 slots with flag 1. An out-of-range
// SafeArray index falls back to slot 0. sub_02816D14 runs this after
// sub_02816AFC.
// Address: 0x02816BF4
void sub_02816BF4(void* mask_mgr);

// Initializes one PlayerMask slot. Stores the player number at +0x13C and
// the second-array flag at +0x13D, then writes the default 0.0 diameter
// from 0x101376DC into the cave diameter at +0x11C and the five floats at
// +0x120 through +0x130. When the player number is below 4, creates the
// UserType mask at +0x8C, two Dark CircleLightMasks at +0x1C and +0x44,
// the DeepSea mask at +0x6C, and the Cave mask on the slot, then applies
// the stored flag through 0x02816644. sub_02816BF4 calls this on each
// mPlayerMask slot with flag 0 and each mPlayerMask2 slot with flag 1.
// Address: 0x02816B3C
void sub_02816B3C(void* player_mask, u32 player_no, u32 flag);

// Creates the UserType light mask. Allocates a 0x38 Quad, constructs it
// with the name object at 0x10225A7C, stores that Quad at +0x68, allocates
// a 0x144 Mask on the given heap, constructs it, stores it at +0x60, binds
// the Mask to the Quad with mode 1 and FlashlightA (4), writes the default
// 0.0 value from 0x10137510 at +0x70, and returns true. The texture-name
// argument is unused. sub_02816B3C calls this on the UserType mask at
// slot+0x8C with heap 0 and texture name 8.
// Address: 0x028161C8
bool sub_028161C8(void* user_mask, u32 heap, u32 tex_name);

// Creates the DeepSea light mask. Calls 0x02814F30 with a null object, the
// position at +0x4, and the default 0.0 value from 0x10137510 twice, stores
// the returned 0x6C object at +0x1C, creates a Mask through 0x028155B0 with
// a null pointer, stores it at +0x18, binds the Mask to that object with
// mode 1 and the given texture name, and returns true. The heap argument
// is unused. sub_02816B3C calls this on the DeepSea mask at slot+0x6C with
// heap 0 and texture name 3.
// Address: 0x0281664C
bool sub_0281664C(void* deep_sea_mask, u32 heap, u32 tex_name);

// Creates the Cave light mask on a PlayerMask slot. Allocates a 0x38 Quad,
// constructs it with the name object at 0x10225A7C, stores that Quad at
// +0x18, allocates a 0x144 Mask on the given heap, constructs it, stores it
// at +0x14, binds the Mask to the Quad with mode 0 and the given texture
// name, and returns true. sub_02816B3C calls this on the player mask slot
// with heap 0 and texture name 0.
// Address: 0x028164C4
bool sub_028164C4(void* cave_mask, u32 heap, u32 tex_name);

// Loads the Mask archive texture named by the given flag into the 0x9C
// texture object. Builds SafeStrings for archive key "Mask" and the name
// from the table at 0x101DF888 (cave through DRC_touch), clears a stack
// ResFile pointer, and calls TextureRenderer::loadTexture with a null
// sampler. Returns the texture object. Mask bind at 0x02815690 and
// sub_02815814 call this; sub_02815814 passes Mask+0xA4.
// Address: 0x02815618
void* sub_02815618(u32 flag, void* texture);

// Applies a texture flag to a Mask. Loads the texture for that flag into
// the 0x9C texture object at Mask+0xA4 through 0x02815618, then stores the
// address of that texture at +0x30 of the renderer stored at Mask+0. The
// renderer at +0 must already be bound. sub_02816644 calls this on the
// Cave Mask at PlayerMask+0x14.
// Address: 0x02815814
void sub_02815814(void* mask, u32 flag);

// Loads the Cave Mask at PlayerMask+0x14 and applies the given texture
// flag through 0x02815814. sub_02816B3C calls this after creating the
// player-mask slots, passing the flag stored at +0x13D.
// Address: 0x02816644
void sub_02816644(void* player_mask, u32 flag);

// TextureRenderer::loadTexture. Formats archive_name as "%s.bfres",
// loads that member from the ResMgr archive keyed by archive_name,
// stores the ResFile through res, fills texture from the G3D texture
// named by texture_name while the draw context at 0x101E8000 is locked,
// and updates sampler when it is non-null. archive_name, texture_name,
// texture, and res must already be live. Mask flag texture load
// sub_02815618 calls this with a null sampler. The typed declaration
// lives on TextureRenderer; this free-function form is the GuestMgr
// neighbor entry for the same address.
// Address: 0x02500388
void sub_02500388(void* archive_name, void* texture_name, void* texture, void* res, void* sampler);

// Constructs one Mask. A null this allocates 0x144 bytes through
// 0x029F1594 and returns null when that allocation fails. Clears the
// words at +0 and +4, writes vtable 0x101372F8 at +0x140, constructs
// TextureData at +0x8 and at +0xA4 through 0x02A249A0, and returns the
// constructed Mask. Cave, Circle, DeepSea, and UserType create paths
// call this.
// Address: 0x028155B0
void* sub_028155B0(void* mask);

// Binds a constructed Mask to a Quad or shape. Loads the texture for the
// given flag into the TextureData at Mask+0x8 through 0x02815618, then
// branches on the bind mode. Mode 0 allocates two 0x44 TextureRenderer
// objects, constructs each through TextureRendererBase, writes vtables
// 0x101373E8 and 0x10137410, stores them at Mask+0 and Mask+4, and binds
// them through 0x02815540 and 0x0281554C with the shape and Mask+0x8.
// Mode 1 allocates one 0x44 TextureRenderer, writes vtable 0x10137438,
// stores it at Mask+0, and binds it through 0x0281555C. Any other mode
// returns true after the texture load. Cave, Circle, DeepSea, and
// UserType create paths call this after constructing the Mask.
// Address: 0x02815690
bool sub_02815690(void* mask, void* shape, u32 mode, u32 flag);

// Binds a 0x44 Mask TextureRenderer to a Quad or shape. Stores the shape
// at +0x34, the incoming float at +0x38, clears the byte at +0x3C, stores
// the texture at +0x30, and returns true. Makes no nested calls. Thunks
// 0x02815540 and 0x0281554C load a float and branch here; mask bind
// sub_02815690 calls those thunks with the renderer, shape, and Mask+0x8.
// Address: 0x02815470
bool sub_02815470(void* renderer, void* shape, void* texture, f32 value);

// Binds a mode-1 Mask TextureRenderer to a Quad or shape. Loads the
// default 0.0 float at 0x10137308, calls 0x02815470 with the renderer,
// shape, texture, and that float, returns false when that bind fails,
// otherwise sets the byte at renderer+0x3C to 1 and returns true.
// Mask bind sub_02815690 calls this for mode 1.
// Address: 0x0281555C
bool sub_0281555C(void* renderer, void* shape, void* texture);

// Constructs one Quad. A null this allocates 0x38 bytes through
// 0x029F1594 and returns null when that allocation fails. Stores vtable
// 0x10137398 at +4, constructs four 0xC vertices at +8 through 0x02AFA350
// with element constructor 0x028158CC, then copies four vertices from the
// given pointer through 0x02814D44 when that pointer is non-null. Returns
// the constructed Quad. Mask create paths call this with the vertex table
// at 0x10225A7C.
// Address: 0x02814D74
void* sub_02814D74(void* quad, void* name);

// Copies four 0xC-byte vertices from the source pointer onto the Quad
// vertices at this+8. Makes no nested calls. Quad constructor
// sub_02814D74 calls this when the name pointer is non-null.
// Address: 0x02814D44
void sub_02814D44(void* quad, void* verts);

// Constructs one 0xC Quad vertex. A null this allocates 0xC bytes
// through 0x029F1594 and returns that pointer. A non-null this is
// returned unchanged. Makes no field writes. Quad constructor
// sub_02814D74 passes this as the array-construct element constructor
// for the four vertices at Quad+8.
// Address: 0x028158CC
void* sub_028158CC(void* vert);

// Constructs one 0x40 MaskMgr renderer. A null this allocates 0x40 bytes
// through 0x029F1594 and returns null when that allocation fails. Constructs
// TextureRendererBase through 0x02500304, stores vtable 0x10137460 at +0x3C,
// and when this+0x30 is null allocates 0xC bytes through 0x029F1594 without
// storing the result. Returns the constructed object. Mask initialize
// sub_02816AFC calls this with a null placement pointer.
// Address: 0x02815854
void* sub_02815854(void* renderer);

// Constructs one 0x6C DeepSea shape. A null this allocates 0x6C bytes
// through 0x029F1594 and returns null when that allocation fails. Stores
// vtable 0x101373C0 at +0x4, copies three floats from the position pointer
// into +0x8, stores the two float arguments at +0x64 and +0x68, and fills
// the twenty floats from +0x14 through +0x60 with the 0.0 constant at
// 0x10137308. When this+0x8 is wrapping-null it allocates 0xC bytes
// through 0x029F1594 without storing the result. Returns the constructed
// object. DeepSea light-mask create 0x0281664C calls this with a null
// object, the position at +0x4, and the default 0.0 value twice.
// Address: 0x02814F30
void* sub_02814F30(void* shape, void* pos, f32 scale_x, f32 scale_y);

// Constructs a FormatFixedSafeString of capacity 0x104. A null this
// allocates 0x110 bytes through 0x029F1594 and returns null when that
// allocation fails. Points the buffer at this+0xC, writes the
// BufferedSafeString vtable 0x100BE500, stores size 0x104, clears the
// last buffer byte, then writes vtables 0x100BE518 and 0x100BE548 and
// clears the first buffer byte. Spills the integer argument registers
// and, when floating-point arguments were passed, the float argument
// registers, builds a guest va_list whose next GPR index is 2, and
// formats the object through formatV at 0x02A0F1CC. Returns the
// constructed object. TextureRenderer::loadTexture calls this to format
// archive_name as "%s.bfres". Nested heap alloc and formatV stay guest
// calls.
// Address: 0x025006CC
void* sub_025006CC(void* string, const void* format);

// Initializes a TextureData from a BFRES file and a texture name.
// Casts the file through 0x02AB1438, resolves the texture dictionary
// at ResFile+0x24, looks up the name through 0x02AB1194, then fills
// the texture through 0x02A373F8. TextureRenderer::loadTexture calls
// this after it finds the archive ResFile.
// Address: 0x02A374D0
void sub_02A374D0(void* texture, void* res_file, const void* name);

// Initializes a TextureData from a ResTexture. Copies the GX2 texture
// words at ResTexture+4 onto the stack, replaces the surface image and
// mip pointers with the relative offsets at ResTexture+0xB0 and
// ResTexture+0xB4 (null when an offset is 0), applies that surface
// through 0x02A2DDF8, then maps the four GX2 component-select bytes
// through 0x02A373CC into the TextureData selectors at +0x88 through
// +0x94. Texture init from res file name 0x02A374D0 calls this with
// the TextureData and the looked-up ResTexture.
// Address: 0x02A373F8
void sub_02A373F8(void* texture, void* res_texture);

// Maps one GX2 component-select byte to a TextureData selector. When the
// unsigned input is at most 3, returns the table byte at 0x101A7F78
// indexed by that input. When the input is 5, returns 5. Otherwise
// returns 4. Makes no nested calls. Texture init from ResTexture
// 0x02A373F8 maps each of the four GX2 component-select bytes through
// this.
// Address: 0x02A373CC
u32 sub_02A373CC(u32 comp_sel);
