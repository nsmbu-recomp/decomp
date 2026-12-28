#include <framework/seadFramework.h>
#include <framework/seadMethodTree.h>
#include <framework/seadMethodTreeMgr.h>
#include <framework/seadTaskBase.h>
#include <framework/seadTaskMgr.h>
#include <heap/seadExpHeap.h>
#include <heap/seadHeapMgr.h>
#include <prim/seadNamable.h>
#include <prim/seadSafeString.h>
#include <prim/seadScopedLock.h>
#include <resource/seadResourceMgr.h>
#include <thread/seadDelegateThread.h>
#include <basis/seadAssert.h>

#include <cstring>

namespace sead {

namespace {

struct TaskListMutator : TaskBase::List
{
    using ListImpl::insertBefore;
    using ListImpl::mCount;
    using ListImpl::mStartEnd;
};

} // namespace

// Address: 0x02A0087C
void TaskMgr::appendToList_(TaskBase::List& ls, TaskBase* task)
{
    mCriticalSection.lock();

    TaskBase::List* prevList = task->mTaskListNode.mList;
    if (prevList != nullptr)
    {
        task->mTaskListNode.mList = nullptr;
        task->mTaskListNode.unlink();
        static_cast<TaskListMutator&>(*prevList).mCount -= 1;
        prevList = task->mTaskListNode.mList;
    }

    const Tag insertTag = task->mTag;
    TaskListMutator& listMut = static_cast<TaskListMutator&>(ls);
    ListNode& end = listMut.mStartEnd;

    for (TaskBase::ListNode* node = static_cast<TaskBase::ListNode*>(end.next()); node != &end;
         node = static_cast<TaskBase::ListNode*>(node->next()))
    {
        TaskBase* other = node->mData;
        if (other->mTag >= insertTag)
            continue;

        if (prevList != nullptr)
        {
            task->mTaskListNode.mList = nullptr;
            task->mTaskListNode.unlink();
            static_cast<TaskListMutator&>(*prevList).mCount -= 1;
        }

        TaskBase::List* targetList = other->mTaskListNode.mList;
        task->mTaskListNode.mList = targetList;
        static_cast<TaskListMutator&>(*targetList).insertBefore(node, &task->mTaskListNode);
        mCriticalSection.unlock();
        return;
    }

    if (prevList != nullptr)
    {
        task->mTaskListNode.mList = nullptr;
        task->mTaskListNode.unlink();
        static_cast<TaskListMutator&>(*prevList).mCount -= 1;
    }

    task->mTaskListNode.mList = &ls;
    listMut.insertBefore(&end, &task->mTaskListNode);
    mCriticalSection.unlock();
}

// Address: 0x02A0099C
bool TaskMgr::changeTaskState_(TaskBase* task, TaskBase::State state)
{
    ScopedLock<CriticalSection> lock(&mCriticalSection);

    TaskBase::State curr_state = task->mState;
    if (curr_state == state)
        return false;

    switch (state)
    {
    case TaskBase::cPrepare:
        if (curr_state != TaskBase::cCreated)
            return false;

        task->mState = TaskBase::cPrepare;
        appendToList_(mPrepareList, task);

        if (mPrepareThread != nullptr)
        {
            if (!mPrepareThread->sendMessage(1, MessageQueue::cNoBlock))
                return false;
        }

        return true;

    case TaskBase::cPrepareDone:
        task->mState = TaskBase::cPrepareDone;
        task->mTaskListNode.erase();

        return true;

    case TaskBase::cRunning:
        task->mState = TaskBase::cRunning;
        task->mTaskListNode.erase();
        appendToList_(mActiveList, task);

        if (ResourceMgr::instance() != nullptr)
            ResourceMgr::instance()->postCreate();

        task->enterCommon();

        return true;

    case TaskBase::cDying:
        task->mState = TaskBase::cDying;

        return true;

    case TaskBase::cDestroyable:
        if (curr_state != TaskBase::cRunning)
            return false;

        task->mState = TaskBase::cDestroyable;
        task->detachCalcDraw();
        appendToList_(mDestroyableList, task);

        return true;

    case TaskBase::cDead:
        task->exit();
        task->mState = TaskBase::cDead;
        task->mTaskListNode.erase();

        return true;

    default:
        return false;
    }
}

void TaskMgr::destroyTaskSync(TaskBase* task)
{
    bool b = getFramework()->getMethodTreeMgr()->getTreeCriticalSection()->tryLock();
    SEAD_ASSERT(b);

    if (b)
    {
        doDestroyTask_(task);
        getFramework()->getMethodTreeMgr()->getTreeCriticalSection()->unlock();
    }
}

// Address: 0x02A00CA4
void TaskMgr::doDestroyTask_(TaskBase* task)
{
    ScopedLock<CriticalSection> lock(&mCriticalSection);

    while (task->child() != nullptr)
        doDestroyTask_(task->child()->val());

    if (changeTaskState_(task, TaskBase::cDead))
    {
        task->detachAll();

        HeapArray ha(task->mHeapArray);
        s32 num_root_heaps = HeapMgr::getRootHeapNum();
        for (s32 i = 0; i < num_root_heaps; i++)
        {
            Heap* heap = ha.mHeaps[i];
            if (heap != nullptr)
                heap->destroy();
        }
    }
}

TaskMgr::TaskCreateContext* TaskMgr::TaskCreateContextMgr::contextFromFirstQueueEntry() const
{
    ListNode* node = mQueue.front();
    if (node == nullptr)
        return nullptr;

    return TaskCreateContext::fromQueueNode(node);
}

void TaskMgr::TaskCreateContextMgr::eraseQueuedContext(TaskCreateContext* ctx)
{
    mQueue.erase(&ctx->mQueueNode);
}

TaskMgr::TaskCreateContext* TaskMgr::TaskCreateContext::fromQueueNode(ListNode* node)
{
    uintptr_t ctx_addr = reinterpret_cast<uintptr_t>(node) - offsetof(TaskCreateContext, mQueueNode);
    return reinterpret_cast<TaskCreateContext*>(ctx_addr);
}

void TaskMgr::TaskCreateContext::markAttachListForDisposerWalk()
{
    mDisposerWalkMarker = static_cast<u32>(0x101904A0u);
}

void TaskMgr::invokeAttachCalcCallback_(void* attachObject, TaskBase* parent)
{
    if (attachObject == nullptr)
        return;

    void** vtable = *reinterpret_cast<void***>(attachObject);
    using Callback = void (*)(void* self, TaskBase* parentTask);
    Callback callback = reinterpret_cast<Callback>(vtable[3]);
    callback(attachObject, parent);
}

void INamable::syncNameStringTopFrom_(const INamable& src)
{
    std::memcpy(&mINamableName, &src.mINamableName, sizeof(u32));
}

// Address: 0x02A00DF8
void TaskMgr::prepareCreateFromContext_(TaskCreateContextStackState* stack, TaskBase::CreateArg* createArg)
{
    stack->mCreateArgWordAt58 = static_cast<u32>(createArg->heap_policies.mPrimaryIndex);

    const s32 slotCount = HeapMgr::getRootHeapNum();

    mCriticalSection.lock();

    for (s32 i = 0; i < slotCount; ++i)
    {
        const s32 liveRootHeapCount = HeapMgr::getRootHeapNum();
        const HeapPolicy& policy = i >= liveRootHeapCount ? createArg->heap_policies.mPolicies[0]
                                                          : createArg->heap_policies.mPolicies[i];

        Heap* heap = nullptr;
        if (policy.dont_create == 0)
        {
            Heap* parentHeap = policy.parent;
            if (parentHeap == nullptr)
            {
                if (createArg->parent == nullptr)
                    parentHeap = mHeapArray.mHeaps[i];
                else
                    parentHeap = createArg->parent->mHeapArray.mHeaps[i];
            }

            if (parentHeap != nullptr)
            {
                const Heap::HeapDirection direction =
                    policy.temporary != 0 ? Heap::cHeapDirection_Reverse : Heap::cHeapDirection_Forward;

                const u32 size = policy.size;
                if (policy.create_slack == 0 || size != 0)
                {
                    heap = ExpHeap::create(size, "TaskHeap", parentHeap, direction, false);
                }
                else
                {
                    const u32 maxAlloc = parentHeap->getMaxAllocatableSize(4);
                    if (maxAlloc > policy.create_slack)
                    {
                        heap = ExpHeap::create(maxAlloc - policy.create_slack, "TaskHeap", parentHeap,
                                               direction, false);
                    }
                }
            }
        }

        stack->mHeapSlots[i] = heap;
    }

    mCriticalSection.unlock();
}

// Address: 0x02A00FCC
TaskBase* TaskMgr::completeCreateFromContext_(TaskBase::CreateArg* createArg,
                                                TaskCreateContextStackState* stack)
{
    mCriticalSection.lock();

    Heap* primaryHeap = stack->mHeapSlots[stack->mCreateArgWordAt58];

    TaskBase* created = nullptr;
    {
        CurrentHeapSetter heapScope(primaryHeap);

        TaskConstructArg constructArg(reinterpret_cast<HeapArray*>(stack), this, createArg->parameter);

        created = createArg->factory.create(constructArg);

        if (createArg->instance_cb != nullptr)
            createArg->instance_cb(created);
    }

    created->mTag = createArg->tag;
    created->mClassID = createArg->factory;

    if (createArg->parent != nullptr)
        createArg->parent->pushBackChild(created);

    mCriticalSection.unlock();
    return created;
}

void TaskMgr::patchCreatedRootHeapNamesFromTask_(TaskBase* created, s32 rootHeapCount)
{
    if (rootHeapCount <= 0)
        return;

    const INamable& taskName = static_cast<const INamable&>(*created);

    for (s32 i = 0; i < rootHeapCount; ++i)
    {
        Heap* heap = created->mHeapArray.mHeaps[i];
        if (heap == nullptr)
            continue;

        static_cast<INamable&>(*heap).syncNameStringTopFrom_(taskName);
    }
}

// Address: 0x02A01678
void TaskMgr::beforeCalc()
{
    if (!mCriticalSection.tryLock())
        return;

    TaskCreateContextMgr* ctxMgr = mTaskCreateContextMgr;

    if (ctxMgr->mQueue.size() <= 0)
    {
        mCriticalSection.unlock();
        return;
    }

    ListNode* queueNode = ctxMgr->mQueue.front();
    if (queueNode == nullptr)
    {
        mCriticalSection.unlock();
        return;
    }

    TaskCreateContext* ctx = TaskCreateContext::fromQueueNode(queueNode);
    if (ctx == nullptr)
    {
        mCriticalSection.unlock();
        return;
    }

    TaskBase* parent = ctx->mTask;
    if (parent == nullptr)
    {
        TaskCreateContextStackState stack;

        stack.mCreateArgWordAt58 = 0;
        std::memset(stack.mPad10, 0, sizeof(stack.mPad10));

        prepareCreateFromContext_(&stack, &ctx->mCreateArg);
        TaskBase* created = completeCreateFromContext_(&ctx->mCreateArg, &stack);

        patchCreatedRootHeapNamesFromTask_(created, HeapMgr::getRootHeapNum());

        ctx->mTask = created;
        changeTaskState_(created, TaskBase::cPrepare);

        mCriticalSection.unlock();
        return;
    }

    if (parent->mState != TaskBase::cPrepareDone)
    {
        mCriticalSection.unlock();
        return;
    }

    changeTaskState_(parent, TaskBase::cRunning);

    if (ctx->mCreateArg.created_task != nullptr)
        *ctx->mCreateArg.created_task = parent;

    ListNode* attachEnd = ctx->mAttachList.sentinel();
    for (ListNode* node = attachEnd->next(); node != attachEnd; node = node->next())
    {
        TaskCreateContext::AttachListNode* attach =
            static_cast<TaskCreateContext::AttachListNode*>(node);

        TaskCreateContext::AttachListNode::Holder* holder = attach->mHolder;
        void* attachObject = holder->mAttachObject;
        if (attachObject != nullptr)
            invokeAttachCalcCallback_(attachObject, parent);
    }

    ctxMgr->eraseQueuedContext(ctx);

    ctx->markAttachListForDisposerWalk();

    for (ListNode* node = attachEnd->next(); node != attachEnd; node = node->next())
    {
        TaskCreateContext::HeapDisposerLink* link =
            static_cast<TaskCreateContext::HeapDisposerLink*>(node);

        TaskCreateContext::HeapDisposerLink::HeapHolder* holder = link->mHeapHolder;
        if (holder->mDisposeFlag == 0)
            continue;

        TaskCreateContextMgr* nested = holder->mNestedContextMgr;
        if (nested != nullptr)
        {
            holder->mNestedContextMgr = nullptr;
            holder->mDisposerNode.unlink();
            nested->mQueue.decrementSize();
        }

        holder->mDisposeFlag = 0;
    }

    ctx->mTask = reinterpret_cast<TaskBase*>(ctxMgr->mLink);
    ctxMgr->mLink = ctx;

    mCriticalSection.unlock();
}

// Address: 0x02A0167C
bool TaskMgr::destroyable_(TaskBase* task)
{
    mCriticalSection.lock();

    const u32 flags = task->mInternalFlag.getDirect();
    if ((flags & 1) == 0 || (flags & 2) == 0)
    {
        mCriticalSection.unlock();
        return false;
    }

    if (task->mState != TaskBase::cRunning)
    {
        mCriticalSection.unlock();
        return false;
    }

    while (task->child() != nullptr)
    {
        if (!destroyable_(task->child()->val()))
        {
            mCriticalSection.unlock();
            return false;
        }
    }

    mCriticalSection.unlock();
    return true;
}

// Address: 0x02A0183C
void TaskMgr::afterCalc()
{
    mCalcDestructionTreeNode.call();

    if (!mCriticalSection.tryLock())
        return;

    for (TaskBase::List::robustIterator it = mPrepareDoneList.robustBegin();
         it != mPrepareDoneList.robustEnd(); ++it)
    {
        TaskBase* task = it->mData;

        if ((task->mInternalFlag.getDirect() & 1) == 0)
            continue;

        if (!destroyable_(task))
            continue;

        changeTaskState_(task, TaskBase::cDestroyable);
    }

    while (TaskBase::ListNode* listNode = mDestroyableList.front())
    {
        TaskBase* task = listNode->mData;
        task->detachCalcImpl();
        task->detachDrawImpl();
        task->detachAll();
        doDestroyTask_(task);
    }

    mCriticalSection.unlock();
}

void TaskMgr::finalize()
{
    if (mPrepareThread != nullptr)
    {
        mPrepareThread->quitAndDestroySingleThread(false);
        delete mPrepareThread;
        mPrepareThread = nullptr;
    }

    if (mRootTask != nullptr)
    {
        destroyTaskSync(mRootTask);
        mRootTask = nullptr;
    }

    s32 num_root_heaps = HeapMgr::getRootHeapNum();
    for (s32 i = 0; i < num_root_heaps; i++)
    {
        Heap* heap = mHeapArray.mHeaps[i];
        if (heap)
        {
            heap->destroy();
            mHeapArray.mHeaps[i] = nullptr;
        }
    }
}

} // namespace sead
