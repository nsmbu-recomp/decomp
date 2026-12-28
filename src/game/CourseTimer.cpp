#include <game/CourseTimer.h>

#include <event/EventMgr.h>
#include <game/CourseTask.h>

namespace {

constexpr u32 kSaveApplyFlagObjectEa = 0x101E7D9Cu;
constexpr u32 kSaveApplyGateByteOff = 0x11u;
constexpr u32 kCourseTaskTimerEnableByteOff = 0x260u;

constexpr u32 kCheckHurryUp = 0x024C13BCu;

}  // namespace

// Address: 0x024C1438
void CourseTimer::update()
{
    EventMgr* const event_mgr = EventMgr::instance();
    if (event_mgr != nullptr && event_mgr->isActive())
        return;

    if (mFreezeTime != 0u)
        return;

    if (mStopTimerInfo != 0)
        return;

    u32 tick_step = 0x5Cu;
    const u32 apply_obj = decomp::be32(kSaveApplyFlagObjectEa);
    if (reinterpret_cast<const u8*>(static_cast<uintptr_t>(apply_obj))[kSaveApplyGateByteOff] != 0u)
        tick_step = 0x44u;

    if (mTime <= tick_step)
    {
        mTime = 0u;
        decomp::call<void>(kCheckHurryUp, this);
        return;
    }

    CourseTask* const course_task = CourseTask::instance();
    if (reinterpret_cast<const u8*>(course_task)[kCourseTaskTimerEnableByteOff] == 0u)
    {
        decomp::call<void>(kCheckHurryUp, this);
        return;
    }

    mTime -= tick_step;
    decomp::call<void>(kCheckHurryUp, this);
}
