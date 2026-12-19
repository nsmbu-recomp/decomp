#include <actor/ActorCreateMgrFileIndex.h>

#include <game_info/CourseInfo.h>

// Address: 0x0200595C
u8 sub_0200595C()
{
    const u8 course_no = CourseInfo::instance()->getCourseNo();
    if (course_no >= 0x3Au)
        return 0;
    return course_no;
}
