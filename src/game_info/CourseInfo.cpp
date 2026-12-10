#include <game_info/CourseInfo.h>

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