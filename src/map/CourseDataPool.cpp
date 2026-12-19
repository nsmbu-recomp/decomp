#include <map/CourseDataPool.h>

// CoinOrigin virtual destructor (vtable 0x100E5EB8, slot 0x100E5EC4).
// Destroys the DrawMethod at +0x130, OrthoCamera at +0xD8, and
// OrthoProjection at +0x2C with flag 2, then the IDisposer base with
// flag 0. Frees the object when destroy_flag bit 0 is set. A null this
// returns immediately. Docs name 0x02699394 as a CourseData pool
// pre-clean; that address is the first member destructor call here.
// Address: 0x02699370
void* sub_02699370(void* self, s32 destroy_flag)
{
    const u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(self));
    if (self_ea == 0u)
        return self;

    decomp::call<void>(
        0x02A3760Cu,
        reinterpret_cast<void*>(static_cast<uintptr_t>(self_ea + 0x130u)),
        2);
    decomp::call<void>(
        0x02A04DE8u,
        reinterpret_cast<void*>(static_cast<uintptr_t>(self_ea + 0xD8u)),
        2);
    decomp::call<void>(
        0x02A067C4u,
        reinterpret_cast<void*>(static_cast<uintptr_t>(self_ea + 0x2Cu)),
        2);
    decomp::call<void>(0x02A0A384u, self, 0);

    if ((static_cast<u32>(destroy_flag) & 1u) != 0u)
        decomp::call<void>(0x029F1748u, self);

    return self;
}
