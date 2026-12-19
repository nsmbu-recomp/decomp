#include <game/AreaTaskHookBd8.h>

namespace {

constexpr u32 kCreateLayoutObj = 0x026711C8u;
constexpr u32 kReadResource = 0x02673008u;
constexpr u32 kBuild = 0x02673050u;

constexpr u32 kSafeStringVtableEa = 0x100D12D0u;
constexpr u32 kResArchiveNameEa = 0x100D1370u;
constexpr u32 kLayoutFileNameEa = 0x100D1378u;

constexpr u32 kInitFrameSize = 0x18u;
constexpr u32 kStackSafeStringOff = 8u;

inline void g_st32(u32 ea, u32 value)
{
    decomp::be32(ea) = value;
}

void* guest_ptr(u32 ea)
{
    return reinterpret_cast<void*>(static_cast<uintptr_t>(ea));
}

void write_stack_safe_string(u32 frame_sp, u32 text_ea)
{
    const u32 name_ea = frame_sp + kStackSafeStringOff;
    g_st32(name_ea + 4u, kSafeStringVtableEa);
    g_st32(name_ea, text_ea);
}

}  // namespace

// Address: 0x025C09E0
void sub_025C09E0(void* hook)
{
    const u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(hook));
    const u32 frame_sp = decomp::guest_gpr(1) - kInitFrameSize;
    const u32 name_ea = frame_sp + kStackSafeStringOff;

    decomp::call<void>(kCreateLayoutObj, guest_ptr(self_ea), nullptr);

    write_stack_safe_string(frame_sp, kResArchiveNameEa);
    decomp::call<void>(kReadResource, guest_ptr(self_ea), guest_ptr(name_ea));

    g_st32(name_ea + 4u, kSafeStringVtableEa);
    g_st32(name_ea, kLayoutFileNameEa);
    decomp::call<void>(
        kBuild, guest_ptr(self_ea), guest_ptr(name_ea), nullptr, nullptr, nullptr);
}
