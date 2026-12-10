#include <game/FieldPlayerData.h>

#include <cstring>

namespace {

void zero_fukidashi_flag(void* ptr)
{
#if defined(NSMBU_DECOMP)
    std::memset(ptr, 0, 8);
#else
    decomp::call<void>(0xF0D46869u, ptr, reinterpret_cast<void*>(static_cast<uintptr_t>(0u)), 8u);
#endif
}

}  // namespace

// Address: 0x024C27B8
u32 sub_024C27B8(void* storage)
{
    uintptr_t block = reinterpret_cast<uintptr_t>(storage);
    if (block == 0)
    {
        block = reinterpret_cast<uintptr_t>(decomp::call<void*>(0x029F1594u, 0x48u));
        if (block == 0)
            return 0;
    }

    u8* const bytes = reinterpret_cast<u8*>(block);
    const u32 block_ea = static_cast<u32>(block);

    bytes[0x1e] = 0;
    decomp::be32(block_ea + 0x18u) = 0x05000000u;
    bytes[0x1d] = 0;
    decomp::be32(block_ea + 4u) = 5u;
    bytes[0x1f] = 0;
    decomp::be32(block_ea + 0x14u) = 0;
    bytes[0] = 0;
    decomp::be32(block_ea + 8u) = 0;
    bytes[0x1c] = 0;

    const u32 fukidashi_ea = static_cast<u32>(block + 0x20u);
    decomp::be32(block_ea + 0xcu) = 0;

    if (fukidashi_ea == 0u)
    {
        const u32 alloc_ea =
            static_cast<u32>(reinterpret_cast<uintptr_t>(decomp::call<void*>(0x029F1594u, 8u)));
        if (alloc_ea != 0u)
            zero_fukidashi_flag(reinterpret_cast<void*>(static_cast<uintptr_t>(alloc_ea)));
    }
    else
    {
        zero_fukidashi_flag(reinterpret_cast<void*>(static_cast<uintptr_t>(fukidashi_ea)));
    }

    decomp::be32(block_ea + 0x40u) = 0;
    decomp::be32(block_ea + 0x30u) = 0;
    decomp::be32(block_ea + 0x38u) = 0;
    decomp::be32(block_ea + 0x3cu) = 0;
    decomp::be32(block_ea + 0x34u) = 0;

    return static_cast<u32>(block);
}