#include <game/AreaTask.h>

#include <container/seadTreeNode.h>
#include <game_info/CourseInfo.h>
#include <map/CourseData.h>
#include <prim/seadSafeString.h>

namespace {

constexpr u32 kCalculateTaskCtor = 0x029FC508u;
constexpr u32 kCalculateTaskDtor = 0x029FC2F0u;
constexpr u32 kAreaTaskNameEa = 0x100B6888u;
constexpr u32 kOperatorDelete = 0x029F1748u;
constexpr u32 kSingletonDisposerDtor = 0x024B5228u;
constexpr u32 kTailPartDeleter = 0x02A25C60u;
constexpr u32 kControllerWrapperDtor = 0x02A3760Cu;
constexpr u32 kMemsetPatternDtor = 0x02AFA490u;

}  // namespace

namespace sead {

IDisposer::IDisposer() {}
IDisposer::~IDisposer() {}

TaskBase::TaskBase(const TaskConstructArg& arg)
{
    (void)arg;
}

TaskBase::~TaskBase() {}

void TaskBase::prepare() {}
void TaskBase::enterCommon() {}
void TaskBase::enter() {}
void TaskBase::exit() {}
void TaskBase::onEvent(const TaskEvent&) {}
void TaskBase::doneDestroy() {}

MethodTreeNode::MethodTreeNode(CriticalSection*) {}
void MethodTreeNode::detachAll() {}

TreeNode::TreeNode() {}

CalculateTask::CalculateTask(const TaskConstructArg& arg)
    : TaskBase(arg)
    , mCalcNode(nullptr)
{
    (void)arg;
}

CalculateTask::~CalculateTask() {}

void CalculateTask::pauseCalc(bool) {}
void CalculateTask::pauseDraw(bool) {}
void CalculateTask::pauseCalcRec(bool) {}
void CalculateTask::pauseDrawRec(bool) {}
void CalculateTask::pauseCalcChild(bool) {}
void CalculateTask::pauseDrawChild(bool) {}
void CalculateTask::attachCalcImpl() {}
void CalculateTask::attachDrawImpl() {}
void CalculateTask::detachCalcImpl() {}
void CalculateTask::detachDrawImpl() {}
const RuntimeTypeInfo::Interface* CalculateTask::getCorrespondingMethodTreeMgrTypeInfo() const
{
    return nullptr;
}
MethodTreeNode* CalculateTask::getMethodTreeNode(s32) { return nullptr; }
void CalculateTask::calc() {}

const RuntimeTypeInfo::Root TaskBase::sTypeInfo;
const RuntimeTypeInfo::Derive<TaskBase> CalculateTask::sTypeInfo;
const RuntimeTypeInfo::Root MethodTreeNode::sTypeInfo;

}  // namespace sead

AreaTask* AreaTask::sInstance = nullptr;

namespace {

constexpr u32 kOperatorNew = 0x029F1594u;
constexpr u32 kMemsetPattern = 0x02AFA350u;
constexpr u32 kSysControllerWrapperCtor = 0x02A0A2FCu;
constexpr u32 kSub_02A2587C = 0x02A2587Cu;

constexpr u32 kNameEa20 = 0x100B6974u;
constexpr u32 kVtableEa = 0x100B6984u;
constexpr u32 kPairAEa = 0x100B6884u;
constexpr u32 kPairBEa = 0x100B6750u;
constexpr u32 kLaneTagEa = 0x101A8054u;
constexpr u32 kRemoteStructEa = 0x100B6738u;
constexpr u32 kRemotePtrEa = 0x100B6800u;
constexpr u32 kBoundMinEa = 0x100B6868u;
constexpr u32 kBoundMaxEa = 0x100B686Cu;
constexpr u32 kTailVtableEa = 0x100B64F8u;
constexpr u32 kTailWordBbcEa = 0x100B64D0u;
constexpr u32 kFloatBc8Ea = 0x100B6878u;
constexpr u32 kFloatBccEa = 0x100B687Cu;
constexpr u32 kFloatBd4Ea = 0x100B6880u;
constexpr u32 kFloatBc0_0Ea = 0x100B6870u;
constexpr u32 kFloatBc0_4Ea = 0x100B6874u;
constexpr u32 kSysControllerFillEa = 0x02514150u;
constexpr u32 kCourseInfoInstanceEa = 0x101D18ECu;
constexpr u32 kCourseDataInstanceEa = 0x101DB048u;
constexpr u32 kCourseDataGetFile = 0x0269A2DCu;

inline u32 guest_ea(uintptr_t ptr) { return static_cast<u32>(ptr); }

inline void g_st8(uintptr_t ea, u8 value)
{
    *reinterpret_cast<u8*>(ea) = value;
}

inline void g_st16(u32 ea, u16 value)
{
    g_st8(ea, static_cast<u8>(value >> 8));
    g_st8(ea + 1u, static_cast<u8>(value));
}

inline void g_st32(u32 ea, u32 value) { decomp::be32(ea) = value; }

inline u32 g_ld32(u32 ea) { return decomp::be32(ea); }

inline f32 g_ldf32(u32 ea) { return decomp::bef32(ea); }

inline bool addic_addr_is_zero(uintptr_t base, u32 offset)
{
    return static_cast<u32>(base + offset) == 0u;
}

void init_pair_pointers(uintptr_t obj, u32 offset)
{
    const u32 ea = static_cast<u32>(obj + offset);
    if (addic_addr_is_zero(obj, offset))
    {
        void* block = decomp::call<void*>(kOperatorNew, 8u);
        if (block == nullptr)
            return;
        const u32 block_ea = guest_ea(reinterpret_cast<uintptr_t>(block));
        g_st32(block_ea, kPairAEa);
        g_st32(block_ea + 4u, kPairBEa);
        return;
    }

    g_st32(ea, kPairAEa);
    g_st32(ea + 4u, kPairBEa);
}

void init_remote_lane_slot(uintptr_t obj, u32 offset)
{
    if (addic_addr_is_zero(obj, offset))
        return;

    const u32 slot_ea = static_cast<u32>(obj + offset);
    uintptr_t buf = obj + offset;
    uintptr_t write_ea = buf;
    if (addic_addr_is_zero(obj, offset))
    {
        void* block = decomp::call<void*>(kOperatorNew, 0x10u);
        if (block == nullptr)
            return;
        write_ea = reinterpret_cast<uintptr_t>(block);
    }

    g_st32(static_cast<u32>(write_ea + 0xCu), 0u);
    g_st32(static_cast<u32>(write_ea), kRemoteStructEa);
    g_st16(static_cast<u32>(write_ea + 8u), 0u);
    g_st16(static_cast<u32>(write_ea + 0xAu), 0u);
    g_st32(static_cast<u32>(write_ea + 4u), 0u);
    g_st32(slot_ea, kRemotePtrEa);
}

void init_pad_lane(uintptr_t obj, u32 base)
{
    decomp::call<void>(kSysControllerWrapperCtor, reinterpret_cast<void*>(obj + base));
    init_pair_pointers(obj, base + 0x10u);
    g_st32(static_cast<u32>(obj + base + 0xCu), kLaneTagEa);
    g_st32(static_cast<u32>(obj + base + 0x18u), 0u);
    g_st32(static_cast<u32>(obj + base + 0x1Cu), 0u);
    init_remote_lane_slot(obj, base + 0x20u);
}

void init_bound_box(uintptr_t obj)
{
    uintptr_t bound = obj + 0x71Cu;
    uintptr_t write_ea = bound;
    if (addic_addr_is_zero(obj, 0x71Cu))
    {
        void* block = decomp::call<void*>(kOperatorNew, 0x10u);
        if (block == nullptr)
            return;
        write_ea = reinterpret_cast<uintptr_t>(block);
    }

    const u32 ea = static_cast<u32>(write_ea);
    decomp::bef32(ea) = decomp::bef32(kBoundMinEa);
    decomp::bef32(ea + 8u) = decomp::bef32(kBoundMaxEa);
    decomp::bef32(ea + 4u) = decomp::bef32(kBoundMinEa);
    decomp::bef32(ea + 0xCu) = decomp::bef32(kBoundMaxEa);
}

void replicate_controller_memset(uintptr_t obj)
{
    constexpr u32 kControllerVtable170 = 0x100BF6A4u;
    constexpr u32 kControllerType13C = 0x100BF6DCu;
    constexpr u32 kPadConfigSrc = 0x1019E8BCu;

    for (u32 index = 0; index < 4u; ++index)
    {
        const u32 elem_ea = static_cast<u32>(obj + 0xCCu + index * 0x194u);
        for (u32 off = 0; off < 0x194u; ++off)
            g_st8(elem_ea + off, 0u);
        for (u32 off = 0; off < 0x1Cu; ++off)
            g_st8(elem_ea + 0x174u + off, *reinterpret_cast<const u8*>(kPadConfigSrc + off));
        g_st32(elem_ea + 0x170u, kControllerVtable170);
        g_st32(elem_ea + 0x13Cu, kControllerType13C);
    }
}

void init_bc0_pair(uintptr_t obj)
{
    const u32 stored_ea = static_cast<u32>(obj + 0xBBCu);
    g_st32(stored_ea, kTailWordBbcEa);

    uintptr_t write_ea = obj + 0xBC0u;
    if (addic_addr_is_zero(obj, 0xBC0u))
    {
        void* block = decomp::call<void*>(kOperatorNew, 8u);
        if (block == nullptr)
            return;
        write_ea = reinterpret_cast<uintptr_t>(block);
    }

    const u32 ea = static_cast<u32>(write_ea);
    decomp::bef32(ea) = decomp::bef32(kFloatBc0_0Ea);
    decomp::bef32(ea + 4u) = decomp::bef32(kFloatBc0_4Ea);
}

}  // namespace

// Address: 0x024B5398
AreaTask::AreaTask(const sead::TaskConstructArg& arg) : sead::CalculateTask(arg) {
    uintptr_t obj = static_cast<uintptr_t>(decomp::guest_gpr(3));
    if (obj == 0)
    {
        obj = reinterpret_cast<uintptr_t>(decomp::call<void*>(kOperatorNew, 0xBE4u));
        if (obj == 0)
            return;
    }

    decomp::call<void>(kCalculateTaskCtor,
                        reinterpret_cast<void*>(obj),
                        const_cast<sead::TaskConstructArg*>(&arg),
                        reinterpret_cast<void*>(static_cast<uintptr_t>(kAreaTaskNameEa)));

    g_st8(obj + 0xCAu, 0u);
    g_st8(obj + 0xC8u, 0u);
    g_st8(obj + 0xC9u, 1u);
    g_st32(static_cast<u32>(obj + 0x20u), kNameEa20);
    g_st8(obj + 0xCBu, 0u);
    g_st32(static_cast<u32>(obj + 0x70u), kVtableEa);

    const u32 controllers_ea = static_cast<u32>(obj + 0xCCu);
    if (addic_addr_is_zero(obj, 0xCCu))
        (void)decomp::call<void*>(kOperatorNew, 0x650u);

    decomp::call<void>(kMemsetPattern,
                        reinterpret_cast<void*>(static_cast<uintptr_t>(controllers_ea)),
                        4u,
                        0x194u,
                        reinterpret_cast<void*>(static_cast<uintptr_t>(kSysControllerFillEa)));
    replicate_controller_memset(obj);

    init_bound_box(obj);

    g_st32(static_cast<u32>(obj + 0x72Cu), 0u);
    g_st8(obj + 0x740u, 0u);
    g_st32(static_cast<u32>(obj + 0x744u), static_cast<u32>(-1));
    g_st32(static_cast<u32>(obj + 0x738u), 0u);
    g_st32(static_cast<u32>(obj + 0x734u), 0u);
    g_st8(obj + 0x748u, 0u);
    g_st32(static_cast<u32>(obj + 0x73Cu), 0u);
    g_st8(obj + 0x741u, 0u);
    g_st32(static_cast<u32>(obj + 0x730u), 0u);

    if (addic_addr_is_zero(obj, 0x749u))
        (void)decomp::call<void*>(kOperatorNew, 4u);

    g_st8(obj + 0x754u, 0u);
    g_st8(obj + 0x74Eu, 0u);
    g_st32(static_cast<u32>(obj + 0x750u), 0u);
    g_st8(obj + 0x74Du, 0u);

    init_pad_lane(obj, 0x758u);
    init_pad_lane(obj, 0x798u);
    init_pad_lane(obj, 0x7D8u);
    init_pad_lane(obj, 0x818u);
    init_pad_lane(obj, 0x858u);
    init_pad_lane(obj, 0x898u);
    init_pad_lane(obj, 0x8D8u);
    init_pad_lane(obj, 0x918u);
    init_pad_lane(obj, 0x958u);
    init_pad_lane(obj, 0x998u);
    init_pad_lane(obj, 0x9D8u);

    g_st32(static_cast<u32>(obj + 0xA18u), kTailVtableEa);
    decomp::call<void>(kSub_02A2587C, reinterpret_cast<void*>(obj + 0xA1Cu));
    init_bc0_pair(obj);

    g_st32(static_cast<u32>(obj + 0xBE0u), 0u);
    g_st32(static_cast<u32>(obj + 0xBDCu), 0u);
    g_st32(static_cast<u32>(obj + 0xBD8u), 0u);
    g_st8(obj + 0xBD0u, 0u);
    decomp::bef32(static_cast<u32>(obj + 0xBD4u)) = decomp::bef32(kFloatBd4Ea);
    decomp::bef32(static_cast<u32>(obj + 0xBCCu)) = decomp::bef32(kFloatBccEa);
    decomp::bef32(static_cast<u32>(obj + 0xBC8u)) = decomp::bef32(kFloatBc8Ea);

    u32 fill_index = 0;
    const u32 fill_base = static_cast<u32>(obj + 0x749u);
    for (;;)
    {
        g_st8(fill_base + fill_index, 0u);
        fill_index += 1u;
        if (fill_index == 4u)
            break;
    }

    decomp::set_guest_gpr(3, static_cast<u32>(obj));
}

namespace sead {
template <>
const char SafeStringBase<char>::cNullChar = '\0';
}

// Address: 0x024B5228
AreaTask::SingletonDisposer_::~SingletonDisposer_()
{
    const u32 destroy_storage = decomp::guest_gpr(4);
    if (this == nullptr)
        return;
    if (mIsSetAsSingleton_)
        AreaTask::sInstance = nullptr;
    if ((destroy_storage & 1u) != 0u)
        decomp::call<void>(kOperatorDelete, this);
}

// Address: 0x024B5254
AreaTask::~AreaTask()
{
    uintptr_t self = static_cast<uintptr_t>(decomp::guest_gpr(3));
    const u32 destroy_storage = decomp::guest_gpr(4);

    if (self == 0u)
        return;

    decomp::be32(self + 0x20u) = kNameEa20;

    decomp::call<void>(kTailPartDeleter, reinterpret_cast<void*>(self + 0xA1Cu), 2u);

    static constexpr u32 kPadLaneOffsets[] = {0x9D8u, 0x998u, 0x958u, 0x918u, 0x8D8u, 0x898u,
                                               0x858u, 0x818u, 0x7D8u, 0x798u, 0x758u};
    for (const u32 offset : kPadLaneOffsets)
        decomp::call<void>(kControllerWrapperDtor, reinterpret_cast<void*>(self + offset), 2u);

    decomp::call<void>(kMemsetPatternDtor,
                        reinterpret_cast<void*>(self + 0xCCu),
                        4u,
                        0x194u,
                        reinterpret_cast<void*>(static_cast<uintptr_t>(kSysControllerFillEa)),
                        0u,
                        0u);

    decomp::call<void>(kSingletonDisposerDtor, reinterpret_cast<void*>(self + 0xC8u), 2u);
    decomp::call<void>(kCalculateTaskDtor, reinterpret_cast<void*>(self), 0u);

    if ((destroy_storage & 1u) != 0u)
        decomp::call<void>(kOperatorDelete, reinterpret_cast<void*>(self));
}

// Address: 0x024B5B20
void AreaTask::setLoopType()
{
    const uintptr_t info_ea =
        static_cast<uintptr_t>(decomp::be32(kCourseInfoInstanceEa));
    const s32 file_index =
        static_cast<s32>(*reinterpret_cast<const u8*>(info_ea + 0x12u));

    CourseData* const course_data = reinterpret_cast<CourseData*>(
        static_cast<uintptr_t>(decomp::be32(kCourseDataInstanceEa)));
    CourseDataFile* const file =
        decomp::call<CourseDataFile*>(kCourseDataGetFile, course_data, file_index);

    const uintptr_t self = reinterpret_cast<uintptr_t>(this);
    g_st32(static_cast<u32>(self + 0x72Cu), 0u);

    const u32 options_ea = decomp::be32(reinterpret_cast<uintptr_t>(file) + 8u);
    const u16 loop = decomp::be16(options_ea + 8u);
    if ((loop & 1u) != 0u)
        g_st32(static_cast<u32>(self + 0x72Cu), 1u);
}

// Address: 0x024B814C
void AreaTask::setCourseOut()
{
    const uintptr_t self = reinterpret_cast<uintptr_t>(this);
    g_st8(self + 0x74Du, 1u);
}

// Address: 0x024B8034
f32 AreaTask::getLoopPosX(f32 x)
{
    const u32 self = static_cast<u32>(reinterpret_cast<uintptr_t>(this));
    if (g_ld32(self + 0x72Cu) == 0u)
        return x;

    const f32 min_x = g_ldf32(self + 0x71Cu);
    const f32 max_x = g_ldf32(self + 0x724u);
    const f32 span = max_x - min_x;

    f32 pos = x;
    if (pos < min_x)
    {
        while (pos < min_x)
            pos += span;
    }

    while (pos >= max_x)
    {
        pos -= span;
        if (pos < min_x)
        {
            while (pos < min_x)
                pos += span;
        }
    }

    return pos;
}