#include <effect/PtclMgr.h>
#include <graphics/LayerMgr.h>
#include <graphics/RenderObjRenderMgr.h>

#include <layer/aglLayerEnum.h>
#include <layer/aglRenderer.h>

namespace {

// Retail PtclMgr::mIsUseDisplayList (header layout differs before this offset).
constexpr u32 kPtclMgrIsUseDisplayListOff = 0x848u;

constexpr u32 kPtclMgrDisplayListCalc = 0x2A7E158u;
constexpr u32 kAglRendererCalcGpuJob = 0x2A3AAA8u;

constexpr u32 kRenderObjParallelExecuterReset = 0x024FD4A0u;
constexpr u32 kRenderObjParallelExecuterAppend = 0x024FD4ACu;
constexpr u32 kRenderObjParallelExecuterRun = 0x024FD610u;
constexpr u32 kRenderObjParallelExecuterJobCountOff = 0x4000u;
constexpr u32 kMiiCentralMgrInstance = 0x101D2CC4u;
constexpr u32 kMiiModelGpuInitializerCalc = 0x024E9D6Cu;
constexpr u32 kMiiCentralMgrModelGpuInitializerOff = 0x24u;
constexpr u32 kOSMemoryBarrier = 0x02B078F8u;
constexpr u32 kParallelExecJobLimit = 0x1000u;

constexpr u32 kListNodeUnlink = 0x029F1A70u;
constexpr u32 kMethodTreeNodeLock = 0x029FF410u;
constexpr u32 kMethodTreeNodeUnlock = 0x029FF420u;
constexpr u32 kMethodTreeNodeDetachAll = 0x029FF430u;
constexpr u32 kTaskBaseGetMethodTreeMgr = 0x029FF888u;
constexpr u32 kTaskBaseAttachMethod = 0x029FF898u;
constexpr u32 kMethodTreeMgrLockMutex = 0x02A18F20u;
constexpr u32 kMethodTreeMgrUnlockMutex = 0x02A18F54u;

struct RenderMgrListFields
{
    sead::ListNode mStartEnd;
    s32 mCount;
    s32 mMemberOffset;
};

static_assert(sizeof(RenderMgrListFields) == sizeof(sead::OffsetList<RenderObjRenderMgr>),
              "RenderMgrListFields must mirror sead::OffsetList<RenderObjRenderMgr>");

} // namespace

// Address: 0x024E0E50
void LayerMgr::clearRenderMgr()
{
    mCriticalSection.lock();
    for (sead::OffsetList<RenderObjRenderMgr>::iterator itr = mRenderMgr.begin(),
         itr_end = mRenderMgr.end();
         itr != itr_end;
         ++itr)
    {
        itr->clear();
    }
    mCriticalSection.unlock();
}

// Address: 0x024E0F84
void LayerMgr::calcDL()
{
    if (PtclMgr* ptcl_mgr = PtclMgr::instance())
    {
        const u8* ptcl = reinterpret_cast<const u8*>(ptcl_mgr);
        if (ptcl[kPtclMgrIsUseDisplayListOff] != 0)
            decomp::call<void>(kPtclMgrDisplayListCalc, ptcl_mgr->getPtclSystem(), 1u);
    }

    agl::lyr::Renderer* renderer = agl::lyr::Renderer::instance();
    decomp::call<void>(kAglRendererCalcGpuJob, renderer, agl::lyr::cDisplayType_Top_TV);
    decomp::call<void>(kAglRendererCalcGpuJob, renderer, agl::lyr::cDisplayType_Bottom_DRC);
}

// Address: 0x024E0FEC
void LayerMgr::calcParallelExec(sead::ProcessMeterBarBase* /*meter*/)
{
    u8* const parallel = reinterpret_cast<u8*>(mRenderObjParallelExecuter);
    void** const job_slots = reinterpret_cast<void**>(parallel);
    u32* const job_count =
        reinterpret_cast<u32*>(parallel + kRenderObjParallelExecuterJobCountOff);

    decomp::call<void>(kRenderObjParallelExecuterReset, parallel);

    if (*job_count < kParallelExecJobLimit)
    {
        const u32 index = (*job_count)++;
        job_slots[index] = &mGpuCalcObjTV;
    }

    if (*job_count < kParallelExecJobLimit)
    {
        const u32 index = (*job_count)++;
        job_slots[index] = &mGpuCalcObjDRC;
    }

    mCriticalSection.lock();
    for (sead::OffsetList<RenderObjRenderMgr>::iterator itr = mRenderMgr.begin(),
         itr_end = mRenderMgr.end();
         itr != itr_end;
         ++itr)
    {
        decomp::call<void>(kRenderObjParallelExecuterAppend, parallel, &*itr);
    }
    mCriticalSection.unlock();

    decomp::call<void>(kRenderObjParallelExecuterRun, parallel);

    const u32 mii_central_mgr = decomp::be32(kMiiCentralMgrInstance);
    if (mii_central_mgr != 0)
        decomp::call<void>(kMiiModelGpuInitializerCalc,
                             mii_central_mgr + kMiiCentralMgrModelGpuInitializerOff);

    decomp::call<void>(kOSMemoryBarrier);
}

// Address: 0x024E1260
void LayerMgr::removeRenderMgr(RenderObjRenderMgr* render_mgr)
{
    mCriticalSection.lock();

    RenderMgrListFields& list = *reinterpret_cast<RenderMgrListFields*>(&mRenderMgr);
    void* const node = sead::PtrUtil::addOffset(render_mgr, list.mMemberOffset);
    decomp::call<void>(kListNodeUnlink, node);
    list.mCount -= 1;

    mCriticalSection.unlock();
}

// Address: 0x024E12C8
void LayerMgr::pauseCalc(bool pause)
{
    decomp::call<void>(kMethodTreeNodeLock, &_b8);

    const sead::MethodTreeNode::PauseFlag flag =
        pause ? sead::MethodTreeNode::cPause_Self : sead::MethodTreeNode::cPause_None;

    if (sead::MethodTreeNode::PauseEventDelegate* delegate = _b8.mPauseEventDelegate)
        delegate->invoke(&_b8, flag);

    _b8.mPauseFlag.setDirect(flag);

    decomp::call<void>(kMethodTreeNodeUnlock, &_b8);
}

// Address: 0x024E1374
void LayerMgr::pauseDraw(bool pause)
{
    decomp::call<void>(kMethodTreeNodeLock, &_10c);

    const sead::MethodTreeNode::PauseFlag flag =
        pause ? sead::MethodTreeNode::cPause_Self : sead::MethodTreeNode::cPause_None;

    if (sead::MethodTreeNode::PauseEventDelegate* delegate = _10c.mPauseEventDelegate)
        delegate->invoke(&_10c, flag);

    _10c.mPauseFlag.setDirect(flag);

    decomp::call<void>(kMethodTreeNodeUnlock, &_10c);

    decomp::call<void>(kMethodTreeNodeLock, &_160);

    if (sead::MethodTreeNode::PauseEventDelegate* delegate = _160.mPauseEventDelegate)
        delegate->invoke(&_160, flag);

    _160.mPauseFlag.setDirect(flag);

    decomp::call<void>(kMethodTreeNodeUnlock, &_160);
}

// Address: 0x024E14D0
void LayerMgr::attachCalcImpl()
{
    sead::MethodTreeMgr* mgr =
        decomp::call<sead::MethodTreeMgr*>(kTaskBaseGetMethodTreeMgr, this);

    decomp::call<void>(kMethodTreeMgrLockMutex, mgr);
    decomp::call<void>(kTaskBaseAttachMethod, this, static_cast<s32>(0), &_b8);
    decomp::call<void>(kMethodTreeMgrUnlockMutex, mgr);
}

// Address: 0x024E1524
void LayerMgr::attachDrawImpl()
{
    sead::MethodTreeMgr* mgr =
        decomp::call<sead::MethodTreeMgr*>(kTaskBaseGetMethodTreeMgr, this);

    decomp::call<void>(kMethodTreeMgrLockMutex, mgr);
    decomp::call<void>(kTaskBaseAttachMethod, this, static_cast<s32>(7), &_10c);
    decomp::call<void>(kTaskBaseAttachMethod, this, static_cast<s32>(10), &_160);
    decomp::call<void>(kMethodTreeMgrUnlockMutex, mgr);
}

// Address: 0x024E1588
void LayerMgr::detachCalcImpl()
{
    decomp::call<void>(kMethodTreeNodeDetachAll, &_b8);
}

// Address: 0x024E1590
void LayerMgr::detachDrawImpl()
{
    decomp::call<void>(kMethodTreeNodeDetachAll, &_10c);
    decomp::call<void>(kMethodTreeNodeDetachAll, &_160);
}

// Address: 0x024E1498
sead::MethodTreeNode* LayerMgr::getMethodTreeNode(s32 method_type)
{
    const u32 type = static_cast<u32>(method_type);

    if (type <= 1u)
        return &_b8;
    if (type <= 7u)
        return &_10c;
    if (type <= 10u)
        return &_160;
    return nullptr;
}
