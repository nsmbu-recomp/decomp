#pragma once

#include <player/PlayerEnum.h>

#include <container/seadPtrArray.h>
#include <container/seadTList.h>
#include <effect/EffectID.h>
#include <heap/seadDisposer.h>
#include <math/seadMatrix.h>

namespace sead { namespace ptcl {

class PtclSystem;

} } // namespace sead::ptcl

namespace nw { namespace eft {

struct  EmitterInstance;
struct  PtclInstance;
struct  PtclStripe;
class   EmitterSet;
class   Handle;

} } // namespace nw::eft

namespace agl {

class TextureSampler;

namespace lyr {

class RenderInfo;

} } // namespace agl::lyr

class   EffectObj;
class   EffectObjBase;
class   PtclEmitterColorMgr;
class   PtclParallelExecuter;
struct  PtclParam;
class   PtclParamMgr;

class PtclMgr
{
    // createInstance()                             Address: 0x022AC738
    // deleteInstance()                             Address: Deleted
    // sInstance                                    Address: 0x101CD3A8
    // SingletonDisposer_::~SingletonDisposer_()    Address: 0x022ADADC
    // SingletonDisposer_::sStaticDisposer          Address: 0x101CD3AC
    // SingletonDisposer_::vtbl                     Address: 0x10058B48
    SEAD_SINGLETON_DISPOSER(PtclMgr)

public:
    class PlayerNoSetter
    {
    public:
        PlayerNoSetter(s32 player_no)
            : mPrevPlayerNo(PtclMgr::instance()->mPlayerNo)
        {
            if (0 <= player_no && player_no < cPlayerNum)
                PtclMgr::instance()->mPlayerNo = player_no;
        }

        ~PlayerNoSetter()
        {
            PtclMgr::instance()->mPlayerNo = mPrevPlayerNo;
        }

    private:
        s32 mPrevPlayerNo;
    };
    static_assert(sizeof(PlayerNoSetter) == 4);

public:
    // Address: 0x022AC634
    PtclMgr();
    // Address: 0x022AC854
    ~PtclMgr();

    // Address: 0x022AC7B8
    void cleanUp();

    sead::ptcl::PtclSystem* getPtclSystem()
    {
        return mPtclSystem;
    }

    // Address: 0x022AC984
    void updateAmbientLight(bool update_emitter = true);

    // Address: 0x022ACA14
    static s32 compare(const nw::eft::EmitterInstance* a, const nw::eft::EmitterInstance* b);

    // Address: 0x022ACA44
    void draw(const agl::lyr::RenderInfo& render_info, s32 type, const sead::PtrArray<nw::eft::EmitterInstance>* emitters = nullptr);

    // Address: 0x022ACE58
    s32 getEmitterSetGroupID(s32 set_id, u32 res_id = 0) const;

    // Address: 0x022ACF0C
    void enterScene(sead::Heap* heap);

    // Address: 0x022AD370
    void enableDisplayList();

    void enableDraw()
    {
        mIsDrawDisable = false;
    }

    // Address: 0x022AD37C
    void pushBackDrawMethod();

    // Address: 0x022AD434
    void exitScene();

    // Address: 0x022ACE84
    void setUserDataCallbacks();
    // Address: 0x022AD468
    void resetUserDataCallbacks();

    // Address: 0x022AD4E0
    void execute();

    // Address: 0x022AD8BC
    void drawRange(const agl::lyr::RenderInfo& render_info, s32 typeMin, s32 typeMax);

    // Address: 0x022AD948
    bool createEmitterSet(nw::eft::Handle* handle, const sead::Matrix34f& mtxRT, EffectID id);

    // Address: 0x022AD930
    const PtclParam* getParam(EffectID id) const;

    // Address: 0x022ADA08
    void setFrameBufferTexture(const agl::TextureSampler& sampler, f32 x_offset = 0.0f, f32 y_offset = 0.0f, f32 x_scale = 1.0f, f32 y_scale = 1.0f);

protected:
    // Address: 0x022AC8F8
    void setEmitterColor_(nw::eft::EmitterSet* emitter_set);

protected:
    sead::ptcl::PtclSystem*                             mPtclSystem;
    PtclParallelExecuter*                               mParallelExecuter;
    PtclEmitterColorMgr*                                mEmitterColorMgr;
    PtclParamMgr*                                       mParamMgr;
    sead::TList<EffectObjBase*>                         mEffects;
    sead::FixedPtrArray<nw::eft::EmitterInstance, 256>  mEmitter1;
    sead::FixedPtrArray<nw::eft::EmitterInstance, 256>  mEmitter2;
    s32                                                 mPlayerNo;
    bool                                                mIsUseDisplayList;
    bool                                                mIsDrawDisable;
    bool                                                mIsUseParallel;

    friend class EffectObj;
};
static_assert(sizeof(PtclMgr) == 0x84C);

// Kills every live emitter in one particle-system group, then clears that
// group's emitter-set tail and head. Walks the group emitter list and calls
// 0x02A8001C on each node. PtclMgr::cleanUp calls this once per effect group.
// Address: 0x02A80158
void sub_02A80158(sead::ptcl::PtclSystem* ptcl_system, u32 group);

// Kills one live emitter: queues its particle list and child-particle list
// for removal, decrements the emitter-set live count, unlinks the emitter
// from its group list, and runs particle removal. sub_02A80158 calls this
// on each emitter node.
// Address: 0x02A8001C
void sub_02A8001C(sead::ptcl::PtclSystem* ptcl_system, nw::eft::EmitterInstance* emitter);

// Queues one particle on a particle system's per-core remove list: indexes
// the list from the core argument, stores the particle pointer in the next
// slot, increments that core's count, and clears the particle life word.
// Kill-emitter 0x02A8001C calls this for each particle.
// Address: 0x02A77A6C
void sub_02A77A6C(sead::ptcl::PtclSystem* ptcl_system, nw::eft::PtclInstance* ptcl, u32 core);

// Processes queued particle removals on a particle system. Walks the three
// per-core remove lists, unlinks each particle from its emitter, runs the
// particle-remove callback when one is set, frees any stripe, and clears the
// lists. Kill-emitter 0x02A8001C calls this after it unlinks the emitter.
// Address: 0x02A7771C
void sub_02A7771C(sead::ptcl::PtclSystem* ptcl_system);

// Unlinks one particle stripe from its particle-system group list. Clears
// the stripe resource pointer, reads the stripe group index, and removes
// the stripe from the head list at this+0x430. Particle-remove 0x02A7771C
// calls this when a particle still owns a stripe.
// Address: 0x02A776C4
void sub_02A776C4(sead::ptcl::PtclSystem* ptcl_system, nw::eft::PtclStripe* stripe);

// Returns the particle-remove callback for an emitter. When the override
// pair at this+0x8A8 and this+0x8AC is not both -1, returns the table entry
// at this+0x8F0 indexed by the word at +0x8AC. Otherwise reads the callback
// id from emitter+0xE8 then +0x34, returns 0 when that id is -1, and
// otherwise returns the same table entry. Particle-remove 0x02A7771C calls
// this before it invokes the callback.
// Address: 0x02A8046C
u32 sub_02A8046C(sead::ptcl::PtclSystem* ptcl_system, nw::eft::EmitterInstance* emitter);

// Copies zoom from this+0x10 into zoom_out, writes left from this+0x1C as
// screen min X, and writes the remaining screen floats from width at
// this+0x14, height at this+0x18, and bottom at this+0x20: min Y is bottom
// minus height, max X is left plus width, and max Y is that min Y plus
// height. Config manager write-zoom-screen 0x029AC3F0 selects a nested
// pointer and branches here. BgScrollMgr::sub_029A63C0 reaches this
// through that thunk.
// Address: 0x029ABCE0
void sub_029ABCE0(void* self, f32* zoom_out, f32* screen);
