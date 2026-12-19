#pragma once

#include <basis/seadTypes.h>

class AreaTask;

// Locks the heap at 0x101E8000, creates the DistantView, BGUpdate, 3D, and
// 3D DRC RenderObjRenderMgrs, creates those layers plus the 2D ProcLayer on
// agl::lyr::Renderer, binds each RenderObj layer to its manager, then unlocks.
// A failed manager allocation still initializes a null manager.
// AreaTask::prepare passes a null heap so allocations use the default heap.
// Address: 0x024B4984
void sub_024B4984(void* heap);

// Locks the heap at 0x101E8000, creates a two-view FinalKoopa
// RenderObjRenderMgr, creates the FinalKoopa RenderObjLayer and the
// FinalKoopaShadow layer on agl::lyr::Renderer, binds both layers to that
// manager, sets the shadow layer clear flags to depth plus the NSMBU unk bit
// and its trailing float to 8.0, then unlocks. AreaTask::prepare passes a
// null heap so allocations use the default heap.
// Address: 0x024B4CCC
void sub_024B4CCC(void* heap);

// Walks the current CourseInfo file's NextGoto list and returns a packed
// chibi-Yoshi entrance byte for the first entry in the current area whose
// chibi_yoshi_next_goto is nonzero. AreaTask::prepare passes this, which the
// helper ignores. Returns 1 when no matching entrance exists.
// Address: 0x024B5A88
u32 sub_024B5A88(AreaTask* area_task);

// Reads CourseTask player mode at +0x280. Mode 0 creates the hook stored at
// AreaTask+0xBE0. Mode 3 creates the hook at +0xBDC and the singleton at
// 0x101D4EA4. Every path then runs MapActor 0x1E6 area-hook setup.
// AreaTask::prepare calls this from setup_area_hooks.
// Address: 0x024B5CB8
void sub_024B5CB8(AreaTask* area_task);

// Creates the FinalKoopaShadow layer on the given agl::lyr::Renderer.
// Heap-allocates 0x1154 bytes with alignment 4, constructs the layer when
// that allocation succeeds, then initializes the layer with the remaining
// arguments even when construction is skipped. Returns the layer pointer.
// Address: 0x021EEFF8
void* sub_021EEFF8(void* renderer, s32 layer_index, void* name, u32 display_type, void* heap);

// Creates a RenderObjLayer on the given agl::lyr::Renderer. Heap-allocates
// 0x478 bytes with alignment 4, constructs the layer when that allocation
// succeeds, then initializes the layer with the remaining arguments even
// when construction is skipped. Returns the layer pointer.
// Address: 0x021EF180
void* sub_021EF180(void* renderer, s32 layer_index, void* name, u32 display_type, void* heap);

// Creates the 2D ProcLayer on the given agl::lyr::Renderer. Heap-allocates
// 0x420 bytes with alignment 4. When that allocation succeeds, zeros the
// block, constructs ProcLayerBase, and writes the 2D ProcLayer vtable at
// +0xC. Then initializes the layer with the remaining arguments even when
// construction is skipped. Returns the layer pointer.
// Address: 0x024B5198
void* sub_024B5198(void* renderer, s32 layer_index, void* name, u32 display_type, void* heap);

// Constructs the 0x478-byte RenderObjLayer. A null this allocates that
// block through 0x029F1594 and returns null when the allocation fails.
// Constructs RenderObjLayerBase through 0x024FC968, writes vtable
// 0x100BDD50 at +0xC, copies the 4x4 matrix from 0x105EA2C8 into the
// depth-shadow matrix at +0x42C, stores 1 at +0x46C, and seeds the
// polygon-offset factor and units from 0x100BDC8C and 0x100BDC90.
// RenderObj layer create 0x021EF180 calls this after allocating the
// layer. Nested RenderObjLayerBase and operator new stay guest calls.
// Address: 0x024FCA6C
void* sub_024FCA6C(void* self);

// Binds a RenderObj layer to a RenderObjRenderMgr. Calls
// RenderObjRenderMgr::createView at 0x024FC738 with the manager and the
// layer, stores the returned view index at layer+0x424, and stores the
// manager pointer at layer+0x420. AreaTaskPrepareHelper bind_render_layer
// calls this after creating a RenderObj layer. Nested createView stays a
// guest call.
// Address: 0x024FCA24
void sub_024FCA24(void* layer, void* render_mgr);
