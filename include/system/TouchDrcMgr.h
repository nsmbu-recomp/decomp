#pragma once

#include <effect/EffectObjBase.h>
#include <heap/seadDisposer.h>
#include <math/seadVector.h>

class TouchDrcMgr
{
    // createInstance() Address: 0x02893DE4
    // deleteInstance() Address: Deleted
    // sInstance        Address: 0x101E10C0
    SEAD_SINGLETON_DISPOSER(TouchDrcMgr);
    
public:
    // Address: 0x02893990
    TouchDrcMgr();

    // Fresh-area post-enter on the TouchDrcMgr singleton. AreaTask::prepare
    // calls this after initialize. When CourseTask player mode at +0x280 is 3,
    // configures the SysControllerWrapper at +0x7A8 through 0x025141B0 and
    // 0x029F2AA8; otherwise clears the flag bytes at +0xA0 and +0x9D.
    // Address: 0x02893E64
    void sub_02893E64();

    // Resets one player touch record at +0x61C: two Vector2f zeros, two
    // words set to -1, and two flag bytes cleared. A slot index of 4 or
    // higher writes the first record. initialize and the constructor call
    // this for slots 0 through 3.
    // Address: 0x028938C0
    void sub_028938C0(u32 slot);

    // Resets GamePad touch state for a new area: default vectors and scale
    // floats, cleared fever and slot flags, four player-record resets through
    // sub_028938C0, and twenty table words at +0x68C set to -1.
    // AreaTask::prepare calls this on the TouchDrcMgr singleton.
    // Address: 0x02893EE4
    void initialize();

    // Address: 0x02895BE8
    bool isFeverMode();
    // Address: 0x02896D70
    void update();

    void setFeverMode(bool fever_mode)
    {
        mFeverMode = fever_mode;
    }

private:
    sead::Vector2f  _10;
    sead::Vector2f  _18;
    sead::Vector2f  _20;
    u32             _28;
    u32             _2c;
    u32             _30;
    f32             _34;
    f32             _38;
    f32             _3c;
    f32             _40;
    f32             _44;
    f32             _48;
    f32             _4c;
    f32             _50;
    f32             _54;
    f32             _58;
    u32             _5c;
    u32             _60;
    u32             _64;
    u32             _68;
    u32             _6c;
    u32             _70;
    u32             _74;
    u32             _78;
    u32             _7c;
    u32             _80;
    u32             _84;
    u8              _88;
    u8              _89;
    u8              _8a;
    u8              _8b;
    u8              _8c;
    u8              _90;
    u8              _91;
    u8              _92;
    u8              _93;
    u8              _94;
    u8              _95;
    u8              _96;
    u8              _97;
    u8              _98;
    u8              _99;
    u8              _9a;
    u8              _9b;
    bool            mFeverMode;
    u8              _9d;
    u8              _9e;
    u8              _9f;
    u8              _a0;
    u8              _a1;
    u8              _a2;
    u8              _a3;
    u8              _a4[16]; // struct
    u8              _b4[10]; // struct
    u8              _be;
    u8              _bf;
    u8              _c0[80]; // struct
    u8              _110[80]; // struct
    u8              _160[1200]; // struct
    u8              _610[12]; // struct
    u8              _61c[112]; // struct
    u8              _68c[80]; // struct
    u8              _6dc[48]; // struct
    u8              _70c[48]; // struct
    u32             _73c;
    EffectObjBase   mEffect;
    u8              mSysControllerWrapper[0x194]; // struct
};
static_assert(sizeof(TouchDrcMgr) == 0x93C, "TouchDrcMgr size mismatch");

// Binds a SysControllerWrapper to the SysController at the given order
// index. Loads the ControllerMgr singleton at 0x101E7EFC, asks 0x0250EB70
// for that SysController, registers the wrapper through 0x029F3F84 with
// repeat settings copied, then installs the 18-entry pad map at 0x100BF690
// through 0x029F3C58 with stick-cross emulation off. TouchDrcMgr
// sub_02893E64 calls this on the wrapper at +0x7A8 with index 4 when
// CourseTask player mode is 3.
// Address: 0x025141B0
void sub_025141B0(void* wrapper, u32 controller_id);

// Applies pad-repeat delay and pulse bytes on a SysControllerWrapper for
// each bit set in mask. Walks bits 0 through the wrapper pad-bit count at
// +0xF8 and, when that bit is set, writes delay_frame at +0xA8+bit and
// pulse_frame at +0xC8+bit. TouchDrcMgr sub_02893E64 calls this on the
// wrapper at +0x7A8 after sub_025141B0 with mask 0x3FFFF, delay 0x1E, and
// pulse 5 when CourseTask player mode is 3.
// Address: 0x029F2AA8
void sub_029F2AA8(void* wrapper, u32 mask, u8 delay_frame, u8 pulse_frame);

// Returns the SysController at the given order among the controllers
// registered on a ControllerMgr. Walks the PtrArray at +0xDC, lazily
// writes the SysController typeInfo vtable at 0x101EAE78 when the guard
// at 0x101E9D40 is clear, DynamicCasts each non-null entry through the
// RTTI vtable at +0x158, and returns the Nth match or null. TouchDrc
// wrapper setup sub_025141B0 calls this on the ControllerMgr singleton
// at 0x101E7EFC with the order index.
// Address: 0x0250EB70
void* sub_0250EB70(void* mgr, s32 order);

// Unregisters a SysControllerWrapper from its previous controller. When
// the wrapper controller pointer at +0x140 is null, returns immediately.
// Otherwise unlinks the wrapper list node at wrapper plus the controller
// node offset at +0x154 through 0x029F1A70, decrements the controller
// wrapper count at +0x150, and clears the wrapper controller pointer.
// Wrapper register sub_029F3F84 calls this before linking the wrapper
// onto a new controller.
// Address: 0x029F3DC0
void sub_029F3DC0(void* wrapper);

// Registers a SysControllerWrapper with a SysController. Unregisters the
// wrapper from any previous controller through 0x029F3DC0, links the
// wrapper list node into the controller wrapper list at +0x148 using the
// node offset at +0x154 through 0x029F1A50, increments the wrapper count
// at +0x150, stores the controller pointer at wrapper +0x140, and when
// copy_repeat_setting is nonzero copies pad-repeat delay and pulse bytes
// through 0x029F3F28. TouchDrc wrapper setup sub_025141B0 calls this with
// the wrapper, the SysController, and repeat-copy 1.
// Address: 0x029F3F84
void sub_029F3F84(void* wrapper, void* controller, u32 copy_repeat_setting);

// Copies pad-repeat delay and pulse bytes from a SysController onto a
// SysControllerWrapper. Copies 0x20 bytes from controller +0xA8 to wrapper
// +0xA8 and 0x20 bytes from controller +0xC8 to wrapper +0xC8 through
// OSBlockMove. Wrapper register sub_029F3F84 calls this when
// copy_repeat_setting is nonzero.
// Address: 0x029F3F28
void sub_029F3F28(void* wrapper, void* controller);

// Installs a pad-config map on a SysControllerWrapper. Stores pad_bit_max
// at +0xF8, copies that many bytes from pad_config into the wrapper pad
// map at +0x174 through OSBlockMove, clears the left and right stick-cross
// start bits at +0xFC and +0x100, and when enable_stickcross_emulation is
// nonzero records the LeftStickUp and RightStickUp indices from the table.
// Then clears the touch-key bit at +0x104 and stores the first Touch index
// from the table. TouchDrc wrapper setup sub_025141B0 calls this with
// pad-bit max 0x12, the 18-entry table at 0x100BF690, and stick-cross
// emulation 0.
// Address: 0x029F3C58
void sub_029F3C58(void* wrapper, s32 pad_bit_max, void* pad_config, u32 enable_stickcross_emulation);

// Finds a ResDic node for a name of the given length. Walks the
// Patricia tree from the root index at dic+0xC, testing name bits
// through 0x02AB108C, then checks the leaf name length and bytes.
// Name lookup 0x02AB1194 calls this with the dictionary, name, and
// name length.
// Address: 0x02AB10B4
void* sub_02AB10B4(void* dic, const void* name, u32 name_len);

// Looks up a name in a ResDic. A null dictionary returns null.
// Otherwise measures the name length, finds the matching node through
// 0x02AB10B4, and converts the node's data offset at +0xC into a
// pointer. Texture init from a res file name at 0x02A374D0 calls this
// after resolving the texture dictionary.
// Address: 0x02AB1194
void* sub_02AB1194(void* dic, const void* name);
