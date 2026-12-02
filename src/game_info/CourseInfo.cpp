#include <game_info/CourseInfo.h>

namespace {

// The original writes one byte at +0x14. The rest of area_no stays as it was.
void writeCourseDefaults(CourseInfo* self)
{
    u8* p = reinterpret_cast<u8*>(self);
    p[0x10] = 0;
    p[0x11] = 0;
    p[0x12] = 0;
    p[0x13] = 0xFF;
    p[0x14] = 0;
    decomp::be32(p + 0x18) = 0;
    p[0x1C] = 0;
    p[0x1D] = 0;
    p[0x1E] = 0;
    p[0x1F] = 0xFF;
    decomp::be32(p + 0x20) = 0;
}

} // namespace

// Address: 0x024D281C
CourseInfo::CourseInfo()
{
    CourseInfo* self = this;
    if (self == nullptr)
    {
        self = static_cast<CourseInfo*>(decomp::call<void*>(0x029F1594u, 0x24u));
        if (self == nullptr)
            return;
    }

    writeCourseDefaults(self);
}

// Address: 0x024D2904
void CourseInfo::reset()
{
    writeCourseDefaults(this);
}

// Address: 0x024D293C
void CourseInfo::setNextWorldNo(u8 world_no)
{
    if (mCourseNext.world_no != mCourseNow.world_no)
        return;

    mCourseNext.world_no = world_no;
}

// Address: 0x024D2954
void CourseInfo::setNextCourseNo(u8 course_no)
{
    if (mCourseNext.course_no != mCourseNow.course_no)
        return;

    mCourseNext.course_no = course_no;
}

// Address: 0x024D296C
void CourseInfo::setNextFileNo(u8 file_no)
{
    if (mCourseNext.file_no != mCourseNow.file_no)
        return;

    mCourseNext.file_no = file_no;
}

// Address: 0x024D2984
void CourseInfo::setNextNextGotoNo(u8 next_goto_no)
{
    if (mCourseNext.next_goto_no != mCourseNow.next_goto_no)
        return;

    mCourseNext.next_goto_no = next_goto_no;
}

// Address: 0x024D299C
void CourseInfo::setNextSceneEnterType(u32 type)
{
    decomp::be32(reinterpret_cast<u8*>(this) + 0x20) = type;
}

// Address: 0x024D3910
bool CourseInfo::isShortPlay() const
{
    u32 course = reinterpret_cast<const u8*>(this)[0x11];
    return decomp::call<u32>(0x024D3900u, course);
}

// Address: 0x024D3928
bool CourseInfo::isStaffCredit() const
{
    u32 course = reinterpret_cast<const u8*>(this)[0x11];
    return decomp::call<u32>(0x024D3918u, course);
}

// Address: 0x024D3940
bool CourseInfo::isTitle() const
{
    u32 course = reinterpret_cast<const u8*>(this)[0x11];
    return decomp::call<u32>(0x024D3930u, course);
}
