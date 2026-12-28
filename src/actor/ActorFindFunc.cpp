#include <actor/ActorBase.h>
#include <actor/ActorFindFunc.h>

// Address: 0x02008A54
bool ActorProfileFindFunc::operator()(const ActorBase& actor)
{
    return actor.getProfileID() == mProfID;
}

// Address: 0x02008A94
bool ActorCreateIndexFindFunc::operator()(const ActorBase& actor)
{
    return actor.getActorUniqueID().getCreateIndex() == mCreateIndex;
}
