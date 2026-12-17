#include <actor/ActorAdditionalHeap.h>
#include <actor/ActorMgr.h>

void ActorAdditionalHeap::create()
{
    ActorMgr::instance()->createAdditionalHeap(&mHeap);
}

void ActorAdditionalHeap::destroy()
{
    if (ActorMgr::instance() != nullptr)
        ActorMgr::instance()->destroyAdditionalHeap(&mHeap);
}
