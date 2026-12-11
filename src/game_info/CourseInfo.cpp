#include <game_info/CourseInfo.h>
#include <game_info/CourseInfo_guest_mem.h>

#if __has_include("decomp_guest.h")
#include "decomp_guest.h"
#endif

namespace {

u32 course_info_call_get_file(u32 self_ea, u32 course_data_ea, u32 file_index)
{
    (void)self_ea;
#if defined(NSMBU_DECOMP) && NSMBU_DECOMP
    return static_cast<u32>(reinterpret_cast<uintptr_t>(decomp::call<void*>(
        0x0269A2DCu, reinterpret_cast<void*>(static_cast<uintptr_t>(course_data_ea)), file_index)));
#else
    return static_cast<u32>(reinterpret_cast<uintptr_t>(decomp::call<void*>(
        0x0269A2DCu, reinterpret_cast<void*>(static_cast<uintptr_t>(course_data_ea)), file_index)));
#endif
}

} // namespace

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

void* applyNextFileGotoFromCourseData_impl(CourseInfo* self)
{
    const u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(self));

    const u32 course_data_ea = CourseInfo_guest_ld32(0x101EB048u);
    const u32 file_index = static_cast<u32>(CourseInfo_guest_ld8(self_ea + 0x1eu));
    const u32 course_record_ea =
        course_info_call_get_file(self_ea, course_data_ea, file_index); // CourseData::getFile — 0x0269A2DC
    void* const course_record =
        reinterpret_cast<void*>(static_cast<uintptr_t>(course_record_ea));
    u8 next_goto = CourseInfo_guest_ld8(self_ea + 0x1fu);
    if (next_goto == 0xffu)
    {
        const u32 course_task_ea = CourseInfo_guest_ld32(0x101D15F0u);
        const u32 player_mode = CourseInfo_guest_ld32(course_task_ea + 0x280u);
        const u32 head_ea = CourseInfo_guest_ld32(course_record_ea + 8u);

        next_goto = CourseInfo_guest_ld8(head_ea + 0x10u);
        if ((player_mode == 1u || player_mode == 2u) && CourseInfo_guest_ld8(head_ea + 0x13u) != 0u)
            next_goto = CourseInfo_guest_ld8(head_ea + 0x13u);

        CourseInfo_guest_st8(self_ea + 0x1fu, next_goto);
    }

    void* const entry = decomp::call<void*>( // CourseDataFile::getNextGoto — 0x02699BD8
        0x02699BD8u, course_record,
        static_cast<u32>(CourseInfo_guest_ld8(self_ea + 0x1fu)));
    const u32 entry_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(entry));
    const u8 course_byte = CourseInfo_guest_ld8(entry_ea + 0xdu);

    const u32 prior_20 = CourseInfo_guest_ld32(self_ea + 0x20u);
    CourseInfo_guest_st32(self_ea + 0x20u, 0u);

    const u8 next_file = CourseInfo_guest_ld8(self_ea + 0x1eu);
    CourseInfo_guest_st32(self_ea + 0x18u, prior_20);

    CourseInfo_guest_st8(self_ea + 0x13u, CourseInfo_guest_ld8(self_ea + 0x1fu));
    CourseInfo_guest_st8(self_ea + 0x12u, next_file);
    CourseInfo_guest_st8(self_ea + 0x14u, course_byte);

    return entry;
}

// Address: 0x024D29B8
u32 CourseInfo::applyNextFileGotoFromCourseData()
{
    return static_cast<u32>(reinterpret_cast<uintptr_t>(applyNextFileGotoFromCourseData_impl(this)));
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