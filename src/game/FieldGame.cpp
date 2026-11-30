#include <game/FieldGame.h>
#include <game_info/CourseInfo.h>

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

