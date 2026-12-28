#ifndef SEAD_DUALSCREEN_METHODTREEMGR_H_
#define SEAD_DUALSCREEN_METHODTREEMGR_H_

#include <framework/seadMethodTree.h>
#include <framework/seadMethodTreeMgr.h>

namespace sead {

class DualScreenMethodTreeMgr : public MethodTreeMgr
{
    SEAD_RTTI_OVERRIDE(DualScreenMethodTreeMgr, MethodTreeMgr)

public:
    enum Screen
    {
        cScreen_Top = 0,
        cScreen_Btm,
        cScreen_Num
    };

public:
    // Address: 0x029FC8BC
    DualScreenMethodTreeMgr();
    virtual ~DualScreenMethodTreeMgr();

    Screen getSysDrawScreen() const
    {
        return mSysDrawScreen;
    }

    void setSysDrawScreen(Screen screen)
    {
        mSysDrawScreen = screen;
    }

    Screen getAppDrawScreen() const
    {
        return mAppDrawScreen;
    }

    void setAppDrawScreen(Screen screen)
    {
        mAppDrawScreen = screen;
    }

    // Address: 0x029FD520
    void attachMethod(s32, MethodTreeNode*) override;
    // Address: 0x029FD620
    MethodTreeNode* getRootMethodTreeNode(s32) override;
    // Address: 0x029FD6F8
    void pauseAll(bool) override;
    // Address: 0x029FD890
    void pauseAppCalc(bool) override;

    // Address: 0x029FD93C
    void calc();
    // Address: 0x029FD944
    void drawTop();
    // Address: 0x029FD94C
    void drawBtm();

protected:
    MethodTreeNode mRootCalcNode;
    MethodTreeNode mSysCalcNode;
    MethodTreeNode mAppCalcNode;
    MethodTreeNode mTopRootDrawNode;
    MethodTreeNode mTopSysDrawNode;
    MethodTreeNode mTopAppDrawNode;
    MethodTreeNode mTopAppDrawFinalNode;
    MethodTreeNode mBtmRootDrawNode;
    MethodTreeNode mBtmSysDrawNode;
    MethodTreeNode mBtmAppDrawNode;
    MethodTreeNode mBtmAppDrawFinalNode;
    Screen mSysDrawScreen;
    Screen mAppDrawScreen;
};
#ifdef cafe
static_assert(sizeof(DualScreenMethodTreeMgr) == 0x3E4, "sead::DualScreenMethodTreeMgr size mismatch");
#endif // cafe

} // namespace sead

#endif // SEAD_DUALSCREEN_METHODTREEMGR_H_
