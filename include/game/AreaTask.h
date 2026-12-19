#pragma once

#include <framework/seadCalculateTask.h>
#include <framework/seadTaskMgr.h>
#include <layer/aglRenderInfo.h>
#include <math/seadBoundBox.h>

struct MapActorData;

// Address: 0x024B6320
const MapActorData* findMapActorAreaHook_1E6ForCurrentArea();

// vtbl Address: 0x100B6984
class AreaTask : public sead::CalculateTask
{
    // setInstance_()                               Address: 0x024B5378
    // deleteInstance()                             Address: Deleted
    // sInstance                                    Address: 0x101D1598
    // SingletonDisposer_::~SingletonDisposer_()    Address: 0x024B5228
    SEAD_TASK_SINGLETON_DISPOSER(AreaTask)

public:
    // Address: 0x024B5398
    AreaTask(const sead::TaskConstructArg& arg);
    // Address: 0x024B5254
    virtual ~AreaTask();

    sead::BoundBox2f& getBound() { return mBound; }
    const sead::BoundBox2f& getBound() const { return mBound; }

    u32 getLoopType() const { return mLoopType; }
    // Address: 0x024B5B20
    void setLoopType();

    // Address: 0x024B5B84
    void setupMapActorAreaHook_1E6();

    // Address: 0x024B814C
    void setCourseOut();

    // Address: 0x024B7808
    void requestCourseOut_Down();
    // Address: 0x024B77DC
    void requestCourseOut_Normal();
    // Address: 0x024B8158
    void requestCourseOut_Secret();
    // Address: 0x024B8184
    void requestCourseOut_TreasureChest();
    // Address: 0x024B81AC
    void requestCourseOut_TreasureChestFail();
    // Address: 0x024B81D4
    void requestCourseOut_Subject();

    // Address: 0x024B84A8
    void drawLayer3D(const agl::lyr::RenderInfo& render_info);
    // Address: 0x024B8B98
    void debugDraw(const agl::lyr::RenderInfo& render_info);

    // Address: 0x024B8034
    f32 getLoopPosX(f32 x);

    // Area-enter prepare: bind CourseInfo, create area managers, spawn MapActors, and mark prepare done.
    // Address: 0x024B5D30
    void prepare();

    // Per-frame area calculate: pause and course-out checks, then manager ticks including ActorCreateMgr::update_.
    // Address: 0x024B6E68
    void calc() override;

    // Area-exit teardown: drop particles, players, actors, coin and texture draw, event requests, and 3D/FinalKoopa render-mgr flags.
    // Address: 0x024B7F14
    void exit() override;

private:
    u8                      _c8;
    bool                    mIsPrepareDone;
    u8                      _ca;
    u8                      _cb;
    u8                      mControllerStorage[0x650];
    sead::BoundBox2f        mBound;
    u32                     mLoopType;
    u32                     _730[(0xBE4 - 0x730) / sizeof(u32)];
};
static_assert(sizeof(AreaTask) == 0xBE4);
