#include <effect/PtclMgr.h>
#include <graphics/LayerMgr.h>
#include <graphics/RenderObjRenderMgr.h>

#include <framework/seadTaskBase.h>
#include <layer/aglLayerEnum.h>
#include <layer/aglRenderer.h>

#include <cstddef>
#include <cstdint>
#include <new>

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

constexpr u32 kTaskBaseCtor = 0x029FFA70u;
constexpr u32 kTreeNodeCtor = 0x029F23D8u;
constexpr u32 kBufferedSafeStringCtor = 0x02A0A2FCu;
constexpr u32 kViewportCtor = 0x02A07230u;
constexpr u32 kOrthoProjectionCtor = 0x02A06518u;
constexpr u32 kOrthoCameraCtor = 0x02A04D54u;
constexpr u32 kCriticalSectionCtor = 0x02A18E64u;
constexpr u32 kRenderObjParallelExecuterCtor = 0x024FD0FCu;
constexpr u32 kOperatorNew = 0x029F1594u;

constexpr u32 kLayerMgrClassId = 0x100BB1C0u;
constexpr u32 kLayerMgrSingletonDisposerVtbl = 0x100BB328u;

constexpr u32 kDrawMethodDisposerVtblEa = 0x101A8054u;
constexpr u32 kDrawMethodDelegateNodeTypeEa = 0x100BAD64u;
constexpr u32 kDrawMethodInamableVtblEa = 0x100BB1BCu;
constexpr u32 kDrawMethodBufferedStringVtblEa = 0x100BAD7Cu;
constexpr u32 kDrawMethodIdisposerVtblEa = 0x100CAE64u;

constexpr u32 kMethodTreeNodeDrawVtblEa = 0x100CADDCu;
constexpr u32 kMethodTreeNodeNamableVtblEa = 0x100CADBCu;
constexpr u32 kMethodTreeNodeDelegateVtblEa = 0x100CADECu;

constexpr u32 kLayerMgrPauseCalcEventFn = 0x024E0EDCu;
constexpr u32 kLayerMgrPauseDrawEventFnA = 0x024E10DCu;
constexpr u32 kLayerMgrPauseDrawEventFnB = 0x024E1180u;

class LayerMgrPauseEventDelegate final : public sead::MethodTreeNode::PauseEventDelegate
{
public:
    LayerMgrPauseEventDelegate(LayerMgr* owner, u32 guest_fn)
        : mOwner(owner)
        , mGuestFn(guest_fn)
    {
    }

    void invoke(sead::MethodTreeNode* node, sead::MethodTreeNode::PauseFlag flag) override
    {
        decomp::call<void>(mGuestFn, mOwner, node, flag);
    }

private:
    LayerMgr* mOwner;
    u32 mGuestFn;
};

void initGuestDelegateHolder16(std::byte* holder)
{
    *reinterpret_cast<u32*>(holder + 0xcu) = 0u;
    *reinterpret_cast<u16*>(holder + 0x8u) = 0u;
    *reinterpret_cast<u16*>(holder + 0xau) = 0u;
    *reinterpret_cast<u32*>(holder) = kDrawMethodDelegateNodeTypeEa;
    *reinterpret_cast<u32*>(holder + 4u) = 0u;
}

void* guestAllocOr(void* object_addr, u32 size)
{
    if (object_addr != nullptr)
        return object_addr;
    return decomp::call<void*>(kOperatorNew, size);
}

void initLayerMgrDrawMethodPieces(LayerMgr& self)
{
    std::byte* const base = reinterpret_cast<std::byte*>(&self);

    decomp::call<void>(kBufferedSafeStringCtor, base + 0x78u);

    if (void* const name_buf = guestAllocOr(base + 0x88u, 8u))
    {
        *reinterpret_cast<u32*>(name_buf) = kDrawMethodInamableVtblEa;
        *reinterpret_cast<u32*>(reinterpret_cast<std::byte*>(name_buf) + 4u) =
            kDrawMethodBufferedStringVtblEa;
    }

    *reinterpret_cast<u32*>(base + 0x90u) = 0u;
    *reinterpret_cast<u32*>(base + 0x94u) = 0u;
    *reinterpret_cast<u32*>(base + 0x84u) = kDrawMethodDisposerVtblEa;

    if (void* const holder = guestAllocOr(base + 0x98u, 0x10u))
        initGuestDelegateHolder16(reinterpret_cast<std::byte*>(holder));

    *reinterpret_cast<u32*>(base + 0x98u) = kDrawMethodIdisposerVtblEa;
}

void constructLayerMgrMethodTreeNode(sead::MethodTreeNode& node)
{
    std::byte* const base = reinterpret_cast<std::byte*>(&node);

    decomp::call<void>(kTreeNodeCtor, &node);
    *reinterpret_cast<sead::MethodTreeNode**>(base + 0x10u) = &node;

    decomp::call<void>(kBufferedSafeStringCtor, base + 0x14u);
    decomp::call<void>(kBufferedSafeStringCtor, base + 0x1cu);

    *reinterpret_cast<u32*>(base + 0x3cu) = 0u;
    *reinterpret_cast<u32*>(base + 0x50u) = kMethodTreeNodeNamableVtblEa;
    *reinterpret_cast<u32*>(base + 0x28u) = kMethodTreeNodeDrawVtblEa;

    *reinterpret_cast<u32*>(base + 0x44u) = 0u;
    *reinterpret_cast<u32*>(base + 0x48u) = 0u;
    *reinterpret_cast<u32*>(base + 0x4cu) = 0u;

    initGuestDelegateHolder16(base + 0x2cu);
    *reinterpret_cast<u32*>(base + 0x2cu) = kMethodTreeNodeDelegateVtblEa;

    node.mCriticalSection = nullptr;
}

void initLayerMgrRenderMgrOffsetList(sead::OffsetList<RenderObjRenderMgr>& list)
{
    std::byte* const node = reinterpret_cast<std::byte*>(&list);
    const u32 node_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(node));
    *reinterpret_cast<u32*>(node + 8u) = 0u;
    *reinterpret_cast<u32*>(node) = node_ea;
    *reinterpret_cast<s32*>(node + 0xcu) = -1;
    *reinterpret_cast<u32*>(node + 4u) = node_ea;
}

void initLayerMgrSingletonDisposerHead(LayerMgr& self)
{
    std::byte* const disposer = reinterpret_cast<std::byte*>(&self.mSingletonDisposer_);
    *reinterpret_cast<u32*>(disposer) = kLayerMgrSingletonDisposerVtbl;
    *reinterpret_cast<u32*>(disposer + 8u) = kLayerMgrSingletonDisposerVtbl;
}

void bindLayerMgrMethodTreePauseDelegate(sead::MethodTreeNode& node,
                                         LayerMgr& owner,
                                         u32 guest_pause_event_fn)
{
    node.lock_();

    auto* const delegate =
        new (&node.mDelegateHolder) LayerMgrPauseEventDelegate(&owner, guest_pause_event_fn);
    node.mPauseEventDelegate = delegate;

    node.unlock_();

    *reinterpret_cast<u32*>(reinterpret_cast<std::byte*>(&node) + 0x14u) = kLayerMgrClassId;
}

struct RenderMgrListFields
{
    sead::ListNode mStartEnd;
    s32 mCount;
    s32 mMemberOffset;
};

static_assert(sizeof(RenderMgrListFields) == sizeof(sead::OffsetList<RenderObjRenderMgr>),
              "RenderMgrListFields must mirror sead::OffsetList<RenderObjRenderMgr>");

u32& layerMgrGuestWordAt4354(LayerMgr& self)
{
    return *reinterpret_cast<u32*>(reinterpret_cast<std::byte*>(&self.mSingletonDisposer_) + 0xCu);
}

} // namespace

// Address: 0x024E015C
LayerMgr::LayerMgr(const sead::TaskConstructArg& arg)
    : sead::TaskBase(arg)
    , mDrawMethod()
    , _b8(nullptr)
    , _10c(nullptr)
    , _160(nullptr)
    , mViewport()
    , mProjection()
    , mCamera()
    , mIsDRCUniqueView(false)
    , mRenderMgr()
    , mCriticalSection()
    , mRenderObjParallelExecuter{}
    , mSingletonDisposer_()
{
    decomp::call<void>(kTaskBaseCtor, this, &arg, kLayerMgrClassId);

    initLayerMgrDrawMethodPieces(*this);

    constructLayerMgrMethodTreeNode(_b8);
    constructLayerMgrMethodTreeNode(_10c);
    constructLayerMgrMethodTreeNode(_160);

    decomp::call<void>(kViewportCtor, &mViewport);
    decomp::call<void>(kOrthoProjectionCtor, &mProjection);
    decomp::call<void>(kOrthoCameraCtor, &mCamera);

    initLayerMgrRenderMgrOffsetList(mRenderMgr);

    decomp::call<void>(kCriticalSectionCtor, &mCriticalSection);

    decomp::call<void>(kRenderObjParallelExecuterCtor, mRenderObjParallelExecuter);

    initLayerMgrSingletonDisposerHead(*this);

    _b8.setPauseFlag(sead::MethodTreeNode::cPause_Both);
    _10c.setPauseFlag(sead::MethodTreeNode::cPause_Both);
    _160.setPauseFlag(sead::MethodTreeNode::cPause_Both);

    bindLayerMgrMethodTreePauseDelegate(_b8, *this, kLayerMgrPauseCalcEventFn);
    bindLayerMgrMethodTreePauseDelegate(_10c, *this, kLayerMgrPauseDrawEventFnA);
    bindLayerMgrMethodTreePauseDelegate(_160, *this, kLayerMgrPauseDrawEventFnB);

    mSingletonDisposer_.mIsSetAsSingleton_ = false;
    layerMgrGuestWordAt4354(*this) = 1u;
    mRenderMgr.initOffset(static_cast<s32>(offsetof(RenderObjRenderMgr, mListNode)));
}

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