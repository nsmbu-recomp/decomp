#include <game_info/CourseInfo_guest_mem.h>

#include <cstdint>

#if defined(NSMBU_DECOMP) && NSMBU_DECOMP
#include "ppc.h"

u32 CourseInfo_guest_ld32(uint32_t ea)
{
    return ld32(ea);
}

void CourseInfo_guest_st32(uint32_t ea, u32 value)
{
    st32(ea, value);
}

u8 CourseInfo_guest_ld8(uint32_t ea)
{
    return ld8(ea);
}

void CourseInfo_guest_st8(uint32_t ea, u8 value)
{
    st8(ea, value);
}

#elif __has_include("vm.h")
#include "vm.h"

u32 CourseInfo_guest_ld32(uint32_t ea)
{
    return vm_ld32(ea);
}

void CourseInfo_guest_st32(uint32_t ea, u32 value)
{
    vm_st32(ea, value);
}

u8 CourseInfo_guest_ld8(uint32_t ea)
{
    return vm_ld8(ea);
}

void CourseInfo_guest_st8(uint32_t ea, u8 value)
{
    vm_st8(ea, value);
}

#else

u32 CourseInfo_guest_ld32(uint32_t ea)
{
    return static_cast<u32>(decomp::be32(ea));
}

void CourseInfo_guest_st32(uint32_t ea, u32 value)
{
    decomp::be32(ea) = value;
}

u8 CourseInfo_guest_ld8(uint32_t ea)
{
    return *reinterpret_cast<const volatile u8*>(static_cast<uintptr_t>(ea));
}

void CourseInfo_guest_st8(uint32_t ea, u8 value)
{
    *reinterpret_cast<volatile u8*>(static_cast<uintptr_t>(ea)) = value;
}

#endif