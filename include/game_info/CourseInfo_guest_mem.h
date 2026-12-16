#pragma once

#include <basis/seadTypes.h>

#include <cstdint>

u32 CourseInfo_guest_ld32(uint32_t ea);
void CourseInfo_guest_st32(uint32_t ea, u32 value);
u8 CourseInfo_guest_ld8(uint32_t ea);
void CourseInfo_guest_st8(uint32_t ea, u8 value);
