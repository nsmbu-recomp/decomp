#pragma once

#include <basis/seadTypes.h>
#include <heap/seadHeap.h>

// Returns the guest manager singleton at 0x101E077C, constructing it on
// first use from heap. A live slot is returned unchanged. A null slot
// allocates 0x162F0 bytes, constructs the disposer (vtable 0x10145B00),
// stores that pointer at 0x101E0780, then runs 0x0284FB28. AreaTask::prepare
// calls this with a null heap.
// Address: 0x0284FC4C
void* sub_0284FC4C(sead::Heap* heap);

// Clears the two words at this+0x1C and this+0x18 on the guest manager.
// AreaTask::prepare calls this on the singleton at 0x101E077C after
// sub_0284FC4C. Makes no nested calls.
// Address: 0x0284FCD0
void sub_0284FCD0(void* self);

// Constructs the 0x162F0-byte guest manager. A null this allocates that
// block and returns null when the allocation fails. Initializes the
// 400-slot pointer ring at this+0x10 and the 100-slot pointer ring at
// this+0x151A4, constructs the 400-element 0xD4-byte array at this+0x660
// and the 100-element 0x28-byte array at this+0x15348, and clears the
// words at this+0x151A0 and this+0x162E8. sub_0284FC4C calls this after
// it stores the disposer. Nested operator new and array construction stay
// guest calls.
// Address: 0x0284FB28
void* sub_0284FB28(void* self);

// Constructs one 0xD4-byte element of the guest manager array at
// this+0x660. A null this allocates that block and returns null when
// the allocation fails. Clears the scalar fields from +0x18 through
// +0x5A, writes the 0.0 constant at 0x101458C0 into +0x54 and the Vec3
// at +0xA4, and constructs the 0x24-byte state object at +0xB0 with
// StateMethod and state id 0x1022D390. sub_0284FB28 uses this as the
// array element constructor. Nested operator new and StateMethod stay
// guest calls.
// Address: 0x0284D628
void* sub_0284D628(void* self);

// Constructs one 0x28-byte element of the guest manager array at
// this+0x15348. A null this allocates that block and returns null when
// the allocation fails. Clears the words at +0x00, +0x08, +0x0C, +0x10,
// +0x14, and +0x20 and the bytes at +0x04, +0x05, and +0x18 through
// +0x1E. sub_0284FB28 uses this as the second array element constructor.
// Nested operator new stays a guest call.
// Address: 0x0284EBC0
void* sub_0284EBC0(void* self);

// Constructs count elements of elem_bytes at array by calling the array
// helper at 0x02AFA1D8. A null array passes the cookie size loaded from
// 0x101E9338 so that helper can allocate; a live array passes cookie size
// 0. The constructor address is forwarded, and the remaining helper
// arguments are zero. sub_0284FB28 uses this with sub_0284D628 and
// sub_0284EBC0. Returns the constructed array pointer. Nested array
// construction stays a guest call.
// Address: 0x02AFA350
void* sub_02AFA350(void* array, u32 count, u32 elem_bytes, void* ctor);

// Constructs a guest array of count elements of elem_bytes. A null array
// is allocated with cookie_bytes extra bytes, through alloc when that
// pointer is set and through the heap allocator at 0x029F1630 otherwise.
// A nonzero cookie_bytes writes the byte count and the inverted element
// count in front of the array, using the cookie size at 0x101E9338. A
// nonzero clear flag on the caller stack clears the elements through
// 0x02AFA55C. Each element is then constructed: a null copy_src calls
// ctor with a zero second argument, and a live copy_src calls ctor as a
// copy from that source. sub_02AFA350 calls this with a zero copy source,
// a zero unused word, a zero allocator, and a zero clear flag. Returns
// the array pointer, or null when allocation fails. Nested allocation,
// clear, and element construction stay guest calls.
// Address: 0x02AFA1D8
void* sub_02AFA1D8(void* array, u32 count, u32 elem_bytes, u32 cookie_bytes, void* copy_src, void* ctor, u32 unused, void* alloc);

// Allocates bytes from the current heap. A live HeapMgr at 0x101E8040
// asks getCurrentHeap at 0x02A0D554 for the heap and, when that heap is
// set, calls tryAlloc at vtable slot 0x34 with alignment 4. A null
// current heap returns null. A null HeapMgr calls the default-heap
// allocator pointer at 0x02B08330 with the byte count. Array construct
// sub_02AFA1D8 calls this when the caller allocator is null. Nested
// getCurrentHeap, tryAlloc, and the default-heap allocator stay guest
// calls.
// Address: 0x029F1630
void* sub_029F1630(u32 bytes);

// Allocates bytes from the current heap as guest operator new. A live
// HeapMgr at 0x101E8040 asks getCurrentHeap at 0x02A0D554 for the heap
// and, when that heap is set, calls tryAlloc at vtable slot 0x34 with
// alignment 4. A null current heap returns null. A null HeapMgr calls
// the default-heap allocator pointer at 0x02B08330 with the byte count.
// GuestMgrE077c constructors and array helpers call this with a byte
// count. Nested getCurrentHeap, tryAlloc, and the default-heap allocator
// stay guest calls.
// Address: 0x029F1594
void* sub_029F1594(u32 bytes);

// Allocates bytes from heap with the given alignment. A null heap loads
// HeapMgr at 0x101E8040, asks getCurrentHeap at 0x02A0D554 for the current
// heap, and returns null when that heap is null. It then calls tryAlloc at
// vtable slot 0x34 with the original bytes and alignment. Many create paths
// call this with alignment 4. Nested getCurrentHeap and tryAlloc stay guest
// calls.
// Address: 0x029F18DC
void* sub_029F18DC(u32 bytes, sead::Heap* heap, s32 alignment);

// Frees ptr as guest operator delete. A null pointer returns immediately.
// A live HeapMgr at 0x101E8040 asks findContainHeap at 0x02A0D45C for the
// heap that owns ptr and returns when that heap is null. A found heap
// calls free at vtable slot 0x3C with ptr. A null HeapMgr loads the
// default-heap free pointer at 0x02B08340 and calls it with ptr. Exit and
// destroy paths call this with the block pointer. Nested findContainHeap,
// heap free, and the default-heap free stay guest calls.
// Address: 0x029F1748
void sub_029F1748(void* ptr);

// Allocates bytes from heap with the given alignment as guest operator
// new. A null heap loads HeapMgr at 0x101E8040, asks getCurrentHeap at
// 0x02A0D554 for the current heap, and returns null when that heap is
// null. It then calls tryAlloc at vtable slot 0x34 with the original
// bytes and alignment. GuestMgrDafac and GuestMgrDf8b4 call this with a
// heap. Nested getCurrentHeap and tryAlloc stay guest calls.
// Address: 0x029F1858
void* sub_029F1858(u32 bytes, sead::Heap* heap, s32 alignment);

// Binds buffer to a guest pointer array. A count that is not positive, or
// a null buffer, returns without writing. Otherwise stores count at
// this+0x4, stores buffer at this+0x8, and clears the used-count word at
// this+0x0. Max-stop create sub_029A7BDC calls this with count 0x20 and
// the member buffer. Makes no nested calls.
// Address: 0x029F1E88
void sub_029F1E88(void* self, s32 count, void* buffer);

// Shuffles the used pointer slots of a guest array. Reads the used count
// at this+0 and the buffer at this+8. A count of 1 or less returns
// without writing. Otherwise walks from the last used slot toward the
// front, swapping each slot with a random index in the remaining prefix.
// The random index is the high 32 bits of a u32 from 0x02A13780 times
// the remaining count. PlayerMgr place calls this after binding a 4-slot
// list. Nested random draws stay guest calls.
// Address: 0x029F1FD4
void sub_029F1FD4(void* self, void* random);

// Constructs a TextureRendererBase. A null this allocates 0x30 bytes
// through 0x029F1594 and returns null when that allocation fails. Writes
// a zero Vec3 from the 0.0 constant at 0x100BE4E4 and sets the Matrix34f
// translation at this through 0x02046174. Mask bind sub_02815690 allocates
// a renderer and constructs it through this address. Nested operator new
// and setTranslation stay guest calls. The typed declaration lives on
// TextureRendererBase; this free-function form is the GuestMgr neighbor
// entry for the same address.
// Address: 0x02500304
void* sub_02500304(void* self);

// Stores the three floats from vec into Matrix34f column column of the
// matrix at self. TextureRendererBase construction reaches this through
// the setTranslation thunk at 0x02046174, which passes column 3. Makes
// no nested calls.
// Address: 0x02046150
void sub_02046150(void* self, s32 column, void* vec);

// Stores top, bottom, left, and right on a sead::OrthoProjection and
// writes 1 to the dirty byte at this+0. Top, bottom, left, and right
// land at this+0x9C, this+0xA0, this+0xA4, and this+0xA8. BgTexMgrExit
// calls this with 512, 0, 0, and 2048. Makes no nested calls.
// Address: 0x02A06818
void sub_02A06818(void* self, f32 top, f32 bottom, f32 left, f32 right);

// Constructs a 0x94-byte sead::Projection. A null this allocates that
// block through 0x029F1594 and returns null when the allocation fails.
// Writes 1 to the dirty bytes at this+0 and this+1, stores vtable
// 0x10190988 at this+0x90, and seeds device posture, Z scale, and Z
// offset from the globals at 0x101F8004, 0x101F8008, and 0x101F800C.
// When this+0x4 or this+0x44 wraps to null it allocates 0x40 bytes
// through 0x029F1594 without storing the result. OrthoProjection
// constructor 0x02A06518 calls this. Nested operator new stays a guest
// call.
// Address: 0x02A05900
void* sub_02A05900(void* self);

// Constructs the 0x1154-byte FinalKoopaShadow layer. A null this allocates
// that block through 0x029F1594 and returns null when the allocation fails.
// Constructs RenderObjLayerBase through 0x024FC968, writes vtable 0x100BE3C4,
// constructs the DepthShadow at this+0x42C through 0x02A46128, and constructs
// the DrawMethod at this+0x10F8. Seeds the near and far floats, the Vec3 at
// this+0x1144, and the trailing enable bytes. FinalKoopaShadow layer create
// 0x021EEFF8 calls this after allocating the layer. Nested RenderObjLayerBase,
// DepthShadow, IDisposer, and operator new stay guest calls.
// Address: 0x024FF0E0
void* sub_024FF0E0(void* self);

// Constructs a 0x42C-byte RenderObjLayerBase. A null this allocates that
// block through 0x029F1594 and returns null when the allocation fails.
// Constructs ProcLayerBase through 0x024F9290, stores vtable 0x100BDCE8 at
// this+0xC, clears the render-mgr pointer at this+0x420, writes -1 to the
// view index at this+0x424, and clears this+0x428. FinalKoopaShadow layer
// constructor 0x024FF0E0 and RenderObjLayer constructor 0x024FCA6C call
// this. Nested ProcLayerBase construction stays a guest call.
// Address: 0x024FC968
void* sub_024FC968(void* self);

// Constructs a 0x420-byte ProcLayerBase. A null this allocates that block
// through 0x029F1594 and returns null when the allocation fails. Constructs
// the agl layer base through 0x02A383CC, clears the byte at this+0x41C, and
// stores vtable 0x100BD6B8 at this+0xC. RenderObjLayerBase constructor
// 0x024FC968 and ProcLayer create 0x024B5198 call this. Nested agl layer
// construction stays a guest call.
// Address: 0x024F9290
void* sub_024F9290(void* self);
