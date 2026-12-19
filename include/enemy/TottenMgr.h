#pragma once

#include <heap/seadDisposer.h>

class Actor;

class TottenMgr
{
    // createInstance()                             Address: 0x02422BA0
    // deleteInstance()                             Address: Deleted
    // sInstance                                    Address: 0x101D0264
    // SingletonDisposer_::~SingletonDisposer_()    Address: 0x02423DB8
    // SingletonDisposer_::sStaticDisposer          Address: 0x101D0268
    // SingletonDisposer_::vtbl                     Address: 0x1009DB94
    SEAD_SINGLETON_DISPOSER(TottenMgr)

public:
    Actor* getTottenActor()
    {
        return mTottenActor;
    }

    // Clears Nabbit slot buffers when the count at this+0x60 is positive.
    // Walks up to 10 eight-byte slots at this+0x10; for each slot whose
    // pointer at +4 is set, finds the containing heap through HeapMgr at
    // 0x101E8040, frees that pointer, and zeros the slot. Then stores 0 as
    // the count. initialize calls this when the stored file at this+0x7C
    // differs from CourseInfo. HeapMgr must already be live.
    // Address: 0x02422C20
    void sub_02422C20();

    // Fills one Nabbit slot from a rail record. Slot indexes below 10 select
    // that eight-byte slot at this+0x10; a larger index uses slot 0. When the
    // record point count is positive, allocates count times 0x2C bytes from
    // the current heap, constructs each record, and on success stores the
    // count and pointer in the slot. Then copies each rail point into the
    // slot buffer, negating Y, with first and last type overrides on slot 0
    // and a one-point follow-up after a type-6 point. HeapMgr at 0x101E8040
    // must already be live. sub_02422F74 calls this with this, the slot
    // index, and the rail record.
    // Address: 0x02422CE0
    void sub_02422CE0(u32 slot_index, void* rail_record);

    // Looks up the current CourseInfo file's rail for rail_id. Returns 0 when
    // that rail is missing. Otherwise records the rail's first point, point
    // count, and rail id, fills the Nabbit slot through sub_02422CE0 with
    // this, slot_index, and that record, and returns 1. CourseInfo at
    // 0x101D18EC and CourseData at 0x101DB048 must already be live.
    // sub_02423018 calls this with this, the rail id, and the slot index.
    // Address: 0x02422F74
    u32 sub_02422F74(u32 rail_id, u32 slot_index);

    // Rebuilds Nabbit path slots for the current course file. Tries rail ids
    // 90 through 99, calling sub_02422F74 with this, the rail id, and the
    // slot index; each success increments the count at this+0x60, and the
    // walk stops at the first missing rail or after ten slots. If that count
    // is positive, stores 1 at this+0x64. CourseInfo and CourseData must
    // already be live because sub_02422F74 reads them. initialize calls this
    // after sub_02422C20 when the stored file at this+0x7C differs.
    // Address: 0x02423018
    void sub_02423018();

    // Looks up the current course area's Nabbit MapActor of type 0x1C3 whose
    // param_0 high byte matches CourseInfo next_goto_no. On a match, copies
    // the 0x18-byte MapActorData into record and returns 1; otherwise returns
    // 0. this is unused. CourseInfo at 0x101D18EC and CourseData at
    // 0x101DB048 must already be live. sub_024233FC calls this with this and
    // a 0x18-byte stack record.
    // Address: 0x0242310C
    u32 sub_0242310C(void* record);

    // Creates Nabbit from a 0x18-byte MapActor record. Converts the record
    // XY to world floats, packs param_0 from the record and this+0x70/+0x74
    // plus NextGoto mp_inner_gap and MainGame save bytes at +0x21DFA/+0x21DFB,
    // then calls ActorMgr::createImmediately. Returns 1 when that create
    // yields a non-null actor, otherwise 0. CourseInfo at 0x101D18EC,
    // CourseData at 0x101DB048, MainGame at 0x101E7D7C, and ActorMgr at
    // 0x101C30C8 must already be live. sub_024233FC calls this with this
    // and the record after sub_0242310C finds a Nabbit.
    // Address: 0x02423228
    u32 sub_02423228(void* record);

    // Looks up the current course's Nabbit spawn record and, when one is
    // found, creates Nabbit from it. Writes a 0x18-byte record through
    // sub_0242310C; if that lookup returns 0, returns 2. Otherwise calls
    // sub_02423228 with this and the record and returns that result.
    // CourseInfo at 0x101D18EC and CourseData at 0x101DB048 must already
    // be live because the lookup reads them. initialize calls this on
    // this when the slot count at this+0x60 is positive.
    // Address: 0x024233FC
    u32 sub_024233FC();

    // Prepares Nabbit area state when the MainGame save byte at +0x21DFA is set
    // and CourseTask player mode at +0x280 is 0. Rebuilds slot data when the
    // stored file at this+0x7C differs from CourseInfo, then rolls a 25% flag
    // bit for each slot. AreaTask::prepare calls this on the TottenMgr singleton.
    // Address: 0x02423454
    void initialize();

    // Offsets the actor XY by a CourseInfo world pair, then subtracts
    // (0.95 / BgScrollMgr+0x100) times screen width from X and adds that
    // factor times screen height to Y. Writes the adjusted XY and 0.95 as Z.
    // this is unused. CourseInfo at 0x101D18EC and BgScrollMgr at 0x101E7C54
    // must already be live. sub_024237EC calls this when the apply-flag is set.
    // Address: 0x024235AC
    void sub_024235AC(void* xy, void* z, void* actor_pos);

    // Places Nabbit from actor XY when the apply-flag is clear. Starts from
    // actor X+64 and Y-32, then replaces those offsets for CourseInfo worlds
    // 0, 2, and 5. Subtracts (0.95 / BgScrollMgr+0x100) times screen width
    // from X and adds that factor times screen height to Y, then writes XY
    // and 0.95 as Z. this is unused. CourseInfo at 0x101D18EC and BgScrollMgr
    // at 0x101E7C54 must already be live. sub_024237EC calls this when the
    // apply-flag is clear.
    // Address: 0x024236F0
    void sub_024236F0(void* xy, void* z, void* actor_pos);

    // Places Nabbit from the actor pointer at this+0x68. Copies that actor's
    // position, sets Z to 1.0, then calls sub_024235AC when the apply-flag
    // byte at the object behind 0x101E7D9C +0x11 is set, otherwise
    // sub_024236F0. Writes the resulting X/Y/Z onto BgScrollMgr at +0x108,
    // +0x10C, and +0x104. sub_024238C8 tail-calls this.
    // Address: 0x024237EC
    void sub_024237EC();

    // After MapActor area-enter, AreaTask::prepare calls this on the TottenMgr
    // singleton. Returns when the MainGame save byte at +0x21DFA is clear or
    // CourseTask player mode at +0x280 is not 0; otherwise tail-calls
    // sub_024237EC to place Nabbit.
    // Address: 0x024238C8
    void sub_024238C8();

    // Returns immediately and leaves the manager unchanged.
    // AreaTask::exit calls this on the TottenMgr singleton.
    // Address: 0x02423F4C
    void sub_02423F4C();

protected:
    u32     _10[(0x68 - 0x10) / sizeof(u32)];
    Actor*  mTottenActor;
    u32     _6c[(0x198 - 0x6C) / sizeof(u32)];
};
static_assert(sizeof(TottenMgr) == 0x198);

// Returns the high byte of the input word. TottenMgr::sub_0242310C
// calls this on MapActor param_0 and compares the result with
// CourseInfo next_goto_no. Makes no nested calls and has no side
// effects.
// Address: 0x029DCCD4
u32 sub_029DCCD4(u32 param_0);

// Returns bits 8 through 15 of the input word. TottenMgr::sub_02423228
// calls this on MapActor param_0. Makes no nested calls and has no
// side effects.
// Address: 0x029DCCDC
u32 sub_029DCCDC(u32 param_0);

// Returns the low 8 bits of the input word. TottenMgr::sub_02423228
// calls this on MapActor param_0. Makes no nested calls and has no
// side effects.
// Address: 0x029DCCE4
u32 sub_029DCCE4(u32 param_0);

// Returns bit 16 of the input word as 0 or 1. TottenMgr::sub_02423228
// calls this on MapActor param_0. Makes no nested calls and has no
// side effects.
// Address: 0x029DCCEC
u32 sub_029DCCEC(u32 param_0);

// Constructs the 0xFC-byte auto-scroll manager. A null this allocates
// that block from operator new at 0x029F1594 and returns null when the
// allocation fails. Runs the IDisposer constructor at 0x02A0A2FC, stores
// vtable 0x1018B3D8 at +0xC, constructs the 0x0C-byte member at +0x10
// through 0x029A380C, clears the flag bytes at +0x1C through +0x1E and
// +0x20 through +0x21, and writes 1 at +0x1F when CourseTask player mode
// at +0x280 is 1. Creates the nested object at +0x24 through 0x029A40A4
// and the nested object at +0x28 through 0x029A55D4 with the course file,
// next-goto record, and this manager. Constructs EffectObjBase members at
// +0x2C and +0x94 and stores vtable 0x1018B3B8 on each. When +0x1F is set
// and CourseInfo scene_enter_type is 1 or 2, writes 1 at +0x20. The
// parent scroll manager pointer is unused. CourseTask at 0x101D15F0 and
// CourseInfo at 0x101D18EC must already be live. BgScrollMgr::initialize
// stores the result at mAutoScrollMgr.
// Address: 0x029A3A4C
void* sub_029A3A4C(void* self, void* file, void* next_goto, void* scroll_mgr);

// Constructs the 0x0C-byte AutoScroll member at manager +0x10. A null
// this allocates 0x0C bytes through operator new at 0x029F1594 and
// returns null when that allocation fails. Clears the nine bytes at
// +0 through +8 and returns the constructed object. AutoScroll manager
// create 0x029A3A4C calls this on that member. Nested operator new
// stays a guest call.
// Address: 0x029A380C
void* sub_029A380C(void* self);
