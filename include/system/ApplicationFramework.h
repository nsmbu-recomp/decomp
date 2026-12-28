#pragma once

#include <framework/cafe/seadGameFrameworkCafe.h>

#include <cafe/procui.h>

#include <basis/seadTypes.h>

// Retail BSS at guest 0x101E7D30; mirrored IM dim state for setDimEnable / isDimEnable.
u8& applicationFrameworkDimEnableFlag();

class ApplicationFramework : public sead::GameFrameworkCafe
{
    SEAD_RTTI_OVERRIDE(ApplicationFramework, sead::GameFrameworkCafe)

public:
    static u32 toSeconds(u32 hours);
    static u32 toHours(u32 seconds);
    static u32 getTimeBeforeAPD();  // In hours, APD = Auto Power Down
    // Address: 0x029C4D34
    static void setDimEnable(bool enable);
    // Address: 0x029C4DA8
    static bool isDimEnable();

public:
    // Address: 0x029C4DB4
    ApplicationFramework(const CreateArg& arg);

    // ProcUIInit(save callback), then sead::Framework::run.
    // Address: 0x029C4F74
    void run(sead::Heap* heap, const sead::TaskBase::CreateArg& root_create_arg, const RunArg& run_arg) override;
    void createProcessMeter(sead::TaskBase* root_task) override;

protected:
    void procDraw_() override;

    // GX2DrawDone, TV/DRC framebuffer copies to display buffers, then TaskMgr afterCalc and LayerMgr parallel calc under Graphics lock.
    // Address: 0x029C5104
    void calc_();
    void procCalc_() override;

    // First-swap TV/DRC enable, base swap, ProcUI release/exit and home-menu transition.
    // Address: 0x029C53F8
    void swapBuffer_() override;

    // Wait until root task or non-hide display state; TaskMgr before/after calc under Graphics lock each iteration; then MethodTreeMgr pauseAll(false).
    // Address: 0x029C5604
    void waitStartDisplayLoop_() override;

protected:
    sead::MultiProcessMeterBar<1>   mLayerMgrCalcMeter; // sead::MultiProcessMeterBar<???>
    sead::MultiProcessMeterBar<1>   _380;               // sead::MultiProcessMeterBar<???>
    bool                            mFirstSwapDone;
    s32                             mProcCalcRate;        // +0x38C positive: extra root calc-node calls; non-positive: decimate procCalc_
    s32                             mProcCalcRateCounter; // +0x390 skip counter when mProcCalcRate <= 0
    ProcUIStatus                    mProcUIStatus;
};
static_assert(sizeof(ApplicationFramework) == 0x398);
