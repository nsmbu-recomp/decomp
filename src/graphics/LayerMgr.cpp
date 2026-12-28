#include <effect/PtclMgr.h>
#include <graphics/LayerMgr.h>

#include <layer/aglLayerEnum.h>
#include <layer/aglRenderer.h>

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
