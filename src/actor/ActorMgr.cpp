#include <actor/ActorMgr.h>
#include <actor/ActorFindFunc.h>
#include <actor/Profile.h>
#include <item/ItemBase.h>
#include <map_obj/ChibiYoshiBase.h>
#include <player/Yoshi.h>

#include <heap/seadFrameHeap.h>
#include <heap/seadHeapMgr.h>
#include <heap/seadUnitHeap.h>

namespace {

constexpr u32 kActorMgrSingletonDisposerVtbl = 0x10000CD0u;
constexpr u32 kSeadIDisposerDtor = 0x02A0A384u;
constexpr u32 kOperatorDelete = 0x029F1748u;

}  // namespace

ActorMgr* ActorMgr::sInstance = nullptr;
ActorMgr::SingletonDisposer_* ActorMgr::SingletonDisposer_::sStaticDisposer = nullptr;

// Address: 0x02008CB4
ActorMgr* ActorMgr::createInstance(sead::Heap* heap)
{
    if (sInstance != nullptr)
        return sInstance;

    void* const allocated = decomp::call<void*>(0x029F18DCu, 0x6A44u, heap, 4u);

    if (allocated != nullptr)
    {
        decomp::call<void>(0x02A0A2FCu, allocated);
        decomp::be32(static_cast<u32>(reinterpret_cast<uintptr_t>(allocated)) + 0xCu) = kActorMgrSingletonDisposerVtbl;
    }

    SingletonDisposer_::sStaticDisposer = reinterpret_cast<SingletonDisposer_*>(allocated);

    if (allocated != nullptr)
        sInstance = new (allocated) ActorMgr();
    else
        sInstance = nullptr;

    return sInstance;
}

SEAD_DELETE_SINGLETON_INSTANCE(ActorMgr)

// Address: 0x02009FA8
ActorMgr::SingletonDisposer_::~SingletonDisposer_()
{
    const u32 destroy_flag = decomp::guest_gpr(4);

    if (this == nullptr)
        return;

    decomp::be32(reinterpret_cast<uintptr_t>(this) + 0xCu) = kActorMgrSingletonDisposerVtbl;

    if (this == sStaticDisposer)
    {
        ActorMgr* instance = sInstance;
        sStaticDisposer = nullptr;
        instance->~ActorMgr();
        sInstance = nullptr;
    }

    decomp::call<void>(kSeadIDisposerDtor, this, 0);

    if ((destroy_flag & 1u) != 0u)
        decomp::call<void>(kOperatorDelete, this);
}

// Address: 0x02008AB0
ActorMgr::ActorMgr()
    : mPlayerUnitHeap(nullptr)
    , mActorUnitHeap(nullptr)
    , mActorPtrCache(sead::HeapMgr::instance()->getCurrentHeap(), 520)
    , mActorCreateImmediately(false)
    , mActorDrawDone(false)
{
    mCreateManage.initOffset(offsetof(ActorBase, mExecuteNode));
    mDeleteManage.initOffset(offsetof(ActorBase, mExecuteNode));
    mExecuteManage.initOffset(offsetof(ActorBase, mExecuteNode));
    mDrawManage.initOffset(offsetof(ActorBase, mDrawNode));
}

// Address: 0x02009000
ActorMgr::~ActorMgr()
{
    moveActorOnCreateListToDestoryList_();

    for (ActorBase::List::robustIterator itr = mExecuteManage.robustBegin(), itr_end = mExecuteManage.robustEnd(); itr != itr_end; ++itr)
    {
        ActorBase* p_actor = &(*itr);

        mExecuteManage.erase(p_actor);
        mDeleteManage.pushBack(p_actor);
    }

    doDeleteActors_(true);
}

// Address: 0x020090CC
ActorBase* ActorMgr::doConstructActor_(const ActorCreateParam& param, bool create_immediately)
{
    ActorBase* p_actor = nullptr;
    sead::Heap* heap = nullptr;

    s32 profile_id = param.profile->getID();

    if (profile_id == ProfileInfo::cProfileID_PlayerObject ||
        profile_id == ProfileInfo::cProfileID_TottenPlayer ||
        profile_id == ProfileInfo::cProfileID_CourseSelectPlayer ||
        profile_id == ProfileInfo::cProfileID_CourseSelectPlayer2PSub)
    {
        heap = sead::FrameHeap::tryCreate(0, "PlayerHeap", mPlayerUnitHeap);
    }
    else
    {
        heap = sead::FrameHeap::tryCreate(0, "ActorHeap", mActorUnitHeap);
    }

    if (heap != nullptr)
    {
        mActorCreateID.setValue(mActorPtrCache.getEmptyHeadIndex(), mActorPtrCache.getNextCreateIndex());
        mActorCreateImmediately = create_immediately;

        sead::CurrentHeapSetter chs(heap);

        p_actor = (*param.profile->getActorFactory())(param);
        mActorPtrCache.pushActor(p_actor);
    }

    return p_actor;
}

// Address: 0x02009218
ActorBase::MainState ActorMgr::doCreate_(ActorBase* p_actor)
{
    if (p_actor->isActive())
        return ActorBase::cState_Success;

    ActorBase::MainState create_state = ActorBase::cState_None;

    if (p_actor->preCreate_())
    {
        sead::CurrentHeapSetter chs(p_actor->getActorHeap());

        switch (p_actor->create_())
        {
        case ActorBase::cResult_Wait:       create_state = ActorBase::cState_Wait;      break;
        case ActorBase::cResult_Success:    create_state = ActorBase::cState_Success;   break;
        case ActorBase::cResult_Failed:     create_state = ActorBase::cState_Failed;    break;
        }
    }
    p_actor->postCreate_(create_state);

    if (create_state == ActorBase::cState_Success)
        p_actor->setActive_(true);

    return create_state;
}

// Address: 0x0200932C
void ActorMgr::delete_(ActorBase* p_actor)
{
    p_actor->deleteRequest();
}

// Address: 0x02009338
void ActorMgr::doDelete_(ActorBase* p_actor)
{
    mExecuteManage.erase(p_actor);

    s32 draw_priority = ProfileInfo::getDrawPriority(p_actor->getProfileID());
    if (draw_priority >= 0)
        mDrawManage.erase(p_actor);

    mDeleteManage.pushBack(p_actor);

    for (ActorBase::List::iterator itr = p_actor->mChildList.begin(); itr != p_actor->mChildList.end(); ++itr)
        delete_(&(*itr));
}

// Address: 0x0200940C
void ActorMgr::pushExecuteAndDrawList_(ActorBase* p_actor)
{
    s32 profile_id = p_actor->getProfileID();

    bool added = false;

    for (ActorBase::List::iterator itr = mExecuteManage.begin(), itr_end = mExecuteManage.end(); itr != itr_end; ++itr)
    {
        if (profile_id <= itr->getProfileID())
        {
            mExecuteManage.insertBefore(&(*itr), p_actor);
            added = true;
            break;
        }
    }

    if (!added)
        mExecuteManage.pushBack(p_actor);

    s32 draw_priority = ProfileInfo::getDrawPriority(p_actor->getProfileID());
    if (draw_priority >= 0)
    {
        bool added = false;

        for (ActorBase::List::iterator itr = mDrawManage.begin(), itr_end = mDrawManage.end(); itr != itr_end; ++itr)
        {
            if (draw_priority <= ProfileInfo::getDrawPriority(itr->getProfileID()))
            {
                mDrawManage.insertBefore(&(*itr), p_actor);
                added = true;
                break;
            }
        }

        if (!added)
            mDrawManage.pushBack(p_actor);
    }
}

// Address: 0x02009590
bool ActorMgr::deleteNotRequested_(ActorBase* p_actor)
{
    return !p_actor->isRequestedDelete();
}

// Address: 0x02008D34
void ActorMgr::moveActorOnCreateListToDestoryList_()
{
    for (ActorBase::List::robustIterator itr = mCreateManage.robustBegin(), itr_end = mCreateManage.robustEnd(); itr != itr_end; ++itr)
    {
        ActorBase* p_actor = &(*itr);

        mCreateManage.erase(p_actor);
        mDeleteManage.pushBack(p_actor);
    }
}

// Address: 0x02008DC8
void ActorMgr::doDeleteActors_(bool destroy)
{
    bool keep_heap = false;

    if (!mActorDrawDone && !destroy)
        keep_heap = true;

    else
    {
        if (mActorDeleteHeap.size() > 0)
        {
            for (sead::PtrArray<sead::Heap>::iterator itr = mActorDeleteHeap.begin(), itr_end = mActorDeleteHeap.end(); itr != itr_end; ++itr)
                itr->destroy();

            mActorDeleteHeap.clear();
        }
    }

    mActorDrawDone = false;

    for (ActorBase::List::robustIterator itr = mDeleteManage.robustBegin(), itr_end = mDeleteManage.robustEnd(); itr != itr_end; ++itr)
    {
        ActorBase* p_actor = &(*itr);

        ActorBase::MainState delete_state = ActorBase::cState_None;
        if (destroy && !p_actor->isActive())
            delete_state = ActorBase::cState_Success;

        else
        {
            bool res = p_actor->preDelete_();
            if (destroy || res)
            {
                switch (p_actor->doDelete_())
                {
                case ActorBase::cResult_Wait:       delete_state = ActorBase::cState_Wait;      break;
                case ActorBase::cResult_Success:    delete_state = ActorBase::cState_Success;   break;
                case ActorBase::cResult_Failed:     delete_state = ActorBase::cState_Failed;    break;
                }
            }
            p_actor->postDelete_(delete_state);

            if (destroy && delete_state != ActorBase::cState_Success)
                delete_state = ActorBase::cState_Failed;
        }

        switch (delete_state)
        {
        case ActorBase::cState_Failed:
        case ActorBase::cState_Success:
            break;
        default:
            continue;
        }

        mDeleteManage.erase(p_actor);
        mActorPtrCache.popActor(p_actor);

        sead::Heap* heap = p_actor->getActorHeap();

        delete p_actor;

        if (keep_heap)
        {
            heap->freeAll();
            mActorDeleteHeap.pushBack(heap);
        }
        else
        {
            heap->destroy();
        }
    }
}

// Address: 0x0200959C
void ActorMgr::initialize(sead::Heap* heap)
{
    mPlayerUnitHeap = sead::UnitHeap::tryCreateWithBlockNum(0x001A0000 + 0x200, cPlayerNum, "PlayerUnitHeap", 4, heap);
    mActorUnitHeap  = sead::UnitHeap::tryCreateWithBlockNum(0x00020000 + 0x200, 512,        "ActorUnitHeap",  4, heap);
}

// Address: 0x02009648
void ActorMgr::createAdditionalHeap(sead::Heap** pp_heap)
{
    if (*pp_heap == nullptr)
        *pp_heap = sead::FrameHeap::tryCreate(0, "ActorAdditionalHeap", mActorUnitHeap);
}

// Address: 0x020096B0
void ActorMgr::destroyAdditionalHeap(sead::Heap** pp_heap)
{
    if (*pp_heap != nullptr)
    {
        (*pp_heap)->destroy();
        *pp_heap = nullptr;
    }
}

namespace {

// Address: 0x020096FC
void RequestDeleteNotPlayerYoshiItem(ActorBase* p_actor, u32)
{
    if (p_actor->getProfileID() == ProfileInfo::cProfileID_PlayerObject)
        return;

    if (p_actor->getProfileID() == ProfileInfo::cProfileID_TottenPlayer)
        return;

    if (p_actor->getProfileID() == ProfileInfo::cProfileID_Yoshi)
    {
        Yoshi* p_yoshi = sead::DynamicCast<Yoshi>(p_actor);
        if (p_yoshi != nullptr && p_yoshi->getPlayerNo() != -1)
            return;
    }

    ChibiYoshiBase* p_chibiyoshi = sead::DynamicCast<ChibiYoshiBase>(p_actor);
    if (p_chibiyoshi != nullptr && p_chibiyoshi->_1a78 != 0)
        return;

    ItemBase* p_item = sead::DynamicCast<ItemBase>(p_actor);
    if (p_item != nullptr && p_item->getEatenByYoshi() != nullptr)
        return;

    p_actor->deleteRequest();
}

}

// Address: 0x020098A8
void ActorMgr::destroy()
{
    mActorPtrCache.forEach(RequestDeleteNotPlayerYoshiItem, 0);

    moveActorOnCreateListToDestoryList_();

    for (ActorBase::List::robustIterator itr = mExecuteManage.robustBegin(), itr_end = mExecuteManage.robustEnd(); itr != itr_end; ++itr)
        if (itr->mDeleteRequestFlag)
            doDelete_(&(*itr));

    doDeleteActors_(true);
}

// Address: 0x02009954
void ActorMgr::createLater(const ActorCreateParam& param)
{
    if (mDeferredActorCreate.isFull())
        return;

    mDeferredActorCreate.pushBack(param);
}

// Address: 0x02009A58
ActorBase* ActorMgr::createImmediately(const ActorCreateParam& param, CreateOption option)
{
    ActorBase* p_actor = doConstructActor_(param, true);
    if (p_actor != nullptr)
    {
        ActorBase::MainState create_state = doCreate_(p_actor);
        switch (create_state)
        {
        case ActorBase::cState_Success:
            if (option == cCreateOption_ActiveLater)
                mCreateManage.pushBack(p_actor);
            else if (option == cCreateOption_ActiveImmediately)
                pushExecuteAndDrawList_(p_actor);
            return p_actor;
        case ActorBase::cState_None:
        case ActorBase::cState_Failed:
        case ActorBase::cState_Wait:
            p_actor->deleteRequest();
            mDeleteManage.pushBack(p_actor);
            break;
        }
    }
    return nullptr;
}

// Address: 0x02009B6C
ActorMgr::iterator ActorMgr::find(s32 i_profile_id, iterator it_begin) const
{
    ActorProfileFindFunc func(i_profile_id);
    return mActorPtrCache.find(&func, it_begin);
}

// Address: 0x02009BA4
u32 ActorMgr::count(s32 i_profile_id) const
{
    ActorProfileFindFunc func(i_profile_id);
    return mActorPtrCache.count(&func);
}

// Address: 0x02009BDC
void ActorMgr::calcCreateDelete_()
{
    doDeleteActors_(false);

    for (sead::RingBuffer<ActorCreateParam>::iterator itr = mDeferredActorCreate.begin(), itr_end = mDeferredActorCreate.end(); itr != itr_end; ++itr)
    {
        ActorBase* p_actor = doConstructActor_(*itr, false);
        if (p_actor != nullptr)
            mCreateManage.pushBack(p_actor);
    }

    mDeferredActorCreate.clear();

    for (ActorBase::List::robustIterator itr = mCreateManage.robustBegin(), itr_end = mCreateManage.robustEnd(); itr != itr_end; ++itr)
    {
        ActorBase* p_actor = &(*itr);

        ActorBase::MainState create_state = doCreate_(p_actor);
        switch (create_state)
        {
        case ActorBase::cState_Success:
            mCreateManage.erase(p_actor);
            pushExecuteAndDrawList_(p_actor);
            break;
        case ActorBase::cState_Failed:
            p_actor->deleteRequest();
            mCreateManage.erase(p_actor);
            mDeleteManage.pushBack(p_actor);
            break;
        }
    }
}

// Address: 0x02009D58
void ActorMgr::execute()
{
    calcCreateDelete_();

    for (ActorBase::List::robustIterator itr = mExecuteManage.robustBegin(), itr_end = mExecuteManage.robustEnd(); itr != itr_end; ++itr)
    {
        ActorBase* p_actor = &(*itr);

        if (deleteNotRequested_(p_actor))
        {
            ActorBase::MainState execute_state = ActorBase::cState_None;

            if (p_actor->preExecute_())
            {
                if (p_actor->execute_())
                    execute_state = ActorBase::cState_Success;

                else
                {
                    execute_state = ActorBase::cState_Failed;
                    p_actor->deleteRequest();
                }
            }
            p_actor->postExecute_(execute_state);
        }

        if (p_actor->mDeleteRequestFlag)
            doDelete_(p_actor);
    }

    if (mActorFinalUpdate.size() > 0)
    {
        for (sead::PtrArray<ActorBase>::iterator itr = mActorFinalUpdate.begin(), itr_end = mActorFinalUpdate.end(); itr != itr_end; ++itr)
            if (deleteNotRequested_(&(*itr)))
                itr->finalUpdate_();

        mActorFinalUpdate.clear();
    }
}

// Address: 0x02009EA0
void ActorMgr::addToFinalUpdate(ActorBase* p_actor)
{
    if (!mActorFinalUpdate.isFull())
        mActorFinalUpdate.pushBack(p_actor);
}

// Address: 0x02009ECC
void ActorMgr::draw()
{
    mActorDrawDone = true;

    for (ActorBase::List::iterator itr = mDrawManage.begin(), itr_end = mDrawManage.end(); itr != itr_end; ++itr)
    {
        ActorBase* p_actor = &(*itr);

        if (!p_actor->isRequestedDelete())
        {
            ActorBase::MainState draw_state = ActorBase::cState_None;

            if (p_actor->preDraw_())
            {
                if (p_actor->draw_())
                    draw_state = ActorBase::cState_Success;
                else
                    draw_state = ActorBase::cState_Failed;
            }
            p_actor->postDraw_(draw_state);
        }
    }
}
