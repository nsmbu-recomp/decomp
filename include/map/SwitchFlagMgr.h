#pragma once

#include <container/seadSafeArray.h>
#include <heap/seadDisposer.h>

/**
 * @details Combination of NSMBW's @c dSwitchFlagMng_c & @c dPSwManager_c
 */
class SwitchFlagMgr
{
    // sInstance    Address: 0x101DB06C
    SEAD_SINGLETON_DISPOSER(SwitchFlagMgr)

public:
    static const s32 cFlag_Num = 64;

    enum PSwitchType
    {
        cPSwitchType_Num = 3
    };

    enum FlagType
    {
        cFlagType_Normal = 0,
        cFlagType_GreenCoin,
        cFlagType_Switch,
        cFlagType_SwitchMultiUse
    };

private:
    struct FlagStruct1
    {
        u32 duration;   // In seconds
        u32 _4;
        u8  flag;
    };
    static_assert(sizeof(FlagStruct1) == 0xC);

    struct FlagStruct2
    {
        u64 _0;
        f32 _8;
        f32 _c;
        u8  _10;
        u8  _11;
    };
    static_assert(sizeof(FlagStruct2) == 0x18);

public:
    // duration: 0 = permanent, N = 10 * N sec
    /**
     * @param duration 0 = permanent, N = 10*N seconds.
     * @par Address: 0x0269CD68
     */
    void set(u8 flag_bit, u8 duration, bool activate, bool timed_reverse = false, bool = false, u32 = 0, FlagType type = cFlagType_Normal);

    // Address: 0x0269D654
    u64 condenseEventIds(u32 event_id_1, u32 event_id_2);

    u64 getSwitchFlag() const
    {
        return mSwitchFlag;
    }

    bool isActivated(u8 flag_bit) const
    {
        return mSwitchFlag & (1ULL << flag_bit);
    }

    // Returns the mPSwitchFlag bits selected by type.
    // Address: 0x0269BF04
    u32 checkPSwitch(PSwitchType type);

    bool isPSwitch()
    {
        return checkPSwitch(PSwitchType(0)) != 0;
    }

    // Clears the P-switch flag word mPSwitchFlag.
    // Address: 0x0269BC50
    void sub_0269BC50();

    // Writes the P-switch timer for type. Types 0-2 write that slot;
    // a type of 3 or more writes the first timer slot.
    // Address: 0x0269BC5C
    void sub_0269BC5C(PSwitchType type, s32 timer);

    // Writes the P-switch _920 word for type. Types 0-2 write that slot;
    // a type of 3 or more writes the first _920 slot.
    // Address: 0x0269BC78
    void sub_0269BC78(PSwitchType type, u32 value);

    // Course-start reset. Clears the +0x938 byte, zeros mSwitchFlag,
    // clears every FlagStruct1 slot, writes 0xFF at +0x918, then clears
    // P-switch flags and zeros each P-switch timer and _920 slot.
    // Address: 0x0269BC94
    void sub_0269BC94();

    // Fresh-enter helper. Applies FlagStruct1 slots whose duration is
    // non-zero: clears the slot, sets or clears the matching mSwitchFlag
    // bit from the slot flag's low bit, then notifies if any slot changed.
    // Address: 0x0269BD70
    void sub_0269BD70();

    // Area-enter init. Fresh enter resets FlagStruct2 rows and loads the
    // course-file default switch bits; re-enter applies pending flag toggles
    // and clears P-switch state, then ORs the file-default high word.
    // Address: 0x0269BF18
    void sub_0269BF18(bool enter_fresh, s32 file_no);

    // Returns the P-switch flag word mPSwitchFlag.
    // Address: 0x0269D70C
    u32 sub_0269D70C() const;

private:
    u64                                     mSwitchFlag;
    sead::SafeArray<FlagStruct1, cFlag_Num> _18;
    sead::SafeArray<FlagStruct2, cFlag_Num> _318;
    u32                                     _918[(0x91C - 0x918) / sizeof(u32)];
    u32                                     mPSwitchFlag;
    sead::SafeArray<u32, cPSwitchType_Num>  _920;
    sead::SafeArray<s32, cPSwitchType_Num>  mPSwitchTimer;
    u32                                     _938[(0x940 - 0x938) / sizeof(u32)];
};
static_assert(sizeof(SwitchFlagMgr) == 0x940);
