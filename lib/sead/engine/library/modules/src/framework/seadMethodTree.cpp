#include <framework/seadMethodTree.h>
#include <prim/seadDelegate.h>
#include <thread/seadCriticalSection.h>

namespace sead {

// Address: 0x029FF3A0
void
MethodTreeNode::attachMutexRec_(
    CriticalSection* m
) const
{
    mCriticalSection = m;

    MethodTreeNode* child = getChild();
    if (child != nullptr)
        child->attachMutexRec_(m);

    MethodTreeNode* next = getNext();
    if (next != nullptr)
        next->attachMutexRec_(m);
}

// Address: 0x029FF430
void MethodTreeNode::detachAll()
{
    CriticalSection* cs = mCriticalSection;
    attachMutexRec_(nullptr);
    mCriticalSection = cs;

    lock_();
    TreeNode::detachAll();
    unlock_();

    mCriticalSection = nullptr;
}

// Address: 0x029FF410
void MethodTreeNode::lock_()
{
    if (mCriticalSection != nullptr)
        mCriticalSection->lock();
}

// Address: 0x029FF420
void MethodTreeNode::unlock_()
{
    if (mCriticalSection != nullptr)
        mCriticalSection->unlock();
}

// Address: 0x029FF490
void MethodTreeNode::pushBackChild_(MethodTreeNode* child)
{
    lock_();
    child->detachSubTree();

    child->mCriticalSection = mCriticalSection;
    if (MethodTreeNode* sub = child->getChild())
        sub->attachMutexRec_(mCriticalSection);

    pushBackChild(child);
    unlock_();
}

// Address: 0x029FF50C
void MethodTreeNode::pushFrontChild_(MethodTreeNode* child)
{
    lock_();
    child->detachSubTree();

    child->mCriticalSection = mCriticalSection;
    if (MethodTreeNode* sub = child->getChild())
        sub->attachMutexRec_(mCriticalSection);

    pushFrontChild(child);
    unlock_();
}

// Address: 0x029FF588
void MethodTreeNode::callRecursive_()
{
    if (mPauseFlag.isOff(cPause_Self))
        reinterpret_cast<IDelegate*>(static_cast<void*>(&mDelegateHolder))->invoke();

    if (mPauseFlag.isOff(cPause_Child))
    {
        for (MethodTreeNode* child = getChild(); child != nullptr; child = child->getNext())
            child->callRecursive_();
    }
}

// Address: 0x029FF618
void MethodTreeNode::call()
{
    lock_();
    callRecursive_();
    unlock_();
}

} // namespace sead
