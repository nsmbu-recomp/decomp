#include <game_info/CourseInfo.h>

// Address: 0x024D281C
CourseInfo::CourseInfo()
{
    uintptr_t obj = static_cast<uintptr_t>(decomp::guest_gpr(3));
    if (obj == 0)
    {
        obj = reinterpret_cast<uintptr_t>(decomp::call<void*>(0x029F1594u, 0x24u));
        if (obj == 0)
            return;
    }

    u8* p = reinterpret_cast<u8*>(obj);
    decomp::be32(reinterpret_cast<uintptr_t>(p + 0x20)) = 0;
    p[0x1f] = 0xff;
    decomp::be32(reinterpret_cast<uintptr_t>(p + 0x18)) = 0;
    p[0x13] = 0xff;
    p[0x12] = 0;
    p[0x1e] = 0;
    p[0x1c] = 0;
    p[0x11] = 0;
    p[0x10] = 0;
    p[0x1d] = 0;
    p[0x14] = 0;
}

// Address: 0x024D2904
void CourseInfo::reset()
{
    mCourseNext.scene_enter_type = 0;
    mCourseNow.next_goto_no = 0xff;
    mCourseNow.scene_enter_type = 0;
    mCourseNext.next_goto_no = 0xff;
    mCourseNow.world_no = 0;
    mCourseNow.file_no = 0;
    mCourseNow.course_no = 0;
    *reinterpret_cast<u8*>(&mCourseNow.area_no) = 0;
    mCourseNext.file_no = 0;
    mCourseNext.world_no = 0;
    mCourseNext.course_no = 0;
}

// Address: 0x024D293C
void CourseInfo::setNextWorldNo(u8 worldNo)
{
    if (mCourseNext.world_no != mCourseNow.world_no)
        return;
    mCourseNext.world_no = worldNo;
}

// Address: 0x024D2954
void CourseInfo::setNextCourseNo(u8 courseNo)
{
    if (mCourseNext.course_no != mCourseNow.course_no)
        return;
    mCourseNext.course_no = courseNo;
}

// Address: 0x024D296C
void CourseInfo::setNextFileNo(u8 fileNo)
{
    if (mCourseNext.file_no != mCourseNow.file_no)
        return;
    mCourseNext.file_no = fileNo;
}

// Address: 0x024D2984
void CourseInfo::setNextNextGotoNo(u8 nextGotoNo)
{
    if (mCourseNext.next_goto_no != mCourseNow.next_goto_no)
        return;
    mCourseNext.next_goto_no = nextGotoNo;
}

// Address: 0x024D299C
void CourseInfo::setNextSceneEnterType(u32 sceneEnterType)
{
    decomp::be32(reinterpret_cast<uintptr_t>(&mCourseNext.scene_enter_type)) = sceneEnterType;
}

// Address: 0x024D29A4
void CourseInfo::copyNextWorldNoAndCourseNo()
{
    mCourseNow.world_no = mCourseNext.world_no;
    mCourseNow.course_no = mCourseNext.course_no;
}

// Address: 0x024D384C
bool sub_024D384C(u32 course_no)
{
    if (course_no - 0x18u < 7u)
        return true;
    if (course_no - 0x2eu < 8u)
        return true;
    return false;
}

// Address: 0x024D3890
bool sub_024D3890(u32 course_no)
{
    return course_no == 0x39u;
}

// Address: 0x024D3918
bool sub_024D3918(u32 course_no)
{
    return course_no == 0x28u;
}

// Address: 0x024D3930
bool sub_024D3930(u32 course_no)
{
    return course_no == 0x26u;
}

// Address: 0x024D3888
bool CourseInfo::sub_024D3888() const
{
    const u8 course_no =
        *reinterpret_cast<const u8*>(reinterpret_cast<uintptr_t>(this) + 0x11u);
    return decomp::call<bool>(0x024D384Cu, static_cast<uint32_t>(course_no));
}

// Address: 0x024D38B4
bool CourseInfo::sub_024D38B4() const
{
    const u8 course_no =
        *reinterpret_cast<const u8*>(reinterpret_cast<uintptr_t>(this) + 0x11u);
    return decomp::call<bool>(0x024D3890u, static_cast<uint32_t>(course_no));
}

// Address: 0x024D3928
bool CourseInfo::isStaffCredit() const
{
    const u8 course_no =
        *reinterpret_cast<const u8*>(reinterpret_cast<uintptr_t>(this) + 0x11u);
    return decomp::call<bool>(0x024D3918u, static_cast<uint32_t>(course_no));
}

// Address: 0x024D3940
bool CourseInfo::isTitle() const
{
    const u8 course_no =
        *reinterpret_cast<const u8*>(reinterpret_cast<uintptr_t>(this) + 0x11u);
    return decomp::call<bool>(0x024D3930u, static_cast<uint32_t>(course_no));
}