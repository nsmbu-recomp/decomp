#include <game_info/CourseInfo_guest_mem.h>

#include <cstdint>

#if __has_include("vm.h")
#include "vm.h"

u32 CourseInfo_guest_ld32(uint32_t ea)
{
    return vm_ld32(ea);
}

u8 CourseInfo_guest_ld8(uint32_t ea)
{
    return vm_ld8(ea);
}

#else

u32 CourseInfo_guest_ld32(uint32_t ea)
{
    return static_cast<u32>(decomp::be32(ea));
}

u8 CourseInfo_guest_ld8(uint32_t ea)
{
    return *reinterpret_cast<const volatile u8*>(static_cast<uintptr_t>(ea));
}

#endif