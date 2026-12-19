#include <game/GuestMgrCd548.h>

namespace {

constexpr u32 kSlotWordBaseOff = 0x10u;
constexpr u32 kSlotByteBaseOff = 0x1A0u;
constexpr u32 kSlotCount = 100u;
constexpr u8 kSlotByteReset = 0xFFu;

constexpr u32 kTailByteBaseOff = 0x204u;
constexpr u32 kTailHalfBaseOff = 0x208u;
constexpr u32 kTailCount = 4u;

constexpr u32 kSub_022C91AC = 0x022C91ACu;

u32 ptr_ea(const void* ptr)
{
    return static_cast<u32>(reinterpret_cast<uintptr_t>(ptr));
}

void guest_word(u32 ea, u32 value)
{
    decomp::be32(ea) = value;
}

void guest_byte(u32 ea, u8 value)
{
    *reinterpret_cast<u8*>(static_cast<uintptr_t>(ea)) = value;
}

void guest_half(u32 ea, u16 value)
{
    decomp::be16(ea) = value;
}

}  // namespace

// Address: 0x022C9218
void sub_022C9218(void* mgr)
{
    const u32 self_ea = ptr_ea(mgr);

    for (u32 index = 0u; index < kSlotCount; ++index)
    {
        guest_word(self_ea + kSlotWordBaseOff + index * 4u, 0u);
        guest_byte(self_ea + kSlotByteBaseOff + index, kSlotByteReset);
    }

    decomp::call<void>(kSub_022C91AC, mgr);
}

// Address: 0x022C91AC
void sub_022C91AC(void* mgr)
{
    const u32 self_ea = ptr_ea(mgr);

    for (u32 index = 0u; index < kTailCount; ++index)
    {
        guest_byte(self_ea + kTailByteBaseOff + index, 0u);
        guest_half(self_ea + kTailHalfBaseOff + index * 2u, 0u);
    }
}
