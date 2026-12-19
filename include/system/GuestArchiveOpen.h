#pragma once

#include <basis/seadTypes.h>

// Constructs a 0xB4-byte archive. A null this is replaced with a 0xB4-byte
// block from operator new at 0x029F1594; a failed allocation returns null.
// The base constructor at 0x02A0CD5C then runs with the same seven arguments.
// The derived vtable at 0x10191028 is stored at +0x0C. The words at +0x90,
// +0xA0, and +0xB0 are cleared, and the offset lists at +0x94 and +0xA4 are
// initialized in place unless that address wraps to zero, in which case a
// 0x10-byte list is allocated. If the flag word at +0x8C has bit 0 set, the
// mutex at +0x50 is locked around those tail stores and then unlocked.
// sub_02A0A7AC calls this after the heap allocation. Returns the archive
// pointer, or null when a null this cannot be allocated.
// Address: 0x02A0A40C
void* sub_02A0A40C(void* archive, void* name, void* heap, void* block, u32 size, s32 flag, u32 extra);

// Opens a named archive. Locks the archive mutex at 0x105FA164. A null heap is
// replaced with the current heap from HeapMgr at 0x101E8040. A zero size is
// replaced with the heap max-allocatable size for alignment 4. The size is
// rounded up to 4 and must be greater than 0xC4. The heap then allocates that
// many bytes with alignment flag*4. When flag is 1 the archive is constructed
// at the block start; otherwise it is constructed at block+size-0xB4. After a
// successful allocation the finish helper at 0x02A0A7A8 runs, including when
// the construct pointer is null. The mutex is unlocked on every return.
// AreaTask::prepare and CourseTask::prepare call this as
// (0, name, 0, 1, 0). Returns the archive pointer, or null on failure.
// Address: 0x02A0A7AC
void* sub_02A0A7AC(u32 size, void* name, void* heap, s32 flag, u32 extra);

// Appends a child heap onto the parent heap's child list. If the flag word
// at +0x8C has bit 0 set, the mutex at +0x50 is locked for the rest of the
// call. The child list node is the child plus the offset stored at +0x30.
// That node is linked before the child-list sentinel at +0x24 by 0x029F1A50,
// and the count at +0x2C is incremented. The mutex is unlocked if it was
// locked. The archive base constructor sub_02A0CD5C calls this on a
// non-null parent heap with the new child.
// Address: 0x02A0CCD8
void sub_02A0CCD8(void* heap, void* child);

// Constructs a 0x10-byte IDisposer. A null this is replaced with a 0x10-byte
// block from operator new at 0x029F1594; a failed allocation returns null.
// The disposer heap at +0x00 and the list-node words at +0x04 and +0x08 are
// cleared, and the IDisposer vtable at 0x10190FA8 is stored at +0x0C. If
// HeapMgr at 0x101E8040 is non-null, findContainHeap at 0x02A0D45C locates
// the heap that contains this object and stores it at +0x00. A non-null
// containing heap then appends this disposer through 0x02A0D144. The archive
// base constructor sub_02A0CD5C and several createInstance bodies call this.
// Returns the disposer pointer, or null when a null this cannot be allocated.
// Address: 0x02A0A2FC
void* sub_02A0A2FC(void* disposer);

// Constructs a 0x90-byte heap. A null this is replaced with a 0x90-byte
// block from operator new at 0x029F1594; a failed allocation returns null.
// The disposer constructor at 0x02A0A2FC then runs. The name word is stored
// at +0x10, the start block at +0x18, the size at +0x1C, the parent heap at
// +0x20, and the direction flag at +0x4C. The namable vtable at 0x10191218
// is stored at +0x14 and the heap vtable at 0x101912AC at +0x0C. The child
// list at +0x24 and the disposer list at +0x3C are initialized in place
// unless that address wraps to zero, in which case a 0x10-byte list is
// allocated. The list-node words at +0x34 and +0x38 are cleared. The
// critical section at +0x50 is constructed by 0x02A18E64. The flag word at
// +0x8C is set to 4, then bit 0 is set when extra is nonzero and cleared
// otherwise. If that bit is set, the critical section is locked. The child
// node offset 0x34 is stored at +0x30 and the value 4 at +0x48. A non-null
// parent heap then appends this heap through 0x02A0CCD8. The critical
// section is unlocked if it was locked. Archive construct sub_02A0A40C and
// sized-heap construct sub_02A0C0C0 both call this. Returns the heap
// pointer, or null when a null this cannot be allocated.
// Address: 0x02A0CD5C
void* sub_02A0CD5C(void* heap_obj, void* name, void* heap, void* block, u32 size, s32 flag, u32 extra);

// Constructs a 0x3C-byte critical section. A null this is replaced with a
// 0x3C-byte block from operator new at 0x029F1594; a failed allocation
// returns null. The IDisposer constructor at 0x02A0A2FC then runs. The
// critical-section vtable at 0x101A41DC is stored at +0x0C. The 0x2C-byte
// mutex at +0x10 is zeroed by 0x02AFA55C and then initialized by OSInitMutex
// at 0x02B077D8. Heap base constructor sub_02A0CD5C calls this on the mutex
// at heap+0x50. Returns the critical-section pointer, or null when a null
// this cannot be allocated.
// Address: 0x02A18E64
void* sub_02A18E64(void* critical_section);

// Finds the heap that contains a memory block. The HeapMgr this pointer is
// unused. The heap-tree mutex at 0x105FA164 is locked for the whole walk.
// Each root heap in the pointer array at 0x105FA148 is asked through
// 0x02A0CB90 whether it contains the block. The first non-null result
// unlocks the mutex and is returned. If none of the root heaps contain the
// block, the independent-heap array at 0x105FA1A0 is walked the same way.
// A miss unlocks the mutex and returns null. IDisposer constructor
// sub_02A0A2FC calls this on the HeapMgr singleton at 0x101E8040 with the
// disposer pointer and stores the returned heap.
// Address: 0x02A0D45C
void* sub_02A0D45C(void* heap_mgr, void* mem_block);

// Finds the heap that contains a memory block, starting at this heap.
// The heap-tree mutex at 0x105FA164 is locked for the whole walk. The heap
// is asked through vtable slot 0x84 whether it includes the block. A miss
// unlocks the mutex and returns null. A hit locks the mutex at +0x50 when
// the flag word at +0x8C has bit 0 set, then walks the child list at +0x24
// using the node offset at +0x30. The first child that includes the block
// is searched again through this same function. After that recursive
// result, or after no child includes the block, the heap mutex is unlocked
// if it was locked and the tree mutex is unlocked. A miss among children
// returns this heap. HeapMgr findContainHeap sub_02A0D45C calls this on
// each root heap and each independent heap with the memory block.
// Address: 0x02A0CB90
void* sub_02A0CB90(void* heap, void* mem_block);

// Appends a disposer onto the heap's disposer list. If the flag word
// at +0x8C has bit 0 set, the mutex at +0x50 is locked for the rest of
// the call. The disposer list node is the disposer plus the offset
// stored at +0x48. That node is linked before the disposer-list
// sentinel at +0x3C by 0x029F1A50, and the count at +0x44 is
// incremented. The mutex is unlocked if it was locked. IDisposer
// constructor sub_02A0A2FC calls this on a non-null containing heap
// with the new disposer.
// Address: 0x02A0D144
void sub_02A0D144(void* heap, void* disposer);

// Counts the set bits in a 32-bit word. Adjacent bits are summed in
// pairs, then in 2-bit groups, then the nibble, byte, and halfword
// totals are folded together. The low 6 bits of that total are
// returned. PlayerMgr ambush check and place path call this.
// Address: 0x02A0EF58
s32 sub_02A0EF58(u32 bits);

// Advances a 4-word xorshift random state on this. The first word is
// mixed with a left shift of 11, the four words rotate so the old
// second, third, and fourth become the new first, second, and third,
// and the new fourth word is the mix of the old fourth (right shift
// 19) with that first-word mix (right shift 8). The new fourth word
// is stored at +0xC and returned. SafeArray shuffle sub_029F1FD4
// calls this with the random object, and TottenMgr calls this on
// InputMgr random state.
// Address: 0x02A13780
u32 sub_02A13780(void* random);

// Normalizes a 3-float vector in place. The length helper at 0x02AF96C4
// is called on the same vector. When that length is greater than 0, each
// component is multiplied by 1/length. A length of 0 or less leaves the
// vector unchanged. BgTexMgrExit calls this on the camera up vector.
// Address: 0x0205A5F4
void sub_0205A5F4(void* vec);

// Returns the length of a 3-float vector. Loads x, y, and z, forms the
// squared length, and returns 0 when that square is 0. Otherwise estimates
// 1/sqrt with one Newton step and returns the square times that reciprocal.
// Vector normalize sub_0205A5F4 calls this on the same vector.
// Address: 0x02AF96C4
f32 sub_02AF96C4(const void* vec);

// Locks the draw context on a Graphics object. Loads ThreadMgr from
// 0x101E80A0, reads the thread-pointer TLS key at +0x20, and calls
// OSGetThreadSpecific at 0x02B07738. When that thread already owns the
// object at +0x10 and the nest count at +0x14 is positive, the nest count
// is incremented and the call returns. Otherwise the critical section at
// +0x18 is locked through 0x02A18F20, the virtual lock helper at vtable
// slot 0x8C is called, the thread is stored at +0x10, and the nest count
// is set to 1. Mask, BgTex, and AreaTask prepare-helper paths call this
// on the Graphics singleton at 0x101E8000.
// Address: 0x02A07A54
void sub_02A07A54(void* graphics);

// Unlocks the draw context on a Graphics object. Loads ThreadMgr from
// 0x101E80A0, reads the thread-pointer TLS key at +0x20, and calls
// OSGetThreadSpecific at 0x02B07738. The nest count at +0x14 is
// decremented and stored. When that count is still nonzero the call
// returns. When it reaches 0, the owner thread at +0x10 is cleared, the
// virtual unlock helper at vtable slot 0x94 is called, and the critical
// section at +0x18 is unlocked through 0x02A18F54. Mask, BgTex, and
// AreaTask prepare-helper paths call this on the Graphics singleton at
// 0x101E8000 after sub_02A07A54.
// Address: 0x02A07AF8
void sub_02A07AF8(void* graphics);

// Initializes a layer on agl::lyr::Renderer. Stores the renderer pointer on
// the layer at +0x10, stores the layer index at +0x64, and sets bit 0x20 of
// the layer flags at +0x4C. Sets the layer display type through 0x02A37694
// and initializes the layer render steps through 0x02A386B8 with the heap.
// Copies the matching RenderDisplay viewport (four floats and a word at
// +0x62C of the 0x6C4-byte display record) onto the layer at +0x14. Stores
// the layer into the renderer layer buffer at the given index, or at the
// buffer start when the index is out of range, and sets bit 0 of the
// renderer flag at +0xDB0. The name argument is unused. RenderObj layer
// create 0x021EF180 and FinalKoopaShadow layer create 0x021EEFF8 call this.
// Address: 0x02A3AEE8
void sub_02A3AEE8(void* renderer, void* layer, s32 layer_index, void* name, u32 display_type, void* heap);

// Sets the display type on a layer. When the word at +0x54 already equals
// the new type the call returns. Otherwise it stores the type at +0x54 and
// sets bit 0 of the halfword at renderer+0xDB0, using the renderer pointer
// at +0x10. Renderer initLayer sub_02A3AEE8 calls this with the layer and
// display type.
// Address: 0x02A37694
void sub_02A37694(void* layer, u32 display_type);

// Initializes the render-step buffer on an agl::lyr::Layer. Asks the layer
// for its step count through vtable slot +0x24. When that count is positive,
// a null heap is replaced with the current heap from 0x02A0D554 on HeapMgr
// at 0x101E8040, and the heap tryAlloc slot +0x34 allocates count * 0x414
// bytes with alignment 4. Each 0x414-byte RenderStep is constructed by
// 0x02A3B484 when the element pointer is non-null. A successful allocation
// stores the buffer at +0x84 and the count at +0x80. The same heap rule
// then allocates 0x418 bytes and constructs two empty FixedSafeString<512>
// objects; a successful allocation stores that buffer at +0x3C8 and count 2
// at +0x3C4. getRenderStepName at vtable slot +0x2C is then called for each
// stored step, 0x02A37840 runs with flag 3, and the layer virtual initialize
// at vtable slot +0x34 is called with the original heap. Renderer initLayer
// sub_02A3AEE8 calls this with the layer and heap.
// Address: 0x02A386B8
void sub_02A386B8(void* layer, void* heap);
