#include <framework/seadDualScreenMethodTreeMgr.h>

#include <prim/seadSafeString.h>

// Address: 0x029FD520
void sead::DualScreenMethodTreeMgr::attachMethod(s32 method_type, MethodTreeNode* node)
{
    if (method_type > 10)
        return;

    switch (method_type)
    {
    case 0:
        mSysCalcNode.pushBackChild_(node);
        break;
    case 1:
        mAppCalcNode.pushBackChild_(node);
        break;
    case 2:
        if (mSysDrawScreen < cScreen_Btm)
            mTopSysDrawNode.pushFrontChild_(node);
        else if (mSysDrawScreen == cScreen_Btm)
            mBtmSysDrawNode.pushFrontChild_(node);
        break;
    case 3:
        if (mAppDrawScreen < cScreen_Btm)
            mTopAppDrawNode.pushFrontChild_(node);
        else if (mAppDrawScreen == cScreen_Btm)
            mBtmAppDrawNode.pushFrontChild_(node);
        break;
    case 4:
        if (mAppDrawScreen < cScreen_Btm)
            mTopAppDrawFinalNode.pushFrontChild_(node);
        else if (mAppDrawScreen == cScreen_Btm)
            mBtmAppDrawFinalNode.pushFrontChild_(node);
        break;
    case 5:
        mTopSysDrawNode.pushBackChild_(node);
        break;
    case 6:
        mTopAppDrawNode.pushBackChild_(node);
        break;
    case 7:
        mTopAppDrawFinalNode.pushBackChild_(node);
        break;
    case 8:
        mBtmSysDrawNode.pushBackChild_(node);
        break;
    case 9:
        mBtmAppDrawNode.pushBackChild_(node);
        break;
    case 10:
        mBtmAppDrawFinalNode.pushBackChild_(node);
        break;
    default:
        break;
    }
}

// Address: 0x029FD620
sead::MethodTreeNode* sead::DualScreenMethodTreeMgr::getRootMethodTreeNode(s32 method_type)
{
    switch (method_type)
    {
    case 0:
        return &mSysCalcNode;
    case 1:
        return &mAppCalcNode;
    case 2:
        if (mSysDrawScreen < cScreen_Btm)
            return &mTopSysDrawNode;
        if (mSysDrawScreen == cScreen_Btm)
            return &mBtmSysDrawNode;
        return nullptr;
    case 3:
        if (mAppDrawScreen < cScreen_Btm)
            return &mTopAppDrawNode;
        if (mAppDrawScreen == cScreen_Btm)
            return &mBtmAppDrawNode;
        return nullptr;
    case 4:
        if (mAppDrawScreen < cScreen_Btm)
            return &mTopAppDrawFinalNode;
        if (mAppDrawScreen == cScreen_Btm)
            return &mBtmAppDrawFinalNode;
        return nullptr;
    case 5:
        return &mTopSysDrawNode;
    case 6:
        return &mTopAppDrawNode;
    case 7:
        return &mTopAppDrawFinalNode;
    case 8:
        return &mBtmSysDrawNode;
    case 9:
        return &mBtmAppDrawNode;
    case 10:
        return &mBtmAppDrawFinalNode;
    default:
        return nullptr;
    }
}

// Address: 0x029FD6F8
void sead::DualScreenMethodTreeMgr::pauseAll(bool pause)
{
    const MethodTreeNode::PauseFlag flag =
        pause ? MethodTreeNode::cPause_Both : MethodTreeNode::cPause_None;

    mRootCalcNode.setPauseFlag(flag);
    mTopRootDrawNode.setPauseFlag(flag);
    mBtmRootDrawNode.setPauseFlag(flag);
}

// Address: 0x029FD890
void sead::DualScreenMethodTreeMgr::pauseAppCalc(bool pause)
{
    const MethodTreeNode::PauseFlag flag =
        pause ? MethodTreeNode::cPause_Both : MethodTreeNode::cPause_None;

    mAppCalcNode.setPauseFlag(flag);
}

// Address: 0x029FD93C
void sead::DualScreenMethodTreeMgr::calc()
{
    mRootCalcNode.call();
}

// Address: 0x029FD944
void sead::DualScreenMethodTreeMgr::drawTop()
{
    mTopRootDrawNode.call();
}

// Address: 0x029FD94C
void sead::DualScreenMethodTreeMgr::drawBtm()
{
    mBtmRootDrawNode.call();
}

// Address: 0x029FC8BC
sead::DualScreenMethodTreeMgr::DualScreenMethodTreeMgr()
    : MethodTreeMgr()
    , mRootCalcNode(getTreeCriticalSection())
    , mSysCalcNode(getTreeCriticalSection())
    , mAppCalcNode(getTreeCriticalSection())
    , mTopRootDrawNode(getTreeCriticalSection())
    , mTopSysDrawNode(getTreeCriticalSection())
    , mTopAppDrawNode(getTreeCriticalSection())
    , mTopAppDrawFinalNode(getTreeCriticalSection())
    , mBtmRootDrawNode(getTreeCriticalSection())
    , mBtmSysDrawNode(getTreeCriticalSection())
    , mBtmAppDrawNode(getTreeCriticalSection())
    , mBtmAppDrawFinalNode(getTreeCriticalSection())
    , mSysDrawScreen(cScreen_Btm)
    , mAppDrawScreen(cScreen_Top)
{
    mRootCalcNode.setName(SafeString("sead::RootCalc"));
    mSysCalcNode.setName(SafeString("sead::SysCalc"));
    mAppCalcNode.setName(SafeString("sead::AppCalc"));
    mTopRootDrawNode.setName(SafeString("sead::TopRootDraw"));
    mTopSysDrawNode.setName(SafeString("sead::TopSysDraw"));
    mTopAppDrawNode.setName(SafeString("sead::TopAppDraw"));
    mTopAppDrawFinalNode.setName(SafeString("sead::TopAppDrawFinal"));
    mBtmRootDrawNode.setName(SafeString("sead::BtmRootDraw"));
    mBtmSysDrawNode.setName(SafeString("sead::BtmSysDraw"));
    mBtmAppDrawNode.setName(SafeString("sead::BtmAppDraw"));
    mBtmAppDrawFinalNode.setName(SafeString("sead::BtmAppDrawFinal"));

    mRootCalcNode.pushBackChild(&mSysCalcNode);
    mRootCalcNode.pushBackChild(&mAppCalcNode);
    mTopRootDrawNode.pushBackChild(&mTopAppDrawNode);
    mTopRootDrawNode.pushBackChild(&mTopAppDrawFinalNode);
    mTopRootDrawNode.pushBackChild(&mTopSysDrawNode);
    mBtmRootDrawNode.pushBackChild(&mBtmAppDrawNode);
    mBtmRootDrawNode.pushBackChild(&mBtmAppDrawFinalNode);
    mBtmRootDrawNode.pushBackChild(&mBtmSysDrawNode);

    mSysCalcNode.setPauseFlag(MethodTreeNode::cPause_None);
    mAppCalcNode.setPauseFlag(MethodTreeNode::cPause_None);
    mTopSysDrawNode.setPauseFlag(MethodTreeNode::cPause_None);
    mTopAppDrawNode.setPauseFlag(MethodTreeNode::cPause_None);
    mTopAppDrawFinalNode.setPauseFlag(MethodTreeNode::cPause_None);
    mBtmSysDrawNode.setPauseFlag(MethodTreeNode::cPause_None);
    mBtmAppDrawNode.setPauseFlag(MethodTreeNode::cPause_None);
    mBtmAppDrawFinalNode.setPauseFlag(MethodTreeNode::cPause_None);
    mRootCalcNode.setPauseFlag(MethodTreeNode::cPause_Both);
    mTopRootDrawNode.setPauseFlag(MethodTreeNode::cPause_Both);
    mBtmRootDrawNode.setPauseFlag(MethodTreeNode::cPause_Both);
}