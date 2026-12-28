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
constexpr u32 kCourseTimerUnitsFloatConstantEa = 0x100B74B4u;
constexpr u32 kCourseTimerMaxSeconds = 0x3E7u;

struct CourseTimerStaticData
{
    u32 maxTimeUnits;
    f32 unitsScaleA;
    f32 unitsScaleB;
    f32 unitsScaleC;
};
static_assert(sizeof(CourseTimerStaticData) == 0x10u);
static_assert(offsetof(CourseTimerStaticData, maxTimeUnits) == 0u);

constexpr u32 kCourseTimerSingletonDisposerVtbl = 0x100B74B8u;
constexpr u32 kCourseTimerStaticDisposerEa = 0x101D15F8u;
constexpr u32 kCourseTimerSInstanceEa = 0x101D15F4u;
constexpr u32 kSeadIDisposerDtor = 0x02A0A384u;
constexpr u32 kOperatorDelete = 0x029F1748u;
constexpr u32 kOperatorNewBare = 0x029F1594u;

}  // namespace

// Static initializer: fills course-timer BSS scales and max time (999 seconds in units).
// Address: 0x024C1648
void sub_024C1648()
{
    const f32 units_scale = decomp::bef32(kCourseTimerUnitsFloatConstantEa);

    decomp::bef32(kCourseTimerMaxTimeUnitsEa + offsetof(CourseTimerStaticData, unitsScaleA)) = units_scale;
    decomp::bef32(kCourseTimerMaxTimeUnitsEa + offsetof(CourseTimerStaticData, unitsScaleB)) = units_scale;
    decomp::bef32(kCourseTimerMaxTimeUnitsEa + offsetof(CourseTimerStaticData, unitsScaleC)) = units_scale;
    decomp::be32(kCourseTimerMaxTimeUnitsEa + offsetof(CourseTimerStaticData, maxTimeUnits)) =
        CourseTimer::toUnits(kCourseTimerMaxSeconds);
}

// Address: 0x024C16B8
u32 sub_024C16B8()
{
    return kCourseTimerMaxSeconds;
}

// Address: 0x024C16C0
void sub_024C16C0()
{
}

// Clears course-timer state after the singleton disposer subobject is constructed.
// Address: 0x024C1248
CourseTimer::CourseTimer()
{
    mFreezeTime = 0u;
    mTime = 0u;
    mBeginTime = 0u;
    mIsHurryUp = false;
    mStopTimerInfo.makeAllZero();
    mBonusTime = 0u;
}

// Address: 0x024C12C4
CourseTimer* CourseTimer::createInstance(sead::Heap* heap)
{
    const u32 existing = decomp::be32(kCourseTimerSInstanceEa);
    if (existing != 0)
        return reinterpret_cast<CourseTimer*>(static_cast<uintptr_t>(existing));

    void* const allocated = decomp::call<void*>(0x029F18DCu, 0x20u, heap, 4u);
    const u32 allocated_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(allocated));

    if (allocated_ea != 0)
    {
        decomp::call<void>(0x02A0A2FCu, allocated);
        decomp::be32(allocated_ea + 0xCu) = kCourseTimerSingletonDisposerVtbl;
    }

    decomp::be32(kCourseTimerStaticDisposerEa) = allocated_ea;

    u32 constructed_ea = allocated_ea;
    if (allocated_ea != 0)
    {
        constructed_ea = static_cast<u32>(
            reinterpret_cast<uintptr_t>(decomp::call<void*>(0x024C1248u, allocated)));
    }

    decomp::be32(kCourseTimerSInstanceEa) = constructed_ea;
    return reinterpret_cast<CourseTimer*>(static_cast<uintptr_t>(constructed_ea));
}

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

// Restores the CourseTimer singleton-disposer vtable. When this is the live static
// disposer, clears that slot and sInstance without running ~CourseTimer. Then runs
// the IDisposer base destructor and frees the disposer object when destroy-flag
// bit 0 is set. A null this returns immediately.
// Address: 0x024C15C8
CourseTimer::SingletonDisposer_::~SingletonDisposer_()
{
    const uintptr_t self = static_cast<uintptr_t>(decomp::guest_gpr(3));
    const u32 destroy_flag = decomp::guest_gpr(4);

    if (self == 0u)
        return;

    decomp::be32(self + 0xCu) = kCourseTimerSingletonDisposerVtbl;

    if (self == static_cast<uintptr_t>(decomp::be32(kCourseTimerStaticDisposerEa)))
    {
        decomp::be32(kCourseTimerStaticDisposerEa) = 0u;
        decomp::be32(kCourseTimerSInstanceEa) = 0u;
    }

    decomp::call<void>(kSeadIDisposerDtor, reinterpret_cast<void*>(self), 0);

    if ((destroy_flag & 1u) != 0u)
        decomp::call<void>(kOperatorDelete, reinterpret_cast<void*>(self));
}
