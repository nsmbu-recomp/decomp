#include <game/FieldGame.h>
#include <game_info/CourseInfo.h>

namespace {

// Address: 0x024C203C
void sub_024C203C(FieldGameData* data, s32 coinNum)
{
    *reinterpret_cast<s32*>(reinterpret_cast<u8*>(data) + 0x134) = coinNum;
}

// Address: 0x024C2044
void sub_024C2044(FieldGameData* data)
{
    for (s32 i = 0; i < cPlayerNum; ++i)
        data->getPlayerData(i).coin_cnt = 0;
}

// Address: 0x024BAD4C
void sub_024BAD4C(u8* checkPoint)
{
    decomp::be32(checkPoint) = 0xFFFFFFFFu;
    checkPoint[4] = 0;
    checkPoint[5] = 0;
    checkPoint[6] = 0;
    checkPoint[7] = 0;
    decomp::be32(checkPoint + 0x08) = 0;

    for (s32 i = 0; i < 2; ++i)
        checkPoint[0x0C + i] = 0xFF;

    for (s32 i = 0; i < 3; ++i)
        checkPoint[0x0E + i] = 0;

    for (s32 i = 0; i < 3; ++i)
        checkPoint[0x10 + i] = 0xFF;
}

// Address: 0x024BADCC
s32 sub_024BADCC(u8* checkPoint, u8 world, u8 course)
{
    if (checkPoint[4] != world)
        return -1;

    if (checkPoint[5] != course)
        return -1;

    return static_cast<s32>(decomp::be32(checkPoint));
}

void fill3Bytes0xFF(u8* bytes)
{
    for (s32 i = 0; i < 3; ++i)
        bytes[i] = 0xFF;
}

void init0x144_0xE(u8* self)
{
    u32* words = reinterpret_cast<u32*>(self + 0x144);

    for (s32 i = 0; i < 5; ++i)
        words[i] = 0xE;
}

} // namespace

// Address: 0x024BADF4
void FieldGameData::setCheckPoint(s32 index, u8 byteC, u8 byteE, u32 field8, u8 world, u8 course, u8 fileNo, u8 nextGotoNo, const u8* glyphs)
{
    u8* self = reinterpret_cast<u8*>(this);

    decomp::be32(self) = static_cast<u32>(index);

    u8* slotC = self + 0x0C;
    if (index < 2)
        slotC += index;
    *slotC = byteC;

    u8* slotE = self + 0x0E;
    if (index < 2)
        slotE += index;
    *slotE = byteE;

    self[6] = fileNo;
    decomp::be32(self + 0x08) = field8;
    self[5] = course;
    self[4] = world;
    self[7] = nextGotoNo;

    u8* dst = self + 0x10;
    for (s32 i = 0; i < 3; ++i)
        dst[i] = glyphs[i];
}

// Address: 0x024C2230
void FieldGameData::sub_024C2230(FieldGameMode::Mode mode)
{
    (void)mode;

    u8* self = reinterpret_cast<u8*>(this);

    sub_024C203C(this, 0);
    decomp::be32(self + 0x138) = 0;
    sub_024C2044(this);

    CourseInfo* courseInfo = CourseInfo::instance();
    const u8* courseBytes = reinterpret_cast<const u8*>(courseInfo);
    const FieldGameMode::Mode gameMode = mGameMode.getMode();

    if (gameMode == FieldGameMode::cCoinBattle || gameMode == FieldGameMode::cCoinEdit)
    {
        sub_024BAD4C(self);
        fill3Bytes0xFF(self + 0x13D);
        courseInfo->setNextFileNo(0);
        courseInfo->setNextNextGotoNo(0xFF);
        courseInfo->setNextSceneEnterType(1);
    }
    else if (gameMode == FieldGameMode::cChallenge)
    {
        sub_024BAD4C(self);
        fill3Bytes0xFF(self + 0x13D);
    }
    else
    {
        const s32 checkPointIndex = static_cast<s32>(decomp::be32(self));

        if (checkPointIndex != -1)
        {
            const s32 match =
                sub_024BADCC(self, courseBytes[0x1C], courseBytes[0x1D]);

            if (match != 0)
            {
                self[0x13D] = self[0x10];
                self[0x13E] = self[0x11];
                self[0x13F] = self[0x12];
                courseInfo->setNextFileNo(self[6]);
                courseInfo->setNextNextGotoNo(self[7]);
                courseInfo->setNextSceneEnterType(2);
                init0x144_0xE(self);
                self[0x1A4] = 0;
                decomp::be32(self + 0x164) = 0xE;
                return;
            }
        }

        sub_024BAD4C(self);
        fill3Bytes0xFF(self + 0x13D);
        courseInfo->setNextFileNo(0);
        courseInfo->setNextNextGotoNo(0xFF);
        courseInfo->setNextSceneEnterType(1);
    }

    init0x144_0xE(self);
    self[0x1A4] = 0;
    decomp::be32(self + 0x164) = 0xE;
}