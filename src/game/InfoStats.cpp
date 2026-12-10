#include <game/InfoStats.h>

// Address: 0x024C41B4
u32 sub_024C41B4(void* storage)
{
    uintptr_t block = reinterpret_cast<uintptr_t>(storage);
    if (block == 0)
    {
        block = reinterpret_cast<uintptr_t>(decomp::call<void*>(0x029F1594u, 0x38u));
        if (block == 0)
            return 0;
    }

    decomp::call<void>(0x024C41A8u, reinterpret_cast<void*>(block));
    return static_cast<u32>(block);
}