#include <game_info/CourseInfo_guest_mem.h>

#include <cstdint>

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