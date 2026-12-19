#pragma once

#include <basis/seadTypes.h>

// CoinOrigin virtual destructor (vtable 0x100E5EB8, slot 0x100E5EC4).
// Destroys the DrawMethod at +0x130, OrthoCamera at +0xD8, and
// OrthoProjection at +0x2C with flag 2, then the IDisposer base with
// flag 0. Frees the object when destroy_flag bit 0 is set. A null this
// returns immediately. Docs name 0x02699394 as a CourseData pool
// pre-clean; that address is the first member destructor call here.
// Address: 0x02699370
void* sub_02699370(void* self, s32 destroy_flag);
