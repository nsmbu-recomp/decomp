#pragma once

#include <basis/seadTypes.h>

// Optional-placement factory for the 0xF14-byte hook stored at AreaTask+0xBE0.
// A null placement allocates; a failed allocation returns null. Constructs the
// embedded state-method object and a three-slot AnimLayout, writes the tail
// vtable at +0xF10, and clears the trailing flag bytes. Area-enter setup calls
// this with a null placement when CourseTask player mode is 0.
// Address: 0x0264ED44
void* sub_0264ED44(void* placement);

// Area-enter initializer for the hook stored at AreaTask+0xBE0. Creates the
// layout object on the AnimLayout at +0x28, reads the Game archive, builds
// ShadowDirectArrow.bflyt, fills a static table of the InOut, Loop, and Rotate
// anim-name SafeStrings on the first call, registers those three anim
// resources, and binds pane N_ShadowArrow_00 into the pane pointer at the
// hook's first word. AreaTask::prepare setup_area_hooks calls this on the
// pointer at AreaTask+0xBE0 after sub_0264ED44 creates that hook.
// Address: 0x0264EE90
void sub_0264EE90(void* hook);
