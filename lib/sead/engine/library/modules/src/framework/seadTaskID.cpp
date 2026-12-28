#include <framework/seadTaskBase.h>
#include <framework/seadTaskID.h>

namespace sead {

TaskClassID::IntTaskCreator TaskClassID::sIntTaskCreator = nullptr;
TaskClassID::StringTaskCreator TaskClassID::sStringTaskCreator = nullptr;

// Address: 0x02A1B354
TaskBase* TaskClassID::create(const TaskConstructArg& arg)
{
    if (mType < cInt)
        return nullptr;

    TaskBase* task = nullptr;

    if (mType == cInt)
    {
        if (sIntTaskCreator != nullptr)
            task = sIntTaskCreator(mID.mInt);
    }
    else if (mType < cString)
    {
        task = mID.mFactory(arg);
    }
    else if (mType == cString)
    {
        if (sStringTaskCreator != nullptr)
            task = sStringTaskCreator(mID.mString);
    }

    return task;
}

} // namespace sead
