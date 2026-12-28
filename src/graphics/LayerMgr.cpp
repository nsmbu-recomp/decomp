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
