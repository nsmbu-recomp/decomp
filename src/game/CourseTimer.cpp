#include <game/CourseTimer.h>

#include <event/EventMgr.h>
#include <game/CourseTask.h>
#include <sound/SndSceneMgr.h>

namespace {

constexpr u32 kSaveApplyFlagObjectEa = 0x101E7D9Cu;
constexpr u32 kSaveApplyGateByteOff = 0x11u;
constexpr u32 kCourseTaskTimerEnableByteOff = 0x260u;

constexpr u32 kCourseTimerSeconds = 0x024C1384u;
constexpr u32 kSndSceneMgrSetSwitchFlag = 0x029C255Cu;
constexpr u32 kSndSceneMgrClearSwitchFlag = 0x029C2650u;
constexpr u32 kHurryUpSecondsThreshold = 0x64u;
constexpr u32 kHurryUpSwitchFlag = 0x10u;
constexpr u32 kCourseTimerMaxTimeUnitsEa = 0x10209568u;

}  // namespace

// Address: 0x024C1344
u32 CourseTimer::toUnits(u32 seconds)
{
    return seconds << 0xCu;
}

// Address: 0x024C134C
void CourseTimer::setTimer(u32 seconds)
{
    const u32 units = toUnits(seconds);
    mTime = units;
    mBeginTime = units;
}

// Address: 0x024C1384
u32 CourseTimer::getSeconds() const
{
    const u32 one_in_units = toUnits(1u);
    return fromUnits(mTime + one_in_units - 1u);
}

// Address: 0x024C1510
u32 CourseTimer::getBonusTime() const
{
    const u32 bonus_units = toUnits(mBonusTime);
    return fromUnits((mBeginTime + bonus_units) - mTime);
}

// Address: 0x024C154C
f32 CourseTimer::sub_024C154C() const
{
    const u32 bonus_units = toUnits(mBonusTime);
    const u32 diff_units = (mBeginTime + bonus_units) - mTime;
    return static_cast<f32>(diff_units) / static_cast<f32>(toUnits(1u));
}

// Address: 0x024C13BC
void CourseTimer::checkHurryUp()
{
    const u32 seconds = decomp::call<u32>(kCourseTimerSeconds, this);

    if (!mIsHurryUp)
    {
        if (seconds > kHurryUpSecondsThreshold)
            return;

        SndSceneMgr* const scene_mgr = SndSceneMgr::instance();
        decomp::call<void>(kSndSceneMgrSetSwitchFlag, scene_mgr, kHurryUpSwitchFlag);
        mIsHurryUp = true;
        return;
    }

    if (seconds <= kHurryUpSecondsThreshold)
        return;

    SndSceneMgr* const scene_mgr = SndSceneMgr::instance();
    decomp::call<void>(kSndSceneMgrClearSwitchFlag, scene_mgr, kHurryUpSwitchFlag);
    mIsHurryUp = false;
}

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
        checkHurryUp();
        return;
    }

    CourseTask* const course_task = CourseTask::instance();
    if (reinterpret_cast<const u8*>(course_task)[kCourseTaskTimerEnableByteOff] == 0u)
    {
        checkHurryUp();
        return;
    }

    mTime -= tick_step;
    checkHurryUp();
}

// Address: 0x024C14C0
void CourseTimer::addTimeLimitSeconds(u32 seconds)
{
    mTime += toUnits(seconds);

    const u32 max_units = decomp::be32(kCourseTimerMaxTimeUnitsEa);
    if (mTime > max_units)
        mTime = max_units;

    checkHurryUp();
}
