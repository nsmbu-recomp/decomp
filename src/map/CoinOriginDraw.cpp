#include <map/CoinOrigin.h>

namespace {

constexpr u32 kAglRendererInstanceEa = 0x101F8A2Cu;
constexpr u32 kDrawMethodOff = 0x130u;
constexpr u32 kRendererRemoveDrawMethod = 0x02A3AE20u;

}  // namespace

// Removes this CoinOrigin DrawMethod from every agl layer.
// Address: 0x02698DA0
void CoinOrigin::removeDrawMethod()
{
    const u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(this));
    const u32 renderer_ea = decomp::be32(kAglRendererInstanceEa);
    decomp::call<void>(
        kRendererRemoveDrawMethod,
        reinterpret_cast<void*>(static_cast<uintptr_t>(renderer_ea)),
        reinterpret_cast<void*>(static_cast<uintptr_t>(self_ea + kDrawMethodOff)));
}
