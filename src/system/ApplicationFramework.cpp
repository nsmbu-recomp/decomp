#include <graphics/LayerMgr.h>
#include <input/SysControllerMgr.h>
#include <sound/SndSceneMgr.h>
#include <system/ApplicationFramework.h>
#include <system/CommentMgr.h>
#include <system/SaveMgr.h>

#include <audio/seadAudioMgr.h>
#include <audio/cafe/seadAudioSystemCafe.h>
#include <controller/seadControllerMgr.h>
#include <controller/cafe/seadCafeWPadDeviceCafe.h>
#include <framework/seadDualScreenMethodTreeMgr.h>
#include <framework/seadTaskMgr.h>
#include <gfx/cafe/seadGraphicsCafe.h>

#include <cafe/base/PPCArch.h>
#include <cafe/pads/kpad/kpad.h>

#include <nn/act.h>
#include <nn/boss.h>
#include <nn/ffl.h>

// Address: 0x029C4DB4
ApplicationFramework::ApplicationFramework(const CreateArg& arg)
    : sead::GameFrameworkCafe(arg)
    , mFirstSwapDone(false)
    , mProcCalcRate(1)
    , mProcCalcRateCounter(0)
    , mProcUIStatus(PROCUI_STATUS_FOREGROUND)
{
}

extern "C" void IMEnableDim(void);
extern "C" void IMDisableDim(void);
extern "C" void OSSavesDone_ReadyToRelease(void);
extern "C" void WPADSetAutoSleepTime(s32 minutes);
extern "C" void WPADResetAutoSleepTimeCount(s32 channel);

u8& applicationFrameworkDimEnableFlag()
{
    return *reinterpret_cast<u8*>(static_cast<uintptr_t>(0x101E7D30u));
}

namespace {

// ProcUI save callback: wait until SaveMgr is idle, then tell coreinit saves may release.
// Address: 0x029C4EB8
void ProcUISaveCallback()
{
    SaveMgr* save_mgr = SaveMgr::instance();
    if (save_mgr != nullptr)
    {
        sead::TickSpan tick_span_100_msec = sead::TickSpan::makeFromMilliSeconds(100);
        while (save_mgr->isSaving())
            sead::Thread::sleep(tick_span_100_msec);
    }
    OSSavesDone_ReadyToRelease();
}

}

// Address: 0x029C4F74
void ApplicationFramework::run(sead::Heap* heap, const sead::TaskBase::CreateArg& root_create_arg, const RunArg& run_arg)
{
    ProcUIInit(ProcUISaveCallback);
    sead::Framework::run(heap, root_create_arg, run_arg);
}

void ApplicationFramework::createProcessMeter(sead::TaskBase* root_task)
{
    sead::GameFramework::createProcessMeter(root_task);
}

// Address: 0x029C4DA8
bool ApplicationFramework::isDimEnable()
{
    return applicationFrameworkDimEnableFlag() != 0;
}

// Address: 0x029C4D34
void ApplicationFramework::setDimEnable(bool enable)
{
    u8& dim_flag = applicationFrameworkDimEnableFlag();
    const u8 enable_byte = static_cast<u8>(enable);

    if (dim_flag == enable_byte)
        return;

    if (enable)
    {
        IMEnableDim();
        WPADSetAutoSleepTime(5);
        WPADResetAutoSleepTimeCount(0);
    }
    else
    {
        IMDisableDim();
        WPADSetAutoSleepTime(0);
    }

    dim_flag = enable_byte;
}

// Address: 0x029C4FE4
void ApplicationFramework::procDraw_()
{
    sead::DualScreenMethodTreeMgr* method_tree_mgr =
        sead::DynamicCast<sead::DualScreenMethodTreeMgr>(getMethodTreeMgr());

    GX2SampleTopGPUCycle(&(mGpuCounters[cGpuCounter_TVDrawBegin]));
    {
        if (mDefaultFrameBuffer != nullptr)
            mDefaultFrameBuffer->bind();

        method_tree_mgr->drawTop();
    }
    GX2SampleBottomGPUCycle(&(mGpuCounters[cGpuCounter_TVDrawEnd]));

    isScreenShotBusy();

    GX2SampleTopGPUCycle(&(mGpuCounters[cGpuCounter_DRCDrawBegin]));
    {
        if (mDefaultFrameBufferDRC != nullptr)
            mDefaultFrameBufferDRC->bind();

        method_tree_mgr->drawBtm();
    }
    GX2SampleBottomGPUCycle(&(mGpuCounters[cGpuCounter_DRCDrawEnd]));

    isScreenShotBusy();

    GX2SetContextState(sead::GraphicsCafe::instance()->getGX2ContextState());
    GX2Flush();
}

// Address: 0x029C5104
void ApplicationFramework::calc_()
{
    GX2DrawDone();

    if (mFrameBuffer != nullptr)
    {
        mFrameBuffer->copyToDisplayBuffer(mDisplayBuffer);
        mFrameBuffer = nullptr;
    }
    else if (mDefaultFrameBuffer != nullptr)
    {
        mDefaultFrameBuffer->copyToDisplayBuffer(mDisplayBuffer);
    }

    GX2SetContextState(sead::GraphicsCafe::instance()->getGX2ContextState());

    if (mFrameBufferDRC != nullptr)
    {
        mFrameBufferDRC->copyToDisplayBuffer(mDisplayBufferDRC);
        mFrameBufferDRC = nullptr;

        if (mDefaultFrameBufferDRC != nullptr)
            mDefaultFrameBufferDRC->copyToDisplayBuffer(mDisplayBufferDRC);
    }
    else if (mDefaultFrameBufferDRC != nullptr)
    {
        mDefaultFrameBufferDRC->copyToDisplayBuffer(mDisplayBufferDRC);

        if (mFrameBufferDRC != nullptr)
        {
            mFrameBufferDRC->copyToDisplayBuffer(mDisplayBufferDRC);
            mFrameBufferDRC = nullptr;
        }
        else
        {
            mDefaultFrameBufferDRC->copyToDisplayBuffer(mDisplayBufferDRC);
        }
    }

    GX2SetContextState(sead::GraphicsCafe::instance()->getGX2ContextState());
    GX2Flush();

    getTaskMgr()->afterCalc();

    LayerMgr* layer_mgr = LayerMgr::instance();

    sead::Graphics::instance()->lockDrawContext();
    {
        layer_mgr->calcParallelExec(&mLayerMgrCalcMeter);
    }
    sead::Graphics::instance()->unlockDrawContext();
}

// Address: 0x029C52CC
void ApplicationFramework::procCalc_()
{
    LayerMgr* layer_mgr = LayerMgr::instance();

    if (mProcCalcRate > 0)
    {
        if (layer_mgr != nullptr)
            layer_mgr->clearRenderMgr();

        sead::GameFrameworkCafe::procCalc_();

        sead::MethodTreeNode* app_calc_node = getMethodTreeMgr()->getRootMethodTreeNode(1);
        for (s32 i = 1; i < mProcCalcRate; i++)
            app_calc_node->call();
    }
    else
    {
        s32 v = mProcCalcRateCounter + 1;
        if (v < -mProcCalcRate)
        {
            mProcCalcRateCounter = v;
            return;
        }

        if (layer_mgr != nullptr)
            layer_mgr->clearRenderMgr();

        sead::GameFrameworkCafe::procCalc_();

        mProcCalcRateCounter = 0;
    }

    if (layer_mgr != nullptr)
    {
        layer_mgr->calcDL();
        calc_();
    }
}

// Address: 0x029C53F8
void ApplicationFramework::swapBuffer_()
{
    if (!mFirstSwapDone && mDisplayState == cDisplayState_Show)
    {
        mFirstSwapDone = true;
        mDisplayState = cDisplayState_Ready;
        GX2SetTVEnable(GX2_ENABLE);
        GX2SetDRCEnable(GX2_ENABLE);
    }

    sead::GameFrameworkCafe::swapBuffer_();

    bool dim_enable = isDimEnable();
    ProcUIStatus prev_procui_status = mProcUIStatus;

    if (mProcUIStatus == PROCUI_STATUS_RELEASING)
    {
        if (SndSceneMgr::instance() != nullptr)
            SndSceneMgr::instance()->enterHBM();

        setDimEnable(true);

        SysControllerMgr::instance()->enterHBM();

        ProcUIDrawDoneRelease();

        sead::Graphics::instance()->lockDrawContext();

        prev_procui_status = mProcUIStatus;
    }

    mProcUIStatus = ProcUIProcessMessages(true);

    if (mProcUIStatus == PROCUI_STATUS_EXIT)
    {
        ProcUIShutdown();

        if (SndSceneMgr::instance() != nullptr)
            SndSceneMgr::instance()->exit();

        if (sead::AudioMgr::instance() != nullptr)
        {
            sead::AudioSystemCafe* audio_system = sead::DynamicCast<sead::AudioSystemCafe>(sead::AudioMgr::instance()->getAudioSystem());
            if (audio_system != nullptr)
                audio_system->forceQuit();
        }

        FFLFlushQuota();

        nn::boss::Finalize();
        nn::act::Finalize();

        OSBlockThreadsOnExit();
        __PPCExit(-1);
    }

    if (prev_procui_status == PROCUI_STATUS_RELEASING)
    {
        if (mProcUIStatus == PROCUI_STATUS_FOREGROUND)
        {
            GX2SetContextState(sead::GraphicsCafe::instance()->getGX2ContextState());

            GX2SetTVEnable(GX2_ENABLE);
            GX2SetDRCEnable(GX2_ENABLE);

            setDimEnable(dim_enable);

            if (SndSceneMgr::instance() != nullptr)
                SndSceneMgr::instance()->exitHBM();

            {
                SysControllerMgr::instance()->exitHBM();

                for (s32 i = 0; i < 4; i++)
                    KPADDisableDPD(i);

                if (sead::ControllerMgr::instance() != nullptr)
                    sead::ControllerMgr::instance()->getControlDeviceAs<sead::CafeWPadDevice*>()->setFreezeCounter(1);
            }

            if (CommentMgr::instance() != nullptr)
                CommentMgr::instance()->_7dd = 1;
        }

        sead::Graphics::instance()->unlockDrawContext();
    }
}

// Address: 0x029C5604
void ApplicationFramework::waitStartDisplayLoop_()
{
    sead::TickSpan tick_span_10_msec = sead::TickSpan::makeFromMilliSeconds(10);
    while (true)
    {
        sead::Graphics::instance()->lockDrawContext();
        {
            getTaskMgr()->beforeCalc();
            getTaskMgr()->afterCalc();
        }
        sead::Graphics::instance()->unlockDrawContext();

        if (getTaskMgr()->getRootTask() != nullptr || mDisplayState != cDisplayState_Hide)
            break;

        sead::Thread::sleep(tick_span_10_msec);
    }

    getMethodTreeMgr()->pauseAll(false);
}
