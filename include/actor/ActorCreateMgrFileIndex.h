#pragma once

#include <basis/seadTypes.h>

/// Clamped course-file index from the live @c CourseInfo singleton.
/// Reads current course byte `+0x11` and returns @c 0 when that byte is @c >= 0x3A.
/// Called from area-enter tails before @c CourseData file lookup.
// Address: 0x0200595C
u8 sub_0200595C();
