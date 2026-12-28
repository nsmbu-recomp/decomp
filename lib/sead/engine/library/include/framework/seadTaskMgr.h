#ifndef SEAD_TASKMGR_H_
#define SEAD_TASKMGR_H_

#include <container/seadListImpl.h>
#include <framework/seadHeapPolicies.h>
#include <framework/seadMethodTree.h>
#include <framework/seadTaskBase.h>
#include <heap/seadHeapMgr.h>
#include <thread/seadCriticalSection.h>

#include <stddef.h>

namespace sead {

class DelegateThread;
class Framework;
class Heap;
class NullFaderTask;
class Thread;

class TaskMgr : public hostio::Node
{
public:
    struct InitializeArg
    {
      public:
        InitializeArg(const TaskBase::CreateArg& roottask_arg)
            : create_queue_size(0x20)
            , prepare_stack_size(0x8000)
            , prepare_priority(-1)
            , roottask_create_arg(roottask_arg)
            , heap(nullptr)
            , parent_framework(nullptr)
        {
        }

        u32 create_queue_size;
        u32 prepare_stack_size;
        s32 prepare_priority;
        const TaskBase::CreateArg& roottask_create_arg;
        Heap* heap;
        Framework* parent_framework;
    };
#ifdef cafe
    static_assert(sizeof(InitializeArg) == 0x18, "sead::TaskMgr::InitializeArg size mismatch");
#endif // cafe

    class TaskCreateContext;

    struct TaskCreateContextStackState
    {
        Heap* mHeapSlots[4];
        u8 mPad10[4];
        u32 mCreateArgWordAt58;
    };

    class TaskCreateContextMgr
    {
    public:
        struct Queue : public ListImpl
        {
            using ListImpl::erase;
            using ListImpl::front;
            using ListImpl::isEmpty;
            using ListImpl::size;

            void decrementSize() { mCount -= 1; }
        };

        Queue mQueue;
        TaskCreateContext* mLink;

        TaskCreateContext* contextFromFirstQueueEntry() const;
        void eraseQueuedContext(TaskCreateContext* ctx);
    };

    class TaskCreateContext
    {
    public:
        class AttachListNode;

        class HeapDisposerLink;

        struct AttachList : public ListImpl
        {
            using ListImpl::front;

            ListNode* sentinel() { return &mStartEnd; }
        };

        TaskBase* mTask;
        TaskBase::CreateArg mCreateArg;
        AttachList mAttachList;
        u32 mDisposerWalkMarker;
        ListNode mQueueNode;

        static TaskCreateContext* fromQueueNode(ListNode* node);
        void markAttachListForDisposerWalk();
    };

    class TaskCreateContext::AttachListNode : public ListNode
    {
    public:
        class Holder
        {
        public:
            u8 mPad[0x20];
            void* mAttachObject;
        };

        Holder* mHolder;
    };

    class TaskCreateContext::HeapDisposerLink : public ListNode
    {
    public:
        class HeapHolder
        {
        public:
            u8 mPad0[0x10];
            ListNode mDisposerNode;
            u8 mPad1[4];
            TaskCreateContextMgr* mNestedContextMgr;
            u8 mPad2[0x38 - 0x20];
            u8 mDisposeFlag;
        };

        HeapHolder* mHeapHolder;
    };

public:
    TaskMgr(const InitializeArg& arg);

    static TaskMgr* initialize(const InitializeArg& arg);
    void finalize();

    Framework* getFramework() const
    {
        return mParentFramework;
    }

    Heap* getHeap()
    {
        return mHeapArray.getPrimaryHeap();
    }

    TaskBase* getRootTask() const
    {
        return mRootTask;
    }

private:
    void doInit_();
    void beginCreateRootTask_();
    void createHeap_(HeapArray* ha, const TaskBase::CreateArg& arg);

public:
    TaskBase* createTaskSync(const TaskBase::CreateArg& arg);

    template <typename T>
    T* createSingletonTaskSync(const TaskBase::CreateArg& arg)
    {
        TaskBase* task = createTaskSync(arg);
        T* derived = DynamicCast<T>(task);
        SEAD_ASSERT(derived != nullptr);
        return derived;
    }

private:
    TaskBase* doCreateTask_(const TaskBase::CreateArg& arg, HeapArray* ha);

public:
    bool requestCreateTask(const TaskBase::CreateArg& arg);

private:
    bool doRequestCreateTask_(const TaskBase::CreateArg& arg, DelegateEvent<TaskBase*>::Slot* system_slot);
    // Address: 0x02A0087C
    void appendToList_(TaskBase::List& ls, TaskBase* task);
    // Address: 0x02A0099C
    bool changeTaskState_(TaskBase* task, TaskBase::State state);

public:
    bool requestTakeover(const TaskBase::TakeoverArg& arg);
    bool requestTransition(TaskBase* from, TaskBase* to, FaderTaskBase* fader);
    bool requestPush(const TaskBase::PushArg& arg);
    TaskBase* pushSync(const TaskBase::PushArg& arg);
    bool requestPop(TaskBase* pop_task, FaderTaskBase* fader);
    bool popSync(TaskBase* pop_task);
    bool requestPop(TaskBase* pop_task, TaskBase* to_task, FaderTaskBase* fader);

private:
    void prepare_(Thread*, /* MessageQueue::Element */ s32 msg);

public:
    // Address: 0x02A00D98
    void destroyTaskSync(TaskBase* task);
    void requestDestroyTask(TaskBase* task, FaderTaskBase* fader);

private:
    // Address: 0x02A0167C
    bool destroyable_(TaskBase* task);
    // Address: 0x02A00CA4
    void doDestroyTask_(TaskBase* task);
    void calcCreation_();
    void calcDestruction_();

    static void invokeAttachCalcCallback_(void* attachObject, TaskBase* parent);
    void patchCreatedRootHeapNamesFromTask_(TaskBase* created, s32 rootHeapCount);

    // Address: 0x02A00DF8
    void prepareCreateFromContext_(TaskCreateContextStackState* stack, TaskBase::CreateArg* createArg);
    // Address: 0x02A00FCC
    TaskBase* completeCreateFromContext_(TaskBase::CreateArg* createArg, TaskCreateContextStackState* stack);

public:
    void destroyAllAndCreateRoot();
    TaskBase* findTask(const TaskClassID& classID);
    // Address: 0x02A01678 (thunk); body at 0x02A0144C
    void beforeCalc();
    // Address: 0x02A0183C (thunk); body at 0x02A01730
    void afterCalc();

private:
    CriticalSection mCriticalSection;
    Framework* mParentFramework;
    DelegateThread* mPrepareThread;
    NullFaderTask* mNullFaderTask;
    TaskBase::List mPrepareList;
    TaskBase::List mPrepareDoneList;
    TaskBase::List mActiveList;
    TaskBase::List mStaticList;
    TaskBase::List mDyingList;
    TaskBase::List mDestroyableList;
    HeapArray mHeapArray;
    TaskCreateContextMgr* mTaskCreateContextMgr;
    u32 mMaxCreateQueueSize;
    TaskBase* mRootTask;
    TaskBase::CreateArg mRootTaskCreateArg;
    TaskMgr::InitializeArg mInitializeArg;
    MethodTreeNode mCalcDestructionTreeNode;
    u32 _1a0;
    u32 _1a4;
};
#ifdef cafe
static_assert(sizeof(TaskMgr) == 0x1A8, "sead::TaskMgr size mismatch");
static_assert(sizeof(TaskMgr::TaskCreateContextStackState) >= 0x18,
              "sead::TaskMgr::TaskCreateContextStackState size mismatch");
static_assert(offsetof(TaskMgr::TaskCreateContextStackState, mPad10) == 0x10,
              "sead::TaskMgr::TaskCreateContextStackState::mPad10 offset mismatch");
static_assert(offsetof(TaskMgr::TaskCreateContextStackState, mCreateArgWordAt58) == 0x14,
              "sead::TaskMgr::TaskCreateContextStackState::mCreateArgWordAt58 offset mismatch");
static_assert(sizeof(TaskMgr::TaskCreateContextMgr) == 0x10,
              "sead::TaskMgr::TaskCreateContextMgr size mismatch");
static_assert(offsetof(TaskMgr::TaskCreateContextMgr, mLink) == 0xC,
              "sead::TaskMgr::TaskCreateContextMgr::mLink offset mismatch");
static_assert(offsetof(TaskMgr::TaskCreateContext, mCreateArg) == 4,
              "sead::TaskMgr::TaskCreateContext::mCreateArg offset mismatch");
static_assert(offsetof(TaskMgr::TaskCreateContext, mAttachList) == 0x84,
              "sead::TaskMgr::TaskCreateContext::mAttachList offset mismatch");
static_assert(offsetof(TaskMgr::TaskCreateContext, mQueueNode) == 0x94,
              "sead::TaskMgr::TaskCreateContext::mQueueNode offset mismatch");
static_assert(offsetof(TaskMgr::TaskCreateContext::AttachListNode::Holder, mAttachObject) == 0x20,
              "sead::TaskMgr::TaskCreateContext::AttachListNode::Holder::mAttachObject offset mismatch");
static_assert(offsetof(TaskMgr::TaskCreateContext::HeapDisposerLink::HeapHolder, mDisposerNode) == 0x10,
              "sead::TaskMgr::TaskCreateContext::HeapDisposerLink::HeapHolder::mDisposerNode offset mismatch");
static_assert(offsetof(TaskMgr::TaskCreateContext::HeapDisposerLink::HeapHolder, mNestedContextMgr) == 0x1C,
              "sead::TaskMgr::TaskCreateContext::HeapDisposerLink::HeapHolder::mNestedContextMgr offset mismatch");
static_assert(offsetof(TaskMgr::TaskCreateContext::HeapDisposerLink::HeapHolder, mDisposeFlag) == 0x38,
              "sead::TaskMgr::TaskCreateContext::HeapDisposerLink::HeapHolder::mDisposeFlag offset mismatch");
static_assert(offsetof(TaskMgr::TaskCreateContext, mDisposerWalkMarker) == 0x90,
              "sead::TaskMgr::TaskCreateContext::mDisposerWalkMarker offset mismatch");
#endif // cafe

} // namespace sead

#define SEAD_TASK_SINGLETON_DISPOSER(CLASS)                                       \
    public:                                                                       \
        static CLASS* instance() { return sInstance; }                            \
        static void deleteInstance();                                             \
        static void setInstance_(sead::TaskBase* instance);                       \
                                                                                  \
    protected:                                                                    \
        class SingletonDisposer_                                                  \
        {                                                                         \
        public:                                                                   \
            SingletonDisposer_() : mIsSetAsSingleton_(false) { }                  \
            ~SingletonDisposer_();                                                \
                                                                                  \
            bool mIsSetAsSingleton_;                                              \
        };                                                                        \
                                                                                  \
    private:                                                                      \
        CLASS(const CLASS&);                                                      \
        const CLASS& operator=(const CLASS&);                                     \
                                                                                  \
    protected:                                                                    \
        SingletonDisposer_ mSingletonDisposer_;                                   \
                                                                                  \
        static CLASS* sInstance;                                                  \
                                                                                  \
        friend class SingletonDisposer_;

#define SEAD_TASK_SET_SINGLETON_INSTANCE(CLASS)                                                                  \
    void CLASS::setInstance_(sead::TaskBase* instance)                                                           \
    {                                                                                                            \
        if (CLASS::sInstance == nullptr)                                                                         \
        {                                                                                                        \
            CLASS::sInstance = static_cast<CLASS*>(instance);                                                    \
            static_cast<CLASS*>(instance)->mSingletonDisposer_.mIsSetAsSingleton_ = true;                        \
        }                                                                                                        \
        else                                                                                                     \
        {                                                                                                        \
            /*SEAD_ASSERT_MSG(false, "Create Singleton Twice (%s) : addr %x", "CLASS", CLASS::sInstance);*/      \
        }                                                                                                        \
    }

#define SEAD_TASK_DELETE_SINGLETON_INSTANCE(CLASS)                                                  \
    void CLASS::deleteInstance()                                                                    \
    {                                                                                               \
        if (CLASS::sInstance != nullptr)                                                            \
        {                                                                                           \
            CLASS::sInstance->mTaskMgr->destroyTaskSync(CLASS::sInstance);                          \
            CLASS::sInstance = nullptr;                                                             \
        }                                                                                           \
    }

#define SEAD_TASK_SINGLETON_DISPOSER_IMPL(CLASS)                                      \
    CLASS* CLASS::sInstance = nullptr;                                                \
                                                                                      \
    SEAD_TASK_SET_SINGLETON_INSTANCE(CLASS)                                           \
    SEAD_TASK_DELETE_SINGLETON_INSTANCE(CLASS)                                        \
                                                                                      \
    CLASS::SingletonDisposer_::~SingletonDisposer_()                                  \
    {                                                                                 \
        if (mIsSetAsSingleton_)                                                       \
        {                                                                             \
            CLASS::sInstance = nullptr;                                               \
        }                                                                             \
    }

#endif // SEAD_TASKMGR_H_
