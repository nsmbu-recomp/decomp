#include <game/CourseTask.h>
#include <game_info/CourseInfo.h>

#include <prim/seadSafeString.h>

#include <cstdint>

namespace sead {

TaskBase::TaskBase(const TaskConstructArg& arg)
{
    (void)arg;
}

CalculateTask::CalculateTask(const TaskConstructArg& arg)
    : TaskBase(arg)
    , mCalcNode(nullptr)
{
}

}  // namespace sead

class ResMgr {
public:
    static ResMgr* instance();
    bool loadCourseResPack(const sead::SafeString& level_name, sead::Heap* heap);
};

namespace {

constexpr uintptr_t kEntryStateEa = 0x101E7D5Cu;
constexpr uintptr_t kMainGameInstanceEa = 0x101E7D7Cu;
constexpr uintptr_t kCourseInfoInstanceEa = 0x101D18ECu;
constexpr uintptr_t kFieldGameInstanceEa = 0x101D1604u;
constexpr uintptr_t kChallengeMgrEa = 0x101D1874u;
constexpr uintptr_t kResMgrInstanceEa = 0x101E7D94u;
constexpr uintptr_t kCourseDataInstanceEa = 0x101DB048u;
constexpr uintptr_t kArchiveHeapEa = 0x101E8040u;
constexpr uintptr_t kArchiveTagEa = 0x100B703Cu;
constexpr uintptr_t kNameInputMgrEa = 0x100B7240u;
constexpr uintptr_t kNameBgRendererEa = 0x100B724Cu;
constexpr uintptr_t kNameWmModeDbEa = 0x100B7258u;
constexpr uintptr_t kNameCourseUnitDataEa = 0x100B7264u;
constexpr uintptr_t kCoursePathFormatEa = 0x100B7104u;
constexpr u32 kMainGameFlagOffset = 0x21DFAu;

constexpr u32 kOsBlockMove = 0x02B07410u;
constexpr u32 kOpenNamedArchive = 0x02A0A7ACu;
constexpr u32 kTrackArchive = 0x02A0D584u;
constexpr u32 kLoadCourseResPack = 0x029D3150u;

constexpr u32 kCalculateTaskCtor = 0x029FC508u;
constexpr u32 kCalculateTaskDtor = 0x029FC2F0u;
constexpr u32 kBufferedSafeStringCtor = 0x02A0A2FCu;
constexpr u32 kBufferedSafeStringDtor = 0x02A0A384u;
constexpr u32 kCourseTaskTailPartDtor = 0x02A04DE8u;
constexpr u32 kCourseTaskLayoutPartDtor = 0x02A067C4u;
constexpr u32 kCourseStringBlockDtor = 0x02A3760Cu;
constexpr u32 kDelegateListUnlink = 0x029F1A70u;
constexpr u32 kOperatorDelete = 0x029F1748u;
constexpr u32 kSingletonDisposerDtor = 0x024BC924u;
constexpr u32 kFieldGameDataCtor = 0x024C1B04u;
constexpr u32 kCourseTaskCalculateTypeInfo = 0x100B7210u;
constexpr u32 kCourseTaskVtbl = 0x100B734Cu;
constexpr u32 kCourseTaskTypeInfo = 0x100B7404u;
constexpr u32 kEmptySafeStringEa = 0x100B720Cu;
constexpr u32 kCourseTaskResourceIdEa = 0x101B8054u;
constexpr u32 kLayoutRefNameEa = 0x100B7024u;
constexpr u32 kLayoutRefTypeEa = 0x100B711Cu;
constexpr u32 kDelegateNodeTypeEa = 0x100B71C4u;
constexpr u32 kDelegateListenerTypeEa = 0x100B71ECu;
constexpr u32 kCourseTaskDelegateFn = 0x024C0B70u;
constexpr u32 kCourseTaskLayoutPartCtor = 0x02A06518u;
constexpr u32 kCourseTaskTailPartCtor = 0x02A04D54u;

struct GuestName {
    u32 text_ea;
    u32 tag_ea;
};

inline u32 guest_word(uintptr_t ea)
{
    return static_cast<u32>(decomp::be32(ea));
}

inline u8 guest_byte(uintptr_t ea)
{
    return *reinterpret_cast<const u8*>(ea);
}

inline void guest_byte(uintptr_t ea, u8 value)
{
    *reinterpret_cast<u8*>(ea) = value;
}

inline u16 guest_half(uintptr_t ea)
{
    return static_cast<u16>((static_cast<u16>(guest_byte(ea)) << 8) | guest_byte(ea + 1u));
}

inline void* guest_object(uintptr_t instance_ea)
{
    return reinterpret_cast<void*>(static_cast<uintptr_t>(guest_word(instance_ea)));
}

inline uintptr_t guest_ea(const void* ptr)
{
    return reinterpret_cast<uintptr_t>(ptr);
}

inline u8 object_byte(const void* object, u32 offset)
{
    return guest_byte(guest_ea(object) + offset);
}

inline u32 object_word(const void* object, u32 offset)
{
    return guest_word(guest_ea(object) + offset);
}

inline CourseInfo* course_info()
{
    return static_cast<CourseInfo*>(guest_object(kCourseInfoInstanceEa));
}

inline void* main_game()
{
    return guest_object(kMainGameInstanceEa);
}

inline void* entry_state()
{
    return guest_object(kEntryStateEa);
}

inline u8* task_byte(CourseTask* task, u32 offset)
{
    return reinterpret_cast<u8*>(task) + offset;
}

inline u32 task_word(CourseTask* task, u32 offset)
{
    return guest_word(guest_ea(task) + offset);
}

void store_be16(uintptr_t ea, u16 value)
{
    guest_byte(ea, static_cast<u8>(value >> 8));
    guest_byte(ea + 1u, static_cast<u8>(value));
}

void init_guest_name_pair(uintptr_t self, u32 offset)
{
    const u32 addr = static_cast<u32>(self + offset);
    void* ptr;
    if (addr == 0u)
    {
        ptr = decomp::call<void*>(0x029F1594u, 8u);
        if (ptr == nullptr)
            return;
    }
    else
    {
        ptr = reinterpret_cast<void*>(static_cast<uintptr_t>(addr));
    }

    const u32 ptr_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(ptr));
    decomp::be32(ptr_ea) = kEmptySafeStringEa;
    decomp::be32(ptr_ea + 4u) = static_cast<u32>(kArchiveTagEa);
}

void init_layout_ref_slot(uintptr_t self, u32 offset)
{
    const u32 addr = static_cast<u32>(self + offset);
    if (addr == 0u)
        return;

    decomp::be32(addr + 0xCu) = 0u;
    decomp::be32(addr) = kLayoutRefNameEa;
    store_be16(addr + 8u, 0u);
    store_be16(addr + 0xAu, 0u);
    decomp::be32(addr + 4u) = 0u;
    decomp::be32(addr) = kLayoutRefTypeEa;
}

void init_course_string_block(uintptr_t self, u32 base, bool zero_leading_word)
{
    if (zero_leading_word)
        decomp::be32(self + base - 4u) = 0u;

    decomp::call<void>(kBufferedSafeStringCtor, reinterpret_cast<void*>(self + base));
    init_guest_name_pair(self, base + 0x10u);
    decomp::be32(self + base + 0xCu) = kCourseTaskResourceIdEa;
    decomp::be32(self + base + 0x18u) = 0u;
    decomp::be32(self + base + 0x1Cu) = 0u;
    init_layout_ref_slot(self, base + 0x20u);
}

void init_course_delegate_node(uintptr_t self)
{
    void* const node = reinterpret_cast<void*>(self + 0x450u);
    decomp::call<void>(kBufferedSafeStringCtor, node);

    const u32 node_ea = static_cast<u32>(self + 0x450u);
    decomp::be32(node_ea + 0x10u) = 0u;
    decomp::be32(node_ea + 0xCu) = kDelegateNodeTypeEa;
    guest_byte(node_ea + 0x38u, 0u);
    decomp::be32(node_ea + 0x1Cu) = 0u;
    decomp::be32(node_ea + 0x18u) = node_ea;
    decomp::be32(node_ea + 0x14u) = 0u;

    const u32 listener_ea = node_ea + 0x24u;
    if (listener_ea != 0u)
    {
        decomp::be32(listener_ea + 4u) = static_cast<u32>(self);
        decomp::be32(listener_ea) = kDelegateListenerTypeEa;
        store_be16(listener_ea + 8u, 0u);
        store_be16(listener_ea + 0xAu, static_cast<u16>(-1));
        decomp::be32(listener_ea + 0xCu) = kCourseTaskDelegateFn;
        decomp::be32(node_ea + 0x20u) = listener_ea;
    }
}

void call_void(u32 addr)
{
    decomp::call<void>(addr, 0u);
}

void call_object(u32 addr, void* object)
{
    decomp::call<void>(addr, object);
}

template <typename T>
T* layout(const GuestPtr<T>& slot)
{
    const u32 ea = guest_word(guest_ea(&slot.addr));
    return reinterpret_cast<T*>(static_cast<uintptr_t>(ea));
}

void create(StaffCreditScene* screen) { decomp::call<void>(0x02657CA4u, screen); }
void create(TimeUp* screen) { decomp::call<void>(0x02666DA8u, screen); }
void create(CourseClear* screen) { decomp::call<void>(0x0258C1F0u, screen); }
void create(ChallengeClear* screen) { decomp::call<void>(0x02537290u, screen); }
void create(ChallengeFailure* screen) { decomp::call<void>(0x025396C4u, screen); }
void create(ShadowStartMessage* screen) { decomp::call<void>(0x02650F7Cu, screen); }
void create(ShadowFail* screen) { decomp::call<void>(0x02650344u, screen); }
void create(ShadowClear* screen) { decomp::call<void>(0x0264E25Cu, screen); }
void create(ModelPlayStandByScene* screen) { decomp::call<void>(0x025F281Cu, screen); }
void create(ChallengeStandByScene* screen) { decomp::call<void>(0x02551B04u, screen); }
void create(MovieFrame* screen) { decomp::call<void>(0x025F4B24u, screen); }
void create(DRCmodeWindow* screen) { decomp::call<void>(0x025BE710u, screen); }
void create(SetUpBtn* screen) { decomp::call<void>(0x02646F58u, screen); }
void create(RecordList* screen) { decomp::call<void>(0x02614CD0u, screen); }
void create(BaloonGuide* screen) { decomp::call<void>(0x02534138u, screen); }
void create(ResultFree* screen) { decomp::call<void>(0x02627FF4u, screen); }
void setup(ResultFree* screen) { decomp::call<void>(0x026287BCu, screen); }
void create(TitleLayout* screen) { decomp::call<void>(0x02667C9Cu, screen); }
void create(SkipLayout* screen) { decomp::call<void>(0x026533B0u, screen); }
void create(SpeedUp* screen) { decomp::call<void>(0x02657278u, screen); }
void create(CoinEditTutorial* screen) { decomp::call<void>(0x025846D4u, screen); }
void create(AttentionScreen* screen) { decomp::call<void>(0x02532D14u, screen); }

void create_game_assist_scene()
{
    if (void* screen = guest_object(0x101D7284u))
        decomp::call<void>(0x025CE934u, screen);
}

void create_add_player()
{
    if (void* screen = guest_object(0x101D31F8u))
        decomp::call<void>(0x0252E6C4u, screen);
}

void create_count_down_start()
{
    if (void* screen = guest_object(0x101D5224u))
        decomp::call<void>(0x0258B084u, screen);
}

void create_challenge_retry_window()
{
    if (void* screen = guest_object(0x101D3728u))
        decomp::call<void>(0x0253B5CCu, screen);
}

void* open_named_archive(u32 name_ea)
{
    GuestName name{name_ea, static_cast<u32>(kArchiveTagEa)};
    return decomp::call<void*>(kOpenNamedArchive, 0u, &name, 0u, 1u, 0u);
}

u32 track_archive(void* archive)
{
    if (archive == nullptr)
        return 1u;
    return decomp::call<u32>(kTrackArchive, guest_object(kArchiveHeapEa), archive);
}

void untrack_archive(u32 track_id)
{
    if (track_id != 1u)
        decomp::call<u32>(kTrackArchive, guest_object(kArchiveHeapEa), track_id);
}

void invoke_archive(void* archive)
{
    const uintptr_t archive_ea = guest_ea(archive);
    const u32 inner_ea = guest_word(archive_ea + 0xCu);
    const u32 function_ea = guest_word(static_cast<uintptr_t>(inner_ea) + 0x2Cu);
    decomp::call<void>(function_ea, archive);
}

void register_file_name(u32 name_ea)
{
    GuestArchiveName name{name_ea, static_cast<u32>(kArchiveTagEa)};
    registerCourseArchiveFile(&name);
}

// High byte of the packed return. The callee stores its result byte at the
// top of a big-endian word, and the caller reads that first stack byte.
u8 packed_result_byte(u32 packed)
{
    return static_cast<u8>(packed >> 24);
}

bool checkpoint_matches(FieldGameData* game_data, CourseInfo* info)
{
    const s32 world_no = static_cast<s32>(object_byte(info, 0x10u));
    const s32 course_no = static_cast<s32>(object_byte(info, 0x11u));
    const s32 index = decomp::call<s32>(0x024BADCCu, game_data, world_no, course_no);
    return index != -1;
}

bool keep_saved_checkpoint(FieldGameData* game_data, CourseInfo* info)
{
    const bool matched = checkpoint_matches(game_data, info);
    const u8 next_file = object_byte(info, 0x1Eu);
    const u32 next_scene = object_word(info, 0x20u);
    const bool resume_scene = next_file != 2u || next_scene == 2u;
    return matched && resume_scene;
}

bool course_wants_entry_flag(CourseInfo* info)
{
    if (decomp::call<bool>(0x024D3888u, info))
        return false;
    if (decomp::call<bool>(0x024D3940u, info))
        return false;
    return true;
}

void update_entry_flag(CourseTask* task)
{
    CourseInfo* const info = course_info();
    const auto mode = task->getGameMode();
    bool enabled = false;

    if (mode == FieldGameMode::cStory) {
        const u32 flags = object_word(main_game(), 0x2Cu);
        if ((flags & 1u) == 0u && (flags & 2u) == 0u)
            enabled = course_wants_entry_flag(info);
    } else if (mode == FieldGameMode::cBoostRush || mode == FieldGameMode::cCoinBattle) {
        enabled = course_wants_entry_flag(info);
    } else if (mode == FieldGameMode::cChallenge) {
        void* const challenge = guest_object(kChallengeMgrEa);
        enabled = decomp::call<s32>(0x024CEA10u, challenge) == 4;
    }

    *task_byte(task, 0x28Du) = enabled ? 1u : 0u;

    const bool clear_slot =
        mode == FieldGameMode::cCoinEdit
        || !decomp::call<bool>(0x024D3928u, info)
        || decomp::call<bool>(0x024D38B4u, info);
    if (clear_slot)
        *task_byte(task, 0x260u) = 0u;
}

void note_world_course_bit(CourseTask* task)
{
    void* const game = main_game();
    const u8 marker = object_byte(game, kMainGameFlagOffset);
    const u8 world_no = object_byte(course_info(), 0x10u);
    u8 enabled = 0u;
    if (marker != 0u && world_no < 7u) {
        const u8 flags = object_byte(game, kMainGameFlagOffset + 2u);
        enabled = (flags & static_cast<u8>(1u << world_no)) != 0u ? 1u : 0u;
    }
    *task_byte(task, 0x304u) = enabled;
}

void apply_input_profile(void* archive, FieldGameMode::Mode mode)
{
    void* const game = main_game();
    void* const input = guest_object(0x101D2DF8u);
    u32 profile = 0u;
    u32 source_ea = 0x105FAA7Cu;
    if (object_byte(game, 0x88u) != 0u) {
        profile = 2u;
        source_ea = static_cast<u32>(guest_ea(game) + 0x88u);
    } else if (mode == FieldGameMode::cChallenge) {
        profile = 1u;
    }
    decomp::call<void>(0x0250CDBCu, input, &profile, reinterpret_cast<void*>(static_cast<uintptr_t>(source_ea)), 0u);
    invoke_archive(archive);
}

void create_gameplay_singletons()
{
    call_void(0x024A5B2Cu); // EventMgr::createInstance
    call_void(0x02008CB4u); // ActorMgr::createInstance
    call_void(0x0200C154u); // ActorStatus::createInstance
    call_void(0x0269B0D8u);
    call_void(0x0268E0ECu);
}

void create_course_singletons(CourseTask* task)
{
    call_void(0x0268BE54u);
    call_void(0x02916AF0u);
    call_void(0x02742D2Cu);
    call_void(0x024BBE40u); // CoinBattleScoreMgr::createInstance
    call_void(0x0219DAF4u); // ActorCollisionCheckMgr::createInstance
    call_void(0x0269BB7Cu);
    call_void(0x02893DE4u); // TouchDrcMgr::createInstance
    call_void(0x020043F0u);
    call_void(0x026CA474u); // ActorCoinMgr::createInstance
    call_void(0x0270B65Cu); // BlockMgr::createInstance
    call_void(0x02027A0Cu); // ScoreMgr::createInstance
    call_void(0x024C12C4u); // CourseTimer::createInstance
    call_void(0x02192460u); // ActorBgCollisionMgr::createInstance
    call_void(0x021B1014u); // UnitBgCollisionHolder::createInstance
    call_void(0x024C1838u);
    call_void(0x022C9288u);
    call_void(0x024C2938u); // FlagCtrl::createInstance
    call_void(0x0269873Cu); // CoinOrigin::createInstance
    call_void(0x024CC864u); // SmallScoreMgr::createInstance
    call_void(0x024BC444u); // CommonWindowMgr::createInstance
    call_void(0x024C635Cu); // SelectCursor::createInstance
    call_object(0x024BCFC4u, task);
    call_void(0x024B2CF8u); // FukidashiMgr::createInstance
    call_void(0x0250A698u);
    call_void(0x02816A7Cu);
    call_void(0x024B8E64u); // BalloonMgr::createInstance
    call_void(0x02891458u);
    call_object(0x028914ECu, guest_object(0x101E10A8u));
    call_void(0x024D967Cu);
    decomp::call<void>(0x024D9744u, guest_object(0x101D2B3Cu), 0u);
    call_void(0x028D3A60u);
    call_object(0x028D3B40u, guest_object(0x101E18E8u));
    call_void(0x024ED434u);
}

void load_course_pack(CourseInfo* info)
{
    u8 path_bytes[8]{};
    struct PathQuery {
        u32 buffer_ea;
        u32 format_ea;
    };
    // The formatter writes the pack name through the guest pointer in the query.
    // The recompiled callee receives this host query and reads those guest addresses.
    PathQuery query{
        static_cast<u32>(guest_ea(path_bytes)),
        static_cast<u32>(kCoursePathFormatEa),
    };
    decomp::call<void>(
        0x0269A2B4u,
        static_cast<u32>(object_byte(info, 0x10u)),
        static_cast<u32>(object_byte(info, 0x11u)),
        &query);
    const u32 formatter_ea = guest_word(static_cast<uintptr_t>(query.format_ea) + 0x14u);
    decomp::call<void>(formatter_ea, &query);

    GuestName pack_name{query.buffer_ea, static_cast<u32>(kArchiveTagEa)};
    decomp::call<bool>(kLoadCourseResPack, guest_object(kResMgrInstanceEa), &pack_name, 0u);
    call_void(0x0269A1B0u);
    call_object(0x0269A244u, guest_object(kCourseDataInstanceEa));
}

void register_open_course_files()
{
    void* const course_data = guest_object(kCourseDataInstanceEa);
    for (u32 file_index = 0u; file_index < 4u; ++file_index) {
        void* const file = decomp::call<void*>(0x0269A2DCu, course_data, file_index);
        if (file == nullptr)
            continue;
        const u32 names_ea = object_word(file, 4u);
        register_file_name(names_ea);
        register_file_name(names_ea + 0x20u);
        register_file_name(names_ea + 0x40u);
        register_file_name(names_ea + 0x60u);
    }
}

void set_course_timer(void* timer, u16 seconds)
{
    decomp::call<void>(0x024C134Cu, timer, static_cast<u32>(seconds));
}

void apply_course_timer(CourseInfo* info)
{
    void* const challenge = guest_object(kChallengeMgrEa);
    if (decomp::call<s32>(0x024CE690u, challenge) != 0)
        return;

    void* const file = decomp::call<void*>(
        0x0269A2DCu,
        guest_object(kCourseDataInstanceEa),
        static_cast<u32>(object_byte(info, 0x12u)));
    const uintptr_t record_ea = static_cast<uintptr_t>(object_word(file, 8u));
    u16 time_clear = guest_half(record_ea + 0x0Au);
    u16 time_mid = guest_half(record_ea + 0x14u);
    u16 time_fast = guest_half(record_ea + 0x16u);
    if (time_clear == 0u)
        time_clear = 500u;
    if (time_mid == 0u)
        time_mid = 300u;
    if (time_fast == 0u)
        time_fast = 200u;
    if (object_byte(main_game(), kMainGameFlagOffset) != 0u) {
        time_clear = 100u;
        time_mid = 100u;
        time_fast = 100u;
    }

    void* const timer = guest_object(0x101D15F4u);
    const u8 next_goto = object_byte(info, 0x13u);
    const u8 record_area = guest_byte(record_ea + 0x10u);
    const u8 record_goto = guest_byte(record_ea + 0x13u);
    if (next_goto == record_area || next_goto == record_goto) {
        set_course_timer(timer, time_clear);
        return;
    }

    const u32 entry_count = object_word(file, 0x98u);
    uintptr_t entry_ea = static_cast<uintptr_t>(object_word(file, 0x20u));
    for (u32 index = 0u; index < entry_count; ++index, entry_ea += 0x18u) {
        if (guest_half(entry_ea) != 0x19u)
            continue;
        const u32 packed = guest_word(entry_ea + 8u);
        const u8 entry_goto = static_cast<u8>(packed >> 16);
        if (entry_goto != next_goto)
            continue;
        const u32 kind = packed & 0xFu;
        if (kind == 0u)
            set_course_timer(timer, time_mid);
        else if (kind == 1u)
            set_course_timer(timer, time_fast);
        else
            set_course_timer(timer, time_clear);
        return;
    }
    set_course_timer(timer, time_clear);
}

}  // namespace

// Address: 0x024BCAA0
CourseTask::CourseTask(const sead::TaskConstructArg& arg) : sead::CalculateTask(arg) {
    uintptr_t self = static_cast<uintptr_t>(decomp::guest_gpr(3));
    if (self == 0u)
    {
        self = reinterpret_cast<uintptr_t>(decomp::call<void*>(0x029F1594u, 0x5A4u));
        if (self == 0u)
            return;
    }

    decomp::call<void>(
        kCalculateTaskCtor,
        reinterpret_cast<void*>(self),
        const_cast<sead::TaskConstructArg*>(&arg),
        reinterpret_cast<void*>(static_cast<uintptr_t>(kCourseTaskCalculateTypeInfo)));

    decomp::be32(self + 0x70u) = kCourseTaskVtbl;
    decomp::be32(self + 0x20u) = kCourseTaskTypeInfo;

    for (u32 offset = 0xCCu; offset <= 0x120u; offset += 4u)
        decomp::be32(self + offset) = 0u;
    guest_byte(self + 0xC8u, 0u);
    guest_byte(self + 0xC9u, 0u);

    decomp::call<void>(kFieldGameDataCtor, reinterpret_cast<void*>(self + 0x124u));

    init_course_string_block(self, 0x30Cu, true);
    init_course_string_block(self, 0x34Cu, false);
    init_course_string_block(self, 0x38Cu, false);
    init_course_string_block(self, 0x3CCu, false);
    init_course_string_block(self, 0x40Cu, false);

    decomp::be32(self + 0x44Cu) = 0u;
    init_course_delegate_node(self);

    decomp::call<void>(kCourseTaskLayoutPartCtor, reinterpret_cast<void*>(self + 0x48Cu));
    decomp::call<void>(kCourseTaskTailPartCtor, reinterpret_cast<void*>(self + 0x538u));

    decomp::be32(self + 0x590u) = 0u;
    guest_byte(self + 0x594u, 0u);
    decomp::be32(self + 0x598u) = 0xFFFFFFFFu;
    guest_byte(self + 0x59Cu, 0u);
    decomp::be32(self + 0x5A0u) = 0u;
}

// Address: 0x024BC950
CourseTask::~CourseTask()
{
    uintptr_t self = static_cast<uintptr_t>(decomp::guest_gpr(3));
    const u32 destroy_storage = decomp::guest_gpr(4);

    if (self == 0u)
        return;

    decomp::be32(self + 0x20u) = kCourseTaskTypeInfo;

    decomp::call<void>(kCourseTaskTailPartDtor, reinterpret_cast<void*>(self + 0x538u), 2u);
    decomp::call<void>(kCourseTaskLayoutPartDtor, reinterpret_cast<void*>(self + 0x48Cu), 2u);

    if (static_cast<u32>(self + 0x450u) != 0u)
    {
        if (guest_byte(self + 0x488u) != 0u)
        {
            decomp::be32(self + 0x45Cu) = kDelegateNodeTypeEa;
            const u32 listener_ea = guest_word(self + 0x46Cu);
            if (listener_ea != 0u)
            {
                decomp::call<void>(kDelegateListUnlink, reinterpret_cast<void*>(self + 0x460u));
                decomp::be32(self + 0x46Cu) = 0u;
                const uintptr_t listener = static_cast<uintptr_t>(listener_ea);
                decomp::be32(listener + 8u) = guest_word(listener + 8u) - 1u;
            }
            guest_byte(self + 0x488u, 0u);
        }

        decomp::call<void>(kBufferedSafeStringDtor, reinterpret_cast<void*>(self + 0x450u), 0u);
    }

    static constexpr u32 kStringBlockOffsets[] = {0x40Cu, 0x3CCu, 0x38Cu, 0x34Cu, 0x30Cu};
    for (const u32 offset : kStringBlockOffsets)
        decomp::call<void>(kCourseStringBlockDtor, reinterpret_cast<void*>(self + offset), 2u);

    decomp::call<void>(kSingletonDisposerDtor, reinterpret_cast<void*>(self + 0xC8u), 2u);

    decomp::call<void>(kCalculateTaskDtor, reinterpret_cast<void*>(self), 0u);

    if ((destroy_storage & 1u) != 0u)
        decomp::call<void>(kOperatorDelete, reinterpret_cast<void*>(self));
}

// Address: 0x024BD86C
void CourseTask::prepare()
{
    void* const state = entry_state();
    const u32 entry_mode = object_word(state, 0x10u);
    if (entry_mode == 1u || entry_mode == 2u)
        call_object(0x029CB318u, state);

    const u32 setup_result = decomp::call<u32>(0x024B4884u, 0u);
    decomp::call<u32>(0x020298DCu, setup_result);

    CourseInfo* const info = course_info();
    decomp::call<void>(0x024D29A4u, info);

    void* const field_game = guest_object(kFieldGameInstanceEa);
    decomp::call<void>(
        kOsBlockMove,
        &mGameData,
        reinterpret_cast<u8*>(field_game) + 0x10u,
        static_cast<u32>(sizeof(FieldGameData)),
        0u);
    decomp::call<void>(0x024C2044u, &mGameData);
    call_object(0x024BCE88u, this);
    guest_byte(guest_ea(main_game()) + kMainGameFlagOffset + 0x12u, 0u);

    if (!keep_saved_checkpoint(&mGameData, info))
        decomp::call<void>(0x024BAD4Cu, &mGameData);

    u8* const picture_panes = reinterpret_cast<u8*>(&mGameData) + 0x10u;
    for (u32 pane = 0u; pane < 3u; ++pane) {
        const s8 glyph = static_cast<s8>(picture_panes[pane]);
        decomp::call<void>(0x024BCFACu, this, glyph);
    }

    const u32 pane_result = decomp::call<u32>(
        0x024CD56Cu,
        reinterpret_cast<u8*>(main_game()) + 0x34u,
        static_cast<u32>(object_byte(info, 0x10u)),
        static_cast<u32>(object_byte(info, 0x11u)));
    *task_byte(this, 0x264u) = packed_result_byte(pane_result);

    update_entry_flag(this);
    note_world_course_bit(this);

    void* const input_archive = open_named_archive(static_cast<u32>(kNameInputMgrEa));
    const u32 input_track = track_archive(input_archive);
    call_void(0x0250C348u); // InputMgr::createInstance
    apply_input_profile(input_archive, getGameMode());
    untrack_archive(input_track);

    create_gameplay_singletons();

    void* const background_archive = open_named_archive(static_cast<u32>(kNameBgRendererEa));
    const u32 background_track = track_archive(background_archive);
    call_void(0x0268F428u);
    invoke_archive(background_archive);
    untrack_archive(background_track);

    create_course_singletons(this);

    if (decomp::call<bool>(0x024C2910u, &mGameData.getGameMode())) {
        void* const world_map_archive = open_named_archive(static_cast<u32>(kNameWmModeDbEa));
        const u32 world_map_track = track_archive(world_map_archive);
        decomp::call<void>(0x024EDAA0u, guest_object(0x101D2D18u), 0u);
        invoke_archive(world_map_archive);
        untrack_archive(world_map_track);
    }

    decomp::call<void>(0x026987C8u, guest_object(0x101DB040u), 0u); // CoinOrigin::initialize
    call_object(0x024C18B8u, guest_object(0x101D15FCu));

    void* const unit_archive = open_named_archive(static_cast<u32>(kNameCourseUnitDataEa));
    const u32 unit_track = track_archive(unit_archive);

    const u32 state_mode = object_word(entry_state(), 0x10u);
    if (state_mode != 1u && state_mode != 2u)
        load_course_pack(course_info());

    register_open_course_files();
    invoke_archive(unit_archive);
    untrack_archive(unit_track);

    CourseInfo* const loaded_info = course_info();
    decomp::call<u32>(0x024D29B8u, loaded_info);
    const u32 scene_enter = object_word(loaded_info, 0x18u);
    decomp::call<void>(0x024D299Cu, loaded_info, scene_enter);
    *task_byte(this, 0xCAu) = scene_enter == 2u ? 1u : 0u;
    decomp::call<void>(
        0x029C8508u,
        guest_object(0x101E7D58u),
        static_cast<u32>(object_byte(loaded_info, 0x10u)),
        static_cast<u32>(object_byte(loaded_info, 0x11u)),
        0u);
    call_object(0x026CA03Cu, guest_object(0x101DB43Cu));

    if (getGameMode() == FieldGameMode::cCoinEdit) {
        const u32 coin_edit = decomp::call<u32>(0x024BD7C8u, this);
        decomp::be32(guest_ea(this) + 0x308u) = coin_edit;
    }

    call_void(0x0202ADC4u);
    decomp::call<void>(0x0200A738u, 1u, 0u); // ActorResLoader::load
    if (decomp::call<bool>(0x024C2924u, &mGameData.getGameMode())) {
        const u32 slot = task_word(this, 0x58u);
        void* const dv_mii = reinterpret_cast<void*>(static_cast<uintptr_t>(task_word(this, 0x44u + slot * 4u)));
        call_object(0x022A6048u, dv_mii);
    }
    call_object(0x024C29D4u, guest_object(0x101D160Cu)); // FlagCtrl::initialize

    if (getGameMode() == FieldGameMode::cChallenge) {
        void* const challenge = guest_object(kChallengeMgrEa);
        decomp::call<void>(0x024CE594u, challenge, static_cast<u32>(object_byte(challenge, 0x1E7Eu)));
    }
    apply_course_timer(course_info());

    call_object(0x0200959Cu, guest_object(0x101C30C8u)); // ActorMgr::initialize
    decomp::call<void>(0x0291713Cu, guest_object(0x101E6994u), &mGameData);
    decomp::call<void>(0x02742F9Cu, guest_object(0x101DC398u), &mGameData);
    call_object(0x0269BC94u, guest_object(0x101DB06Cu));
    decomp::call<void>(0x0268E888u, guest_object(0x101DAFC0u), 0u);
    decomp::call<void>(0x0268F7F0u, guest_object(0x101DAFE8u), 0u);
    call_object(0x0250A840u, guest_object(0x101D2DB0u));

    const u32 layout_ea = task_word(this, 0xCCu);
    if (layout_ea != 0u) {
        const u32 inner_ea = guest_word(static_cast<uintptr_t>(layout_ea) + 0x14A0u);
        const u32 function_ea = guest_word(static_cast<uintptr_t>(inner_ea) + 0xCu);
        decomp::call<void>(function_ea, reinterpret_cast<void*>(static_cast<uintptr_t>(layout_ea)));
    }
    if (StaffCreditScene* screen = layout(mStaffCreditScene))
        create(screen);
    create_game_assist_scene();
    create_add_player();
    create_count_down_start();
    create_challenge_retry_window();
    if (AttentionScreen* screen = layout(mAttentionScreen))
        create(screen);
    if (TimeUp* screen = layout(mTimeUp))
        create(screen);
    if (CourseClear* screen = layout(mCourseClear))
        create(screen);
    if (ShadowStartMessage* screen = layout(mShadowStartMessage))
        create(screen);
    if (ShadowFail* screen = layout(mShadowFail))
        create(screen);
    if (ShadowClear* screen = layout(mShadowClear))
        create(screen);
    if (ChallengeClear* screen = layout(mChallengeClear))
        create(screen);
    if (ChallengeFailure* screen = layout(mChallengeFailure))
        create(screen);
    if (ChallengeStandByScene* screen = layout(mChallengeStandByScene)) {
        decomp::call<void>(0x024E4318u, guest_object(0x101D2C60u), 0u); // LightMapMgr::initialize
        create(screen);
    }
    if (MovieFrame* screen = layout(mMovieFrame))
        create(screen);
    if (DRCmodeWindow* screen = layout(mDRCmodeWindow))
        create(screen);
    if (SetUpBtn* screen = layout(mSetUpBtn))
        create(screen);
    if (ResultFree* screen = layout(mResultFree)) {
        create(screen);
        setup(screen);
    }
    if (RecordList* screen = layout(mRecordList))
        create(screen);
    if (BaloonGuide* screen = layout(mBaloonGuide))
        create(screen);
    if (TitleLayout* screen = layout(mTitleLayout))
        create(screen);
    if (SkipLayout* screen = layout(mSkipLayout))
        create(screen);
    if (SpeedUp* screen = layout(mSpeedUp))
        create(screen);
    if (CoinEditTutorial* screen = layout(mCoinEditTutorial))
        create(screen);
    if (ModelPlayStandByScene* screen = layout(mModelPlayStandByScene))
        create(screen);

    call_object(0x024CC8E8u, guest_object(0x101D1860u));
    call_object(0x024BC4C4u, guest_object(0x101D15E8u)); // CommonWindowMgr::create
    call_object(0x024C63E0u, guest_object(0x101D17A8u)); // SelectCursor::create
    const u32 trailing_ea = guest_word(0x101D830Cu);
    if (trailing_ea != 0u)
        call_object(0x025FBCF0u, reinterpret_cast<void*>(static_cast<uintptr_t>(trailing_ea)));
    call_object(0x025F2F50u, guest_object(0x101D7FE0u));
    call_object(0x024B3544u, guest_object(0x101D157Cu));
    const u32 optional_ea = guest_word(0x101D4264u);
    if (optional_ea != 0u)
        call_object(0x0255B524u, reinterpret_cast<void*>(static_cast<uintptr_t>(optional_ea)));
    call_object(0x026444A8u, guest_object(0x101D9AB0u));
    const u32 last_optional_ea = guest_word(0x101DA700u);
    if (last_optional_ea != 0u)
        call_object(0x026661D8u, reinterpret_cast<void*>(static_cast<uintptr_t>(last_optional_ea)));

    call_void(0x02422BA0u); // TottenMgr::createInstance
    call_object(0x024230A8u, guest_object(0x101D0264u));
    decomp::call<void>(0x02994044u, guest_object(0x101E7B28u), this);
    call_void(0x0202AEDCu);
}

ResMgr* ResMgr::instance()
{
    return reinterpret_cast<ResMgr*>(static_cast<uintptr_t>(decomp::be32(0x101E7D94u)));
}

bool ResMgr::loadCourseResPack(const sead::SafeString& level_name, sead::Heap* heap)
{
    return decomp::call<bool>(
        0x029D3150u,
        static_cast<uint32_t>(reinterpret_cast<uintptr_t>(this)),
        static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&level_name)),
        static_cast<uint32_t>(reinterpret_cast<uintptr_t>(heap)));
}

CourseTask* CourseTask::sInstance = nullptr;

// Address: 0x024BC924
CourseTask::SingletonDisposer_::~SingletonDisposer_()
{
    if (mIsSetAsSingleton_)
        CourseTask::sInstance = nullptr;
}

namespace sead {

TaskBase::~TaskBase() {}

CalculateTask::~CalculateTask() {}

}  // namespace sead
