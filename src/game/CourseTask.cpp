#define NSMBU_COURSETASK_BODY 1
#include <game/CourseTask.h>

namespace sead {
class SafeString;
class Heap;
}

class ResMgr {
public:
    static ResMgr* instance();
    bool loadCourseResPack(const sead::SafeString& level_name, sead::Heap* heap);
};

namespace {

inline uint32_t g_ld32(uint32_t ea) { return decomp::be32(ea); }
inline void g_st32(uint32_t ea, uint32_t v) { decomp::be32(ea) = v; }

inline uint8_t g_ld8(uint32_t ea)
{
    return *reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(ea));
}

inline void g_st8(uint32_t ea, uint8_t v)
{
    *reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(ea)) = v;
}

inline uint16_t g_ld16(uint32_t ea)
{
    return static_cast<uint16_t>((g_ld8(ea) << 8) | g_ld8(ea + 1));
}

inline void g_st16(uint32_t ea, uint16_t v)
{
    g_st8(ea, static_cast<uint8_t>(v >> 8));
    g_st8(ea + 1, static_cast<uint8_t>(v));
}

inline void cr_set_s(uint8_t* cr, uint8_t xer_so, int f, int32_t a, int32_t b)
{
    cr[4 * f + 0] = a < b;
    cr[4 * f + 1] = a > b;
    cr[4 * f + 2] = a == b;
    cr[4 * f + 3] = xer_so;
}

inline void cr_set_u(uint8_t* cr, uint8_t xer_so, int f, uint32_t a, uint32_t b)
{
    cr[4 * f + 0] = a < b;
    cr[4 * f + 1] = a > b;
    cr[4 * f + 2] = a == b;
    cr[4 * f + 3] = xer_so;
}

inline void cr0_rc(uint8_t* cr, uint8_t xer_so, uint32_t v)
{
    cr_set_s(cr, xer_so, 0, static_cast<int32_t>(v), 0);
}

}  // namespace

// Address: 0x024BD86C
void CourseTask::prepare()
{
    uint32_t r0 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0;
    uint32_t r11 = 0, r12 = 0, r20 = 0, r21 = 0, r22 = 0, r23 = 0, r24 = 0, r25 = 0;
    uint32_t r26 = 0, r27 = 0, r28 = 0, r29 = 0, r30 = 0, r31 = 0;
    uint32_t sp = decomp::guest_gpr(1);
    uint8_t cr[32]{};
    uint8_t xer_so = 0;
    r31 = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(this));
    r3 = r31;
    { uint32_t ea = sp + 0xFFFFFF70u; g_st32(ea, sp); sp = ea; } /* 024BD86C: 9421FF70 */
    { uint32_t ea = sp + 0x00000060u; g_st32(ea + 0, r20); g_st32(ea + 4, r21); g_st32(ea + 8, r22); g_st32(ea + 12, r23); g_st32(ea + 16, r24); g_st32(ea + 20, r25); g_st32(ea + 24, r26); g_st32(ea + 28, r27); g_st32(ea + 32, r28); g_st32(ea + 36, r29); g_st32(ea + 40, r30); g_st32(ea + 44, r31); } /* 024BD870: BE810060 */
    /* mflr */ /* 024BD874: 7C0802A6 */
    g_st32(sp + 0x00000094u, r0); /* 024BD878: 90010094 */
    r12 = 0u + 0x101E0000u; /* 024BD87C: 3D80101E */
    r12 = g_ld32(r12 + 0x00007D5Cu); /* 024BD880: 818C7D5C */
    r9 = g_ld32(r12 + 0x00000010u); /* 024BD884: 812C0010 */
    cr_set_s(cr, xer_so, 0, (int32_t)r9, 2); /* 024BD888: 2C090002 */
    r31 = r3; /* 024BD88C: 7C7F1B78 */
    if (cr[2]) { goto l_024BD89C; } /* 024BD890: 4182000C */
    cr_set_s(cr, xer_so, 0, (int32_t)r9, 1); /* 024BD894: 2C090001 */
    if (!cr[2]) { goto l_024BD8A4; } /* 024BD898: 4082000C */
l_024BD89C: ;
    r3 = r12; /* 024BD89C: 7D836378 */
    decomp::call<u32>(0x029CB318u, r3, r4, r5, r6, r7, r8, r9, r10);
l_024BD8A4: ;
    r27 = 0u + 0x00000000u; /* 024BD8A4: 3B600000 */
    r3 = r27; /* 024BD8A8: 7F63DB78 */
    decomp::call<u32>(0x024B4884u, r3, r4, r5, r6, r7, r8, r9, r10);
    decomp::call<u32>(0x020298DCu, r3, r4, r5, r6, r7, r8, r9, r10);
    r28 = 0u + 0x101D0000u; /* 024BD8B4: 3F80101D */
    r3 = g_ld32(r28 + 0x000018ECu); /* 024BD8B8: 807C18EC */
    decomp::call<void>(0x024D29A4u, reinterpret_cast<void*>(static_cast<uintptr_t>(decomp::be32(0x101D18ECu))));
    r8 = 0u + 0x101D0000u; /* 024BD8C0: 3D00101D */
    r8 = g_ld32(r8 + 0x00001604u); /* 024BD8C4: 81081604 */
    r6 = r27; /* 024BD8C8: 7F66DB78 */
    r5 = 0u + 0x000001E4u; /* 024BD8CC: 38A001E4 */
    r3 = r31 + 0x00000124u; /* 024BD8D0: 387F0124 */
    r4 = r8 + 0x00000010u; /* 024BD8D4: 38880010 */
    decomp::call<void>(0x2B07410u, reinterpret_cast<void*>(static_cast<uintptr_t>(r3)), reinterpret_cast<void*>(static_cast<uintptr_t>(r4)), r5, r6);
    r3 = r31 + 0x00000124u; /* 024BD8DC: 387F0124 */
    decomp::call<void>(0x024C2044u, reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(this) + 0x124u));
    r3 = r31; /* 024BD8E4: 7FE3FB78 */
    decomp::call<void>(0x024BCE88u, this);
    r29 = 0u + 0x101E0000u; /* 024BD8EC: 3FA0101E */
    r30 = 0u + 0x00020000u; /* 024BD8F0: 3FC00002 */
    { uint32_t ea = r29 + 0x00007D7Cu; r5 = g_ld32(ea); r29 = ea; } /* 024BD8F4: 84BD7D7C */
    r30 = r30 + 0x00001DFAu; /* 024BD8F8: 3BDE1DFA */
    r7 = r5 + r30; /* 024BD8FC: 7CE5F214 */
    g_st8(r7 + 0x00000012u, r27); /* 024BD900: 9B670012 */
    { uint32_t ea = r28 + 0x000018ECu; r26 = g_ld32(ea); r28 = ea; } /* 024BD904: 875C18EC */
    r3 = r26; /* 024BD908: 7F43D378 */
    decomp::call<bool>(0x024D3888u, reinterpret_cast<void*>(static_cast<uintptr_t>(r3)));
    cr_set_s(cr, xer_so, 0, (int32_t)r3, 0); /* 024BD910: 2C030000 */
    if (!cr[2]) { goto l_024BD96C; } /* 024BD914: 40820058 */
    r3 = r26; /* 024BD918: 7F43D378 */
    decomp::call<bool>(0x024D38B4u, reinterpret_cast<void*>(static_cast<uintptr_t>(r3)));
    cr_set_s(cr, xer_so, 0, (int32_t)r3, 0); /* 024BD920: 2C030000 */
    if (!cr[2]) { goto l_024BD96C; } /* 024BD924: 40820048 */
    r4 = g_ld8(r26 + 0x00000010u); /* 024BD928: 889A0010 */
    r3 = r31 + 0x00000124u; /* 024BD92C: 387F0124 */
    r5 = g_ld8(r26 + 0x00000011u); /* 024BD930: 88BA0011 */
    decomp::call<void>(0x024BADCCu, reinterpret_cast<void*>(static_cast<uintptr_t>(r3)), static_cast<u8>(r4), static_cast<u8>(r5));
    r0 = g_ld8(r26 + 0x0000001Eu); /* 024BD938: 881A001E */
    r10 = ~(r3 | r3); /* 024BD93C: 7C6A18F8 */
    { uint64_t t = (uint64_t)r10 + 0xFFFFFFFFu; r11 = (uint32_t)t; xer_so = (uint8_t)(t >> 32); } /* 024BD940: 316AFFFF */
    cr_set_s(cr, xer_so, 0, (int32_t)r0, 2); /* 024BD944: 2C000002 */
    { uint64_t t = (uint64_t)(uint32_t)~r11 + r10 + xer_so; r11 = (uint32_t)t; xer_so = (uint8_t)(t >> 32); } /* 024BD948: 7D6B5110 */
    if (!cr[2]) { goto l_024BD95C; } /* 024BD94C: 40820010 */
    r4 = g_ld32(r26 + 0x00000020u); /* 024BD950: 809A0020 */
    cr_set_s(cr, xer_so, 0, (int32_t)r4, 2); /* 024BD954: 2C040002 */
    if (!cr[2]) { goto l_024BD964; } /* 024BD958: 4082000C */
l_024BD95C: ;
    cr_set_s(cr, xer_so, 0, (int32_t)r11, 0); /* 024BD95C: 2C0B0000 */
    if (!cr[2]) { goto l_024BD96C; } /* 024BD960: 4082000C */
l_024BD964: ;
    r3 = r31 + 0x00000124u; /* 024BD964: 387F0124 */
    decomp::call<void>(0x024BAD4Cu, reinterpret_cast<void*>(static_cast<uintptr_t>(r3)));
l_024BD96C: ;
    r11 = r31 + 0x00000134u; /* 024BD96C: 397F0134 */
    r4 = 0u + 0x00000000u; /* 024BD970: 38800000 */
l_024BD974: ;
    r5 = g_ld8(r11 + r4); /* 024BD974: 7CAB20AE */
    r3 = r31; /* 024BD978: 7FE3FB78 */
    r5 = (uint32_t)(int32_t)(int8_t)r5; /* 024BD97C: 7CA50774 */
    decomp::call<void>(0x024BCFACu, this, static_cast<s8>(r5));
    r4 = r4 + 0x00000001u; /* 024BD984: 38840001 */
    cr_set_s(cr, xer_so, 0, (int32_t)r4, 3); /* 024BD988: 2C040003 */
    if (!cr[0]) { goto l_024BD9B4; } /* 024BD98C: 40800028 */
l_024BD990: ;
    cr_set_u(cr, xer_so, 0, r4, 0x0003u); /* 024BD990: 28040003 */
    if (cr[0]) { goto l_024BD974; } /* 024BD994: 4180FFE0 */
    r5 = g_ld8(r11 + 0x00000000u); /* 024BD998: 88AB0000 */
    r3 = r31; /* 024BD99C: 7FE3FB78 */
    r5 = (uint32_t)(int32_t)(int8_t)r5; /* 024BD9A0: 7CA50774 */
    decomp::call<void>(0x024BCFACu, this, static_cast<s8>(r5));
    r4 = r4 + 0x00000001u; /* 024BD9A8: 38840001 */
    cr_set_s(cr, xer_so, 0, (int32_t)r4, 3); /* 024BD9AC: 2C040003 */
    if (cr[0]) { goto l_024BD990; } /* 024BD9B0: 4180FFE0 */
l_024BD9B4: ;
    r5 = g_ld32(r28 + 0x00000000u); /* 024BD9B4: 80BC0000 */
    r7 = g_ld32(r29 + 0x00000000u); /* 024BD9B8: 80FD0000 */
    r4 = g_ld8(r5 + 0x00000010u); /* 024BD9BC: 88850010 */
    r3 = r7 + 0x00000034u; /* 024BD9C0: 38670034 */
    r5 = g_ld8(r5 + 0x00000011u); /* 024BD9C4: 88A50011 */
    decomp::call<void>(0x024CD56Cu, reinterpret_cast<void*>(static_cast<uintptr_t>(r3)), static_cast<u8>(r4), static_cast<u8>(r5));
    g_st32(sp + 0x00000010u, r3); /* 024BD9CC: 90610010 */
    r6 = g_ld32(r31 + 0x00000280u); /* 024BD9D0: 80DF0280 */
    r0 = g_ld8(sp + 0x00000010u); /* 024BD9D4: 88010010 */
    r25 = 0u + 0x00000000u; /* 024BD9D8: 3B200000 */
    cr_set_u(cr, xer_so, 0, r6, 0x0000u); /* 024BD9DC: 28060000 */
    r26 = r31 + 0x00000280u; /* 024BD9E0: 3B5F0280 */
    g_st8(r31 + 0x00000264u, r0); /* 024BD9E4: 981F0264 */
    if (cr[2]) { goto l_024BDA10; } /* 024BD9E8: 41820028 */
    cr_set_u(cr, xer_so, 0, r6, 0x0002u); /* 024BD9EC: 28060002 */
    if (!cr[1]) { goto l_024BDA2C; } /* 024BD9F0: 4081003C */
    cr_set_u(cr, xer_so, 0, r6, 0x0004u); /* 024BD9F4: 28060004 */
    if (cr[2]) { goto l_024BDA50; } /* 024BD9F8: 41820058 */
    g_st8(r31 + 0x0000028Du, r25); /* 024BD9FC: 9B3F028D */
    r5 = g_ld32(r26 + 0x00000000u); /* 024BDA00: 80BA0000 */
    cr_set_s(cr, xer_so, 0, (int32_t)r5, 3); /* 024BDA04: 2C050003 */
    if (!cr[2]) { goto l_024BDA78; } /* 024BDA08: 40820070 */
    goto l_024BDA98; /* 024BDA0C: 4800008C */
l_024BDA10: ;
    r12 = g_ld32(r29 + 0x00000000u); /* 024BDA10: 819D0000 */
    r7 = g_ld32(r12 + 0x0000002Cu); /* 024BDA14: 80EC002C */
    r8 = r7 & 0x00000001u; cr0_rc(cr, xer_so, r8); /* 024BDA18: 54E807FF */
    if (!cr[2]) { goto l_024BDA68; } /* 024BDA1C: 4082004C */
    r9 = g_ld32(r12 + 0x0000002Cu); /* 024BDA20: 812C002C */
    r0 = rotl32(r9, 30) & 0x00000001u; cr0_rc(cr, xer_so, r0); /* 024BDA24: 5520F7FF */
    if (!cr[2]) { goto l_024BDA68; } /* 024BDA28: 40820040 */
l_024BDA2C: ;
    r3 = g_ld32(r28 + 0x00000000u); /* 024BDA2C: 807C0000 */
    decomp::call<bool>(0x024D3888u, reinterpret_cast<void*>(static_cast<uintptr_t>(r3)));
    cr_set_s(cr, xer_so, 0, (int32_t)r3, 0); /* 024BDA34: 2C030000 */
    if (!cr[2]) { goto l_024BDA68; } /* 024BDA38: 40820030 */
    r3 = g_ld32(r28 + 0x00000000u); /* 024BDA3C: 807C0000 */
    decomp::call<bool>(0x024D3940u, reinterpret_cast<void*>(static_cast<uintptr_t>(r3))); /* 024BDA40: 48015F01 */
    cr_set_s(cr, xer_so, 0, (int32_t)r3, 0); /* 024BDA44: 2C030000 */
    if (cr[2]) { goto l_024BDA64; } /* 024BDA48: 4182001C */
    goto l_024BDA68; /* 024BDA4C: 4800001C */
l_024BDA50: ;
    r3 = 0u + 0x101D0000u; /* 024BDA50: 3C60101D */
    r3 = g_ld32(r3 + 0x00001874u); /* 024BDA54: 80631874 */
    decomp::call<u32>(0x024CEA10u, r3, r4, r5, r6, r7, r8, r9, r10);
    cr_set_s(cr, xer_so, 0, (int32_t)r3, 4); /* 024BDA5C: 2C030004 */
    if (!cr[2]) { goto l_024BDA68; } /* 024BDA60: 40820008 */
l_024BDA64: ;
    r25 = 0u + 0x00000001u; /* 024BDA64: 3B200001 */
l_024BDA68: ;
    g_st8(r31 + 0x0000028Du, r25); /* 024BDA68: 9B3F028D */
    r5 = g_ld32(r26 + 0x00000000u); /* 024BDA6C: 80BA0000 */
    cr_set_s(cr, xer_so, 0, (int32_t)r5, 3); /* 024BDA70: 2C050003 */
    if (cr[2]) { goto l_024BDA98; } /* 024BDA74: 41820024 */
l_024BDA78: ;
    r3 = g_ld32(r28 + 0x00000000u); /* 024BDA78: 807C0000 */
    decomp::call<bool>(0x024D3928u, reinterpret_cast<void*>(static_cast<uintptr_t>(r3))); /* 024BDA7C: 48015EAD */
    cr_set_s(cr, xer_so, 0, (int32_t)r3, 0); /* 024BDA80: 2C030000 */
    if (!cr[2]) { goto l_024BDA98; } /* 024BDA84: 40820014 */
    r3 = g_ld32(r28 + 0x00000000u); /* 024BDA88: 807C0000 */
    decomp::call<bool>(0x024D38B4u, reinterpret_cast<void*>(static_cast<uintptr_t>(r3)));
    cr_set_s(cr, xer_so, 0, (int32_t)r3, 0); /* 024BDA90: 2C030000 */
    if (cr[2]) { goto l_024BDA9C; } /* 024BDA94: 41820008 */
l_024BDA98: ;
    g_st8(r31 + 0x00000260u, r27); /* 024BDA98: 9B7F0260 */
l_024BDA9C: ;
    r12 = g_ld32(r29 + 0x00000000u); /* 024BDA9C: 819D0000 */
    r6 = g_ld8(r12 + r30); /* 024BDAA0: 7CCCF0AE */
    cr_set_s(cr, xer_so, 0, (int32_t)r6, 0); /* 024BDAA4: 2C060000 */
    if (cr[2]) { goto l_024BDAE4; } /* 024BDAA8: 4182003C */
    r7 = g_ld32(r28 + 0x00000000u); /* 024BDAAC: 80FC0000 */
    r0 = g_ld8(r7 + 0x00000010u); /* 024BDAB0: 88070010 */
    cr_set_u(cr, xer_so, 0, r0, 0x0007u); /* 024BDAB4: 28000007 */
    if (!cr[0]) { goto l_024BDAE4; } /* 024BDAB8: 4080002C */
    r9 = 0u + 0x00000001u; /* 024BDABC: 39200001 */
    r8 = r12 + r30; /* 024BDAC0: 7D0CF214 */
    r0 = (r0 & 0x20) ? 0 : r9 << (r0 & 31); /* 024BDAC4: 7D200030 */
    r11 = g_ld8(r8 + 0x00000002u); /* 024BDAC8: 89680002 */
    r0 = r0 & 0x000000FFu; /* 024BDACC: 5400063E */
    r10 = r11 & r0; /* 024BDAD0: 7D6A0038 */
    { uint64_t t = (uint64_t)r10 + 0xFFFFFFFFu; r12 = (uint32_t)t; xer_so = (uint8_t)(t >> 32); } /* 024BDAD4: 318AFFFF */
    { uint64_t t = (uint64_t)(uint32_t)~r12 + r10 + xer_so; r0 = (uint32_t)t; xer_so = (uint8_t)(t >> 32); } /* 024BDAD8: 7C0C5110 */
    g_st8(r31 + 0x00000304u, r0); /* 024BDADC: 981F0304 */
    goto l_024BDAEC; /* 024BDAE0: 4800000C */
l_024BDAE4: ;
    r0 = 0u + 0x00000000u; /* 024BDAE4: 38000000 */
    g_st8(r31 + 0x00000304u, r0); /* 024BDAE8: 981F0304 */
l_024BDAEC: ;
    r24 = 0u + 0x100B0000u; /* 024BDAEC: 3F00100B */
    r0 = 0u + 0x100B0000u; /* 024BDAF0: 3C00100B */
    r3 = 0u + 0x00000000u; /* 024BDAF4: 38600000 */
    r24 = r24 + 0x0000703Cu; /* 024BDAF8: 3B18703C */
    { uint64_t t = (uint64_t)r0 + 0x00007240u; r0 = (uint32_t)t; xer_so = (uint8_t)(t >> 32); } /* 024BDAFC: 30007240 */
    r5 = r3; /* 024BDB00: 7C651B78 */
    g_st32(sp + 0x00000038u, r24); /* 024BDB04: 93010038 */
    r4 = sp + 0x00000034u; /* 024BDB08: 38810034 */
    r7 = r5; /* 024BDB0C: 7CA72B78 */
    r6 = 0u + 0x00000001u; /* 024BDB10: 38C00001 */
    g_st32(sp + 0x00000034u, r0); /* 024BDB14: 90010034 */
    decomp::call<u32>(0x02A0A7ACu, r3, r4, r5, r6, r7, r8, r9, r10);
    r23 = r3; cr0_rc(cr, xer_so, r23); /* 024BDB1C: 7C771B79 */
    r22 = 0u + 0x00000001u; /* 024BDB20: 3AC00001 */
    r25 = 0u + 0x101F0000u; /* 024BDB24: 3F20101F */
    if (cr[2]) { goto l_024BDB3C; } /* 024BDB28: 41820014 */
    r3 = g_ld32(r25 + 0xFFFF8040u); /* 024BDB2C: 80798040 */
    r4 = r23; /* 024BDB30: 7EE4BB78 */
    decomp::call<u32>(0x02A0D584u, r3, r4, r5, r6, r7, r8, r9, r10);
    r22 = r3; /* 024BDB38: 7C761B78 */
l_024BDB3C: ;
    r3 = 0u + 0x00000000u; /* 024BDB3C: 38600000 */
    decomp::call<void>(0x0250C348u); /* 024BDB40: 4804E809 */
    r12 = g_ld32(r29 + 0x00000000u); /* 024BDB44: 819D0000 */
    r8 = g_ld32(r12 + 0x00000088u); /* 024BDB48: 810C0088 */
    r9 = g_ld8(r8 + 0x00000000u); /* 024BDB4C: 89280000 */
    r3 = 0u + 0x101D0000u; /* 024BDB50: 3C60101D */
    cr_set_s(cr, xer_so, 0, (int32_t)r9, 0); /* 024BDB54: 2C090000 */
    r3 = g_ld32(r3 + 0x00002DF8u); /* 024BDB58: 80632DF8 */
    if (cr[2]) { goto l_024BDB98; } /* 024BDB5C: 4182003C */
    r10 = 0u + 0x00000002u; /* 024BDB60: 39400002 */
    r4 = sp + 0x00000028u; /* 024BDB64: 38810028 */
    r5 = r12 + 0x00000088u; /* 024BDB68: 38AC0088 */
    r6 = 0u + 0x00000000u; /* 024BDB6C: 38C00000 */
    g_st32(sp + 0x00000028u, r10); /* 024BDB70: 91410028 */
    decomp::call<u32>(0x0250CDBCu, r3, r4, r5, r6, r7, r8, r9, r10);
    r4 = g_ld32(r23 + 0x0000000Cu); /* 024BDB78: 8097000C */
    r5 = g_ld32(r4 + 0x0000002Cu); /* 024BDB7C: 80A4002C */
    r3 = r23; /* 024BDB84: 7EE3BB78 */
    cr_set_s(cr, xer_so, 0, (int32_t)r22, 1); /* 024BDB8C: 2C160001 */
    if (cr[2]) { goto l_024BDC18; } /* 024BDB90: 41820088 */
    goto l_024BDC0C; /* 024BDB94: 48000078 */
l_024BDB98: ;
    r11 = g_ld32(r26 + 0x00000000u); /* 024BDB98: 817A0000 */
    r5 = 0u + 0x105F0000u; /* 024BDB9C: 3CA0105F */
    cr_set_s(cr, xer_so, 0, (int32_t)r11, 4); /* 024BDBA0: 2C0B0004 */
    r5 = r5 + 0xFFFFAA7Cu; /* 024BDBA4: 38A5AA7C */
    if (!cr[2]) { goto l_024BDBE0; } /* 024BDBA8: 40820038 */
    r0 = 0u + 0x00000001u; /* 024BDBAC: 38000001 */
    r4 = sp + 0x0000002Cu; /* 024BDBB0: 3881002C */
    r6 = 0u + 0x00000000u; /* 024BDBB4: 38C00000 */
    g_st32(sp + 0x0000002Cu, r0); /* 024BDBB8: 9001002C */
    decomp::call<u32>(0x0250CDBCu, r3, r4, r5, r6, r7, r8, r9, r10);
    r4 = g_ld32(r23 + 0x0000000Cu); /* 024BDBC0: 8097000C */
    r5 = g_ld32(r4 + 0x0000002Cu); /* 024BDBC4: 80A4002C */
    r3 = r23; /* 024BDBCC: 7EE3BB78 */
    cr_set_s(cr, xer_so, 0, (int32_t)r22, 1); /* 024BDBD4: 2C160001 */
    if (cr[2]) { goto l_024BDC18; } /* 024BDBD8: 41820040 */
    goto l_024BDC0C; /* 024BDBDC: 48000030 */
l_024BDBE0: ;
    r6 = 0u + 0x00000000u; /* 024BDBE0: 38C00000 */
    r4 = sp + 0x00000030u; /* 024BDBE4: 38810030 */
    g_st32(sp + 0x00000030u, r27); /* 024BDBE8: 93610030 */
    decomp::call<u32>(0x0250CDBCu, r3, r4, r5, r6, r7, r8, r9, r10);
    r4 = g_ld32(r23 + 0x0000000Cu); /* 024BDBF0: 8097000C */
    r5 = g_ld32(r4 + 0x0000002Cu); /* 024BDBF4: 80A4002C */
    r3 = r23; /* 024BDBFC: 7EE3BB78 */
    cr_set_s(cr, xer_so, 0, (int32_t)r22, 1); /* 024BDC04: 2C160001 */
    if (cr[2]) { goto l_024BDC18; } /* 024BDC08: 41820010 */
l_024BDC0C: ;
    r3 = g_ld32(r25 + 0xFFFF8040u); /* 024BDC0C: 80798040 */
    r4 = r22; /* 024BDC10: 7EC4B378 */
    decomp::call<u32>(0x02A0D584u, r3, r4, r5, r6, r7, r8, r9, r10);
l_024BDC18: ;
    r3 = 0u + 0x00000000u; /* 024BDC18: 38600000 */
    decomp::call<void>(0x024A5B2Cu); /* 024BDC1C: 4BFE7F11 */
    r3 = 0u + 0x00000000u; /* 024BDC20: 38600000 */
    decomp::call<void>(0x02008CB4u); /* 024BDC24: 4BB4B091 */
    r3 = 0u + 0x00000000u; /* 024BDC28: 38600000 */
    decomp::call<void>(0x0200C154u); /* 024BDC2C: 4BB4E529 */
    r3 = 0u + 0x00000000u; /* 024BDC30: 38600000 */
    decomp::call<u32>(0x0269B0D8u, r3, r4, r5, r6, r7, r8, r9, r10);
    r3 = 0u + 0x00000000u; /* 024BDC38: 38600000 */
    decomp::call<u32>(0x0268E0ECu, r3, r4, r5, r6, r7, r8, r9, r10);
    r0 = 0u + 0x100B0000u; /* 024BDC40: 3C00100B */
    r3 = 0u + 0x00000000u; /* 024BDC44: 38600000 */
    g_st32(sp + 0x00000040u, r24); /* 024BDC48: 93010040 */
    r4 = sp + 0x0000003Cu; /* 024BDC4C: 3881003C */
    r5 = r3; /* 024BDC50: 7C651B78 */
    { uint64_t t = (uint64_t)r0 + 0x0000724Cu; r0 = (uint32_t)t; xer_so = (uint8_t)(t >> 32); } /* 024BDC54: 3000724C */
    r6 = 0u + 0x00000001u; /* 024BDC58: 38C00001 */
    r7 = r5; /* 024BDC5C: 7CA72B78 */
    g_st32(sp + 0x0000003Cu, r0); /* 024BDC60: 9001003C */
    decomp::call<u32>(0x02A0A7ACu, r3, r4, r5, r6, r7, r8, r9, r10);
    r26 = r3; cr0_rc(cr, xer_so, r26); /* 024BDC68: 7C7A1B79 */
    r23 = 0u + 0x00000001u; /* 024BDC6C: 3AE00001 */
    if (cr[2]) { goto l_024BDC84; } /* 024BDC70: 41820014 */
    r3 = g_ld32(r25 + 0xFFFF8040u); /* 024BDC74: 80798040 */
    r4 = r26; /* 024BDC78: 7F44D378 */
    decomp::call<u32>(0x02A0D584u, r3, r4, r5, r6, r7, r8, r9, r10);
    r23 = r3; /* 024BDC80: 7C771B78 */
l_024BDC84: ;
    r3 = 0u + 0x00000000u; /* 024BDC84: 38600000 */
    decomp::call<u32>(0x0268F428u, r3, r4, r5, r6, r7, r8, r9, r10);
    r8 = g_ld32(r26 + 0x0000000Cu); /* 024BDC8C: 811A000C */
    r9 = g_ld32(r8 + 0x0000002Cu); /* 024BDC90: 8128002C */
    r3 = r26; /* 024BDC98: 7F43D378 */
    cr_set_s(cr, xer_so, 0, (int32_t)r23, 1); /* 024BDCA0: 2C170001 */
    if (cr[2]) { goto l_024BDCB4; } /* 024BDCA4: 41820010 */
    r3 = g_ld32(r25 + 0xFFFF8040u); /* 024BDCA8: 80798040 */
    r4 = r23; /* 024BDCAC: 7EE4BB78 */
    decomp::call<u32>(0x02A0D584u, r3, r4, r5, r6, r7, r8, r9, r10);
l_024BDCB4: ;
    r3 = 0u + 0x00000000u; /* 024BDCB4: 38600000 */
    decomp::call<u32>(0x0268BE54u, r3, r4, r5, r6, r7, r8, r9, r10);
    r3 = 0u + 0x00000000u; /* 024BDCBC: 38600000 */
    decomp::call<u32>(0x02916AF0u, r3, r4, r5, r6, r7, r8, r9, r10);
    r3 = 0u + 0x00000000u; /* 024BDCC4: 38600000 */
    decomp::call<u32>(0x02742D2Cu, r3, r4, r5, r6, r7, r8, r9, r10);
    r3 = 0u + 0x00000000u; /* 024BDCCC: 38600000 */
    decomp::call<void>(0x024BBE40u); /* 024BDCD0: 4BFFE171 */
    r3 = 0u + 0x00000000u; /* 024BDCD4: 38600000 */
    decomp::call<void>(0x0219DAF4u); /* 024BDCD8: 4BCDFE1D */
    r3 = 0u + 0x00000000u; /* 024BDCDC: 38600000 */
    decomp::call<u32>(0x0269BB7Cu, r3, r4, r5, r6, r7, r8, r9, r10);
    r3 = 0u + 0x00000000u; /* 024BDCE4: 38600000 */
    decomp::call<void>(0x02893DE4u); /* 024BDCE8: 483D60FD */
    r3 = 0u + 0x00000000u; /* 024BDCEC: 38600000 */
    decomp::call<u32>(0x020043F0u, r3, r4, r5, r6, r7, r8, r9, r10);
    r3 = 0u + 0x00000000u; /* 024BDCF4: 38600000 */
    decomp::call<void>(0x026CA474u); /* 024BDCF8: 4820C77D */
    r3 = 0u + 0x00000000u; /* 024BDCFC: 38600000 */
    decomp::call<void>(0x0270B65Cu); /* 024BDD00: 4824D95D */
    r3 = 0u + 0x00000000u; /* 024BDD04: 38600000 */
    decomp::call<void>(0x02027A0Cu); /* 024BDD08: 4BB69D05 */
    r3 = 0u + 0x00000000u; /* 024BDD0C: 38600000 */
    decomp::call<void>(0x024C12C4u); /* 024BDD10: 480035B5 */
    r3 = 0u + 0x00000000u; /* 024BDD14: 38600000 */
    decomp::call<void>(0x02192460u); /* 024BDD18: 4BCD4749 */
    r3 = 0u + 0x00000000u; /* 024BDD1C: 38600000 */
    decomp::call<void>(0x021B1014u); /* 024BDD20: 4BCF32F5 */
    r3 = 0u + 0x00000000u; /* 024BDD24: 38600000 */
    decomp::call<u32>(0x024C1838u, r3, r4, r5, r6, r7, r8, r9, r10);
    r3 = 0u + 0x00000000u; /* 024BDD2C: 38600000 */
    decomp::call<u32>(0x022C9288u, r3, r4, r5, r6, r7, r8, r9, r10);
    r3 = 0u + 0x00000000u; /* 024BDD34: 38600000 */
    decomp::call<void>(0x024C2938u); /* 024BDD38: 48004C01 */
    r3 = 0u + 0x00000000u; /* 024BDD3C: 38600000 */
    decomp::call<void>(0x0269873Cu); /* 024BDD40: 481DA9FD */
    r3 = 0u + 0x00000000u; /* 024BDD44: 38600000 */
    decomp::call<void>(0x024CC864u); /* 024BDD48: 4800EB1D */
    r3 = 0u + 0x00000000u; /* 024BDD4C: 38600000 */
    decomp::call<void>(0x024BC444u); /* 024BDD50: 4BFFE6F5 */
    r3 = 0u + 0x00000000u; /* 024BDD54: 38600000 */
    decomp::call<void>(0x024C635Cu); /* 024BDD58: 48008605 */
    r3 = r31; /* 024BDD5C: 7FE3FB78 */
    decomp::call<void>(0x024BCFC4u, this);
    r3 = 0u + 0x00000000u; /* 024BDD64: 38600000 */
    decomp::call<void>(0x024B2CF8u); /* 024BDD68: 4BFF4F91 */
    r3 = 0u + 0x00000000u; /* 024BDD6C: 38600000 */
    decomp::call<u32>(0x0250A698u, r3, r4, r5, r6, r7, r8, r9, r10);
    r3 = 0u + 0x00000000u; /* 024BDD74: 38600000 */
    decomp::call<u32>(0x02816A7Cu, r3, r4, r5, r6, r7, r8, r9, r10);
    r3 = 0u + 0x00000000u; /* 024BDD7C: 38600000 */
    decomp::call<void>(0x024B8E64u); /* 024BDD80: 4BFFB0E5 */
    r3 = 0u + 0x00000000u; /* 024BDD84: 38600000 */
    decomp::call<u32>(0x02891458u, r3, r4, r5, r6, r7, r8, r9, r10);
    r3 = 0u + 0x101E0000u; /* 024BDD8C: 3C60101E */
    r3 = g_ld32(r3 + 0x000010A8u); /* 024BDD90: 806310A8 */
    decomp::call<u32>(0x028914ECu, r3, r4, r5, r6, r7, r8, r9, r10);
    r3 = 0u + 0x00000000u; /* 024BDD98: 38600000 */
    decomp::call<u32>(0x024D967Cu, r3, r4, r5, r6, r7, r8, r9, r10);
    r3 = 0u + 0x101D0000u; /* 024BDDA0: 3C60101D */
    r3 = g_ld32(r3 + 0x00002B3Cu); /* 024BDDA4: 80632B3C */
    r4 = 0u + 0x00000000u; /* 024BDDA8: 38800000 */
    decomp::call<u32>(0x024D9744u, r3, r4, r5, r6, r7, r8, r9, r10);
    r3 = 0u + 0x00000000u; /* 024BDDB0: 38600000 */
    decomp::call<u32>(0x028D3A60u, r3, r4, r5, r6, r7, r8, r9, r10);
    r3 = 0u + 0x101E0000u; /* 024BDDB8: 3C60101E */
    r3 = g_ld32(r3 + 0x000018E8u); /* 024BDDBC: 806318E8 */
    decomp::call<u32>(0x028D3B40u, r3, r4, r5, r6, r7, r8, r9, r10);
    r3 = 0u + 0x00000000u; /* 024BDDC4: 38600000 */
    decomp::call<u32>(0x024ED434u, r3, r4, r5, r6, r7, r8, r9, r10);
    r3 = r31 + 0x00000280u; /* 024BDDCC: 387F0280 */
    decomp::call<u32>(0x024C2910u, r3, r4, r5, r6, r7, r8, r9, r10); /* 024BDDD0: 48004B41 */
    cr_set_s(cr, xer_so, 0, (int32_t)r3, 0); /* 024BDDD4: 2C030000 */
    if (cr[2]) { goto l_024BDE58; } /* 024BDDD8: 41820080 */
    r10 = 0u + 0x100B0000u; /* 024BDDDC: 3D40100B */
    r3 = 0u + 0x00000000u; /* 024BDDE0: 38600000 */
    g_st32(sp + 0x00000048u, r24); /* 024BDDE4: 93010048 */
    r4 = sp + 0x00000044u; /* 024BDDE8: 38810044 */
    r5 = r3; /* 024BDDEC: 7C651B78 */
    r10 = r10 + 0x00007258u; /* 024BDDF0: 394A7258 */
    r6 = 0u + 0x00000001u; /* 024BDDF4: 38C00001 */
    r7 = r5; /* 024BDDF8: 7CA72B78 */
    g_st32(sp + 0x00000044u, r10); /* 024BDDFC: 91410044 */
    decomp::call<u32>(0x02A0A7ACu, r3, r4, r5, r6, r7, r8, r9, r10);
    r26 = r3; cr0_rc(cr, xer_so, r26); /* 024BDE04: 7C7A1B79 */
    r23 = 0u + 0x00000001u; /* 024BDE08: 3AE00001 */
    if (cr[2]) { goto l_024BDE20; } /* 024BDE0C: 41820014 */
    r3 = g_ld32(r25 + 0xFFFF8040u); /* 024BDE10: 80798040 */
    r4 = r26; /* 024BDE14: 7F44D378 */
    decomp::call<u32>(0x02A0D584u, r3, r4, r5, r6, r7, r8, r9, r10);
    r23 = r3; /* 024BDE1C: 7C771B78 */
l_024BDE20: ;
    r3 = 0u + 0x101D0000u; /* 024BDE20: 3C60101D */
    r3 = g_ld32(r3 + 0x00002D18u); /* 024BDE24: 80632D18 */
    r4 = 0u + 0x00000000u; /* 024BDE28: 38800000 */
    decomp::call<u32>(0x024EDAA0u, r3, r4, r5, r6, r7, r8, r9, r10);
    r11 = g_ld32(r26 + 0x0000000Cu); /* 024BDE30: 817A000C */
    r12 = g_ld32(r11 + 0x0000002Cu); /* 024BDE34: 818B002C */
    r3 = r26; /* 024BDE3C: 7F43D378 */
    cr_set_s(cr, xer_so, 0, (int32_t)r23, 1); /* 024BDE44: 2C170001 */
    if (cr[2]) { goto l_024BDE58; } /* 024BDE48: 41820010 */
    r3 = g_ld32(r25 + 0xFFFF8040u); /* 024BDE4C: 80798040 */
    r4 = r23; /* 024BDE50: 7EE4BB78 */
    decomp::call<u32>(0x02A0D584u, r3, r4, r5, r6, r7, r8, r9, r10);
l_024BDE58: ;
    r3 = 0u + 0x101E0000u; /* 024BDE58: 3C60101E */
    r3 = g_ld32(r3 + 0xFFFFB040u); /* 024BDE5C: 8063B040 */
    r4 = 0u + 0x00000000u; /* 024BDE60: 38800000 */
    decomp::call<u32>(0x026987C8u, r3, r4, r5, r6, r7, r8, r9, r10); /* 024BDE64: 481DA965 */
    r3 = 0u + 0x101D0000u; /* 024BDE68: 3C60101D */
    r3 = g_ld32(r3 + 0x000015FCu); /* 024BDE6C: 806315FC */
    decomp::call<u32>(0x024C18B8u, r3, r4, r5, r6, r7, r8, r9, r10);
    r0 = 0u + 0x100B0000u; /* 024BDE74: 3C00100B */
    r3 = 0u + 0x00000000u; /* 024BDE78: 38600000 */
    r4 = sp + 0x0000004Cu; /* 024BDE7C: 3881004C */
    { uint64_t t = (uint64_t)r0 + 0x00007264u; r0 = (uint32_t)t; xer_so = (uint8_t)(t >> 32); } /* 024BDE80: 30007264 */
    r5 = r3; /* 024BDE84: 7C651B78 */
    r6 = 0u + 0x00000001u; /* 024BDE88: 38C00001 */
    g_st32(sp + 0x00000050u, r24); /* 024BDE8C: 93010050 */
    r7 = r5; /* 024BDE90: 7CA72B78 */
    g_st32(sp + 0x0000004Cu, r0); /* 024BDE94: 9001004C */
    decomp::call<u32>(0x02A0A7ACu, r3, r4, r5, r6, r7, r8, r9, r10);
    r26 = r3; cr0_rc(cr, xer_so, r26); /* 024BDE9C: 7C7A1B79 */
    r3 = 0u + 0x00000001u; /* 024BDEA0: 38600001 */
    if (cr[2]) { goto l_024BDEB4; } /* 024BDEA4: 41820010 */
    r3 = g_ld32(r25 + 0xFFFF8040u); /* 024BDEA8: 80798040 */
    r4 = r26; /* 024BDEAC: 7F44D378 */
    decomp::call<u32>(0x02A0D584u, r3, r4, r5, r6, r7, r8, r9, r10);
l_024BDEB4: ;
    r12 = 0u + 0x101E0000u; /* 024BDEB4: 3D80101E */
    r12 = g_ld32(r12 + 0x00007D5Cu); /* 024BDEB8: 818C7D5C */
    r9 = g_ld32(r12 + 0x00000010u); /* 024BDEBC: 812C0010 */
    cr_set_s(cr, xer_so, 0, (int32_t)r9, 2); /* 024BDEC0: 2C090002 */
    r23 = r3; /* 024BDEC4: 7C771B78 */
    if (cr[2]) { goto l_024BDF54; } /* 024BDEC8: 4182008C */
    cr_set_s(cr, xer_so, 0, (int32_t)r9, 1); /* 024BDECC: 2C090001 */
    if (cr[2]) { goto l_024BDF54; } /* 024BDED0: 41820084 */
    r6 = g_ld32(r28 + 0x00000000u); /* 024BDED4: 80DC0000 */
    r8 = 0u + 0x100B0000u; /* 024BDED8: 3D00100B */
    g_st8(sp + 0x00000020u, r27); /* 024BDEDC: 9B610020 */
    r7 = 0u + 0x00000008u; /* 024BDEE0: 38E00008 */
    g_st8(sp + 0x00000027u, r27); /* 024BDEE4: 9B610027 */
    r8 = r8 + 0x00007104u; /* 024BDEE8: 39087104 */
    g_st32(sp + 0x0000001Cu, r7); /* 024BDEEC: 90E1001C */
    r0 = sp + 0x00000020u; /* 024BDEF0: 38010020 */
    g_st32(sp + 0x00000018u, r8); /* 024BDEF4: 91010018 */
    g_st32(sp + 0x00000014u, r0); /* 024BDEF8: 90010014 */
    r3 = g_ld8(r6 + 0x00000010u); /* 024BDEFC: 88660010 */
    r4 = g_ld8(r6 + 0x00000011u); /* 024BDF00: 88860011 */
    r5 = sp + 0x00000014u; /* 024BDF04: 38A10014 */
    decomp::call<u32>(0x0269A2B4u, r3, r4, r5, r6, r7, r8, r9, r10);
    r10 = g_ld32(sp + 0x00000018u); /* 024BDF0C: 81410018 */
    r11 = g_ld32(r10 + 0x00000014u); /* 024BDF10: 816A0014 */
    r3 = sp + 0x00000014u; /* 024BDF18: 38610014 */
    g_st32(sp + 0x00000058u, r24); /* 024BDF20: 93010058 */
    r3 = 0u + 0x101E0000u; /* 024BDF24: 3C60101E */
    r12 = g_ld32(sp + 0x00000014u); /* 024BDF28: 81810014 */
    r3 = g_ld32(r3 + 0x00007D94u); /* 024BDF2C: 80637D94 */
    r4 = sp + 0x00000054u; /* 024BDF30: 38810054 */
    r5 = 0u + 0x00000000u; /* 024BDF34: 38A00000 */
    g_st32(sp + 0x00000054u, r12); /* 024BDF38: 91810054 */
    ResMgr::instance()->loadCourseResPack(
        *reinterpret_cast<const sead::SafeString*>(reinterpret_cast<void*>(static_cast<uintptr_t>(r4))),
        reinterpret_cast<sead::Heap*>(static_cast<uintptr_t>(r5)));
    r3 = 0u + 0x00000000u; /* 024BDF40: 38600000 */
    decomp::call<u32>(0x0269A1B0u, r3, r4, r5, r6, r7, r8, r9, r10);
    r3 = 0u + 0x101E0000u; /* 024BDF48: 3C60101E */
    r3 = g_ld32(r3 + 0xFFFFB048u); /* 024BDF4C: 8063B048 */
    decomp::call<u32>(0x0269A244u, r3, r4, r5, r6, r7, r8, r9, r10);
l_024BDF54: ;
    r21 = 0u + 0x101E0000u; /* 024BDF54: 3EA0101E */
    r20 = 0u + 0x00000004u; /* 024BDF58: 3A800004 */
    r22 = 0u + 0x00000000u; /* 024BDF5C: 3AC00000 */
l_024BDF60: ;
    r3 = g_ld32(r21 + 0xFFFFB048u); /* 024BDF60: 8075B048 */
    r4 = r22; /* 024BDF64: 7EC4B378 */
    decomp::call<u32>(0x0269A2DCu, r3, r4, r5, r6, r7, r8, r9, r10); /* 024BDF68: 481DC375 */
    r6 = r3; cr0_rc(cr, xer_so, r6); /* 024BDF6C: 7C661B79 */
    if (cr[2]) { goto l_024BDFC4; } /* 024BDF70: 41820054 */
    r27 = g_ld32(r6 + 0x00000004u); /* 024BDF74: 83660004 */
    g_st32(sp + 0x0000000Cu, r24); /* 024BDF78: 9301000C */
    r3 = sp + 0x00000008u; /* 024BDF7C: 38610008 */
    g_st32(sp + 0x00000008u, r27); /* 024BDF80: 93610008 */
    decomp::call<u32>(0x024BD4F8u, r3, r4, r5, r6, r7, r8, r9, r10);
    r0 = r27 + 0x00000020u; /* 024BDF88: 381B0020 */
    g_st32(sp + 0x0000000Cu, r24); /* 024BDF8C: 9301000C */
    r3 = sp + 0x00000008u; /* 024BDF90: 38610008 */
    g_st32(sp + 0x00000008u, r0); /* 024BDF94: 90010008 */
    decomp::call<u32>(0x024BD4F8u, r3, r4, r5, r6, r7, r8, r9, r10);
    r4 = r27 + 0x00000040u; /* 024BDF9C: 389B0040 */
    g_st32(sp + 0x0000000Cu, r24); /* 024BDFA0: 9301000C */
    r3 = sp + 0x00000008u; /* 024BDFA4: 38610008 */
    g_st32(sp + 0x00000008u, r4); /* 024BDFA8: 90810008 */
    decomp::call<u32>(0x024BD4F8u, r3, r4, r5, r6, r7, r8, r9, r10);
    r0 = r27 + 0x00000060u; /* 024BDFB0: 381B0060 */
    g_st32(sp + 0x0000000Cu, r24); /* 024BDFB4: 9301000C */
    r3 = sp + 0x00000008u; /* 024BDFB8: 38610008 */
    g_st32(sp + 0x00000008u, r0); /* 024BDFBC: 90010008 */
    decomp::call<u32>(0x024BD4F8u, r3, r4, r5, r6, r7, r8, r9, r10);
l_024BDFC4: ;
    { uint64_t t = (uint64_t)r20 + 0xFFFFFFFFu; r20 = (uint32_t)t; xer_so = (uint8_t)(t >> 32); } cr0_rc(cr, xer_so, r20); /* 024BDFC4: 3694FFFF */
    r22 = r22 + 0x00000001u; /* 024BDFC8: 3AD60001 */
    if (!cr[2]) { goto l_024BDF60; } /* 024BDFCC: 4082FF94 */
    r12 = g_ld32(r26 + 0x0000000Cu); /* 024BDFD0: 819A000C */
    r0 = g_ld32(r12 + 0x0000002Cu); /* 024BDFD4: 800C002C */
    r3 = r26; /* 024BDFDC: 7F43D378 */
    cr_set_s(cr, xer_so, 0, (int32_t)r23, 1); /* 024BDFE4: 2C170001 */
    if (cr[2]) { goto l_024BDFF8; } /* 024BDFE8: 41820010 */
    r3 = g_ld32(r25 + 0xFFFF8040u); /* 024BDFEC: 80798040 */
    r4 = r23; /* 024BDFF0: 7EE4BB78 */
    decomp::call<u32>(0x02A0D584u, r3, r4, r5, r6, r7, r8, r9, r10);
l_024BDFF8: ;
    r27 = g_ld32(r28 + 0x00000000u); /* 024BDFF8: 837C0000 */
    r3 = r27; /* 024BDFFC: 7F63DB78 */
    decomp::call<u32>(0x024D29B8u, r3, r4, r5, r6, r7, r8, r9, r10);
    r4 = g_ld32(r27 + 0x00000018u); /* 024BE004: 809B0018 */
    r3 = r27; /* 024BE008: 7F63DB78 */
    decomp::call<u32>(0x024D299Cu, r3, r4, r5, r6, r7, r8, r9, r10); /* 024BE00C: 48014991 */
    r6 = g_ld32(r27 + 0x00000018u); /* 024BE010: 80DB0018 */
    r7 = r6 ^ 0x0002u; /* 024BE014: 68C70002 */
    r0 = r7 ? (uint32_t)__builtin_clz(r7) : 32; /* 024BE018: 7CE00034 */
    r4 = rotl32(r0, 27) & 0x07FFFFFFu; /* 024BE01C: 5404D97E */
    r3 = 0u + 0x101E0000u; /* 024BE020: 3C60101E */
    g_st8(r31 + 0x000000CAu, r4); /* 024BE024: 989F00CA */
    r10 = g_ld32(r28 + 0x00000000u); /* 024BE028: 815C0000 */
    r3 = g_ld32(r3 + 0x00007D58u); /* 024BE02C: 80637D58 */
    r4 = g_ld8(r10 + 0x00000010u); /* 024BE030: 888A0010 */
    r5 = g_ld8(r10 + 0x00000011u); /* 024BE034: 88AA0011 */
    r6 = rotl32(r0, 27) & 0x000000FFu; /* 024BE038: 5406DE3E */
    decomp::call<u32>(0x029C8508u, r3, r4, r5, r6, r7, r8, r9, r10);
    r3 = 0u + 0x101E0000u; /* 024BE040: 3C60101E */
    r3 = g_ld32(r3 + 0xFFFFB43Cu); /* 024BE044: 8063B43C */
    decomp::call<u32>(0x026CA03Cu, r3, r4, r5, r6, r7, r8, r9, r10);
    r9 = g_ld32(r31 + 0x00000280u); /* 024BE04C: 813F0280 */
    cr_set_s(cr, xer_so, 0, (int32_t)r9, 3); /* 024BE050: 2C090003 */
    if (!cr[2]) { goto l_024BE064; } /* 024BE054: 40820010 */
    r3 = r31; /* 024BE058: 7FE3FB78 */
    decomp::call<u32>(0x024BD7C8u, r3, r4, r5, r6, r7, r8, r9, r10);
    g_st32(r31 + 0x00000308u, r3); /* 024BE060: 907F0308 */
l_024BE064: ;
    decomp::call<u32>(0x0202ADC4u, r3, r4, r5, r6, r7, r8, r9, r10);
    r3 = 0u + 0x00000001u; /* 024BE068: 38600001 */
    r4 = 0u + 0x00000000u; /* 024BE06C: 38800000 */
    decomp::call<u32>(0x0200A738u, r3, r4, r5, r6, r7, r8, r9, r10); /* 024BE070: 4BB4C6C9 */
    r3 = r31 + 0x00000280u; /* 024BE074: 387F0280 */
    decomp::call<u32>(0x024C2924u, r3, r4, r5, r6, r7, r8, r9, r10); /* 024BE078: 480048AD */
    cr_set_s(cr, xer_so, 0, (int32_t)r3, 0); /* 024BE07C: 2C030000 */
    if (cr[2]) { goto l_024BE098; } /* 024BE080: 41820018 */
    r0 = g_ld32(r31 + 0x00000058u); /* 024BE084: 801F0058 */
    r12 = rotl32(r0, 2) & 0xFFFFFFFCu; /* 024BE088: 540C103A */
    r4 = r31 + r12; /* 024BE08C: 7C9F6214 */
    r3 = g_ld32(r4 + 0x00000044u); /* 024BE090: 80640044 */
    decomp::call<u32>(0x022A6048u, r3, r4, r5, r6, r7, r8, r9, r10);
l_024BE098: ;
    r3 = 0u + 0x101D0000u; /* 024BE098: 3C60101D */
    r3 = g_ld32(r3 + 0x0000160Cu); /* 024BE09C: 8063160C */
    decomp::call<u32>(0x024C29D4u, r3, r4, r5, r6, r7, r8, r9, r10); /* 024BE0A0: 48004935 */
    r6 = g_ld32(r31 + 0x00000280u); /* 024BE0A4: 80DF0280 */
    cr_set_s(cr, xer_so, 0, (int32_t)r6, 4); /* 024BE0A8: 2C060004 */
    if (!cr[2]) { goto l_024BE0C0; } /* 024BE0AC: 40820014 */
    r3 = 0u + 0x101D0000u; /* 024BE0B0: 3C60101D */
    r3 = g_ld32(r3 + 0x00001874u); /* 024BE0B4: 80631874 */
    r4 = g_ld8(r3 + 0x00001E7Eu); /* 024BE0B8: 88831E7E */
    decomp::call<u32>(0x024CE594u, r3, r4, r5, r6, r7, r8, r9, r10);
l_024BE0C0: ;
    r3 = 0u + 0x101D0000u; /* 024BE0C0: 3C60101D */
    r3 = g_ld32(r3 + 0x00001874u); /* 024BE0C4: 80631874 */
    decomp::call<u32>(0x024CE690u, r3, r4, r5, r6, r7, r8, r9, r10);
    cr_set_s(cr, xer_so, 0, (int32_t)r3, 0); /* 024BE0CC: 2C030000 */
    if (!cr[2]) { goto l_024BE1FC; } /* 024BE0D0: 4082012C */
    r7 = g_ld32(r28 + 0x00000000u); /* 024BE0D4: 80FC0000 */
    r3 = 0u + 0x101E0000u; /* 024BE0D8: 3C60101E */
    r3 = g_ld32(r3 + 0xFFFFB048u); /* 024BE0DC: 8063B048 */
    r4 = g_ld8(r7 + 0x00000012u); /* 024BE0E0: 88870012 */
    decomp::call<u32>(0x0269A2DCu, r3, r4, r5, r6, r7, r8, r9, r10); /* 024BE0E4: 481DC1F9 */
    r12 = g_ld32(r3 + 0x00000008u); /* 024BE0E8: 81830008 */
    r0 = g_ld16(r12 + 0x0000000Au); /* 024BE0EC: A00C000A */
    r11 = r3 + 0x00000008u; /* 024BE0F0: 39630008 */
    r4 = g_ld16(r12 + 0x00000014u); /* 024BE0F4: A08C0014 */
    cr_set_s(cr, xer_so, 0, (int32_t)r0, 0); /* 024BE0F8: 2C000000 */
    r7 = g_ld16(r12 + 0x00000016u); /* 024BE0FC: A0EC0016 */
    if (!cr[2]) { goto l_024BE108; } /* 024BE100: 40820008 */
    r0 = 0u + 0x000001F4u; /* 024BE104: 380001F4 */
l_024BE108: ;
    cr_set_s(cr, xer_so, 0, (int32_t)r4, 0); /* 024BE108: 2C040000 */
    if (!cr[2]) { goto l_024BE114; } /* 024BE10C: 40820008 */
    r4 = 0u + 0x0000012Cu; /* 024BE110: 3880012C */
l_024BE114: ;
    r10 = g_ld32(r29 + 0x00000000u); /* 024BE114: 815D0000 */
    cr_set_s(cr, xer_so, 0, (int32_t)r7, 0); /* 024BE118: 2C070000 */
    r12 = g_ld8(r10 + r30); /* 024BE11C: 7D8AF0AE */
    if (!cr[2]) { goto l_024BE128; } /* 024BE120: 40820008 */
    r7 = 0u + 0x000000C8u; /* 024BE124: 38E000C8 */
l_024BE128: ;
    r10 = g_ld32(r28 + 0x00000000u); /* 024BE128: 815C0000 */
    r6 = g_ld32(r11 + 0x00000000u); /* 024BE12C: 80CB0000 */
    r8 = g_ld8(r10 + 0x00000013u); /* 024BE130: 890A0013 */
    cr_set_s(cr, xer_so, 0, (int32_t)r12, 0); /* 024BE134: 2C0C0000 */
    r5 = g_ld8(r6 + 0x00000010u); /* 024BE138: 88A60010 */
    if (cr[2]) { goto l_024BE14C; } /* 024BE13C: 41820010 */
    r0 = 0u + 0x00000064u; /* 024BE140: 38000064 */
    r4 = r0; /* 024BE144: 7C040378 */
    r7 = r0; /* 024BE148: 7C070378 */
l_024BE14C: ;
    cr_set_u(cr, xer_so, 0, r8, r5); /* 024BE14C: 7C082840 */
    if (cr[2]) { goto l_024BE1EC; } /* 024BE150: 4182009C */
    r9 = g_ld32(r11 + 0x00000000u); /* 024BE154: 812B0000 */
    r6 = g_ld8(r9 + 0x00000013u); /* 024BE158: 88C90013 */
    cr_set_u(cr, xer_so, 0, r8, r6); /* 024BE15C: 7C083040 */
    if (cr[2]) { goto l_024BE1EC; } /* 024BE160: 4182008C */
    r8 = g_ld32(r3 + 0x00000098u); /* 024BE164: 81030098 */
    r30 = 0u + 0x00000000u; /* 024BE168: 3BC00000 */
    r5 = r3 + 0x00000098u; /* 024BE16C: 38A30098 */
    cr_set_u(cr, xer_so, 0, r30, r8); /* 024BE170: 7C1E4040 */
    r6 = g_ld32(r3 + 0x00000020u); /* 024BE174: 80C30020 */
    if (!cr[0]) { goto l_024BE1EC; } /* 024BE178: 40800074 */
l_024BE17C: ;
    r8 = g_ld16(r6 + 0x00000000u); /* 024BE17C: A1060000 */
    cr_set_s(cr, xer_so, 0, (int32_t)r8, 25); /* 024BE180: 2C080019 */
    if (!cr[2]) { goto l_024BE1D8; } /* 024BE184: 40820054 */
    r12 = g_ld32(r6 + 0x00000008u); /* 024BE188: 81860008 */
    r11 = g_ld8(r10 + 0x00000013u); /* 024BE18C: 896A0013 */
    r9 = rotl32(r12, 16) & 0x000000FFu; /* 024BE190: 5589863E */
    cr_set_u(cr, xer_so, 0, r9, r11); /* 024BE194: 7C095840 */
    if (!cr[2]) { goto l_024BE1D8; } /* 024BE198: 40820040 */
    r10 = r12 & 0x0000000Fu; /* 024BE19C: 558A073E */
    cr_set_u(cr, xer_so, 0, r10, 0x0001u); /* 024BE1A0: 280A0001 */
    if (cr[0]) { goto l_024BE1B4; } /* 024BE1A4: 41800010 */
    if (cr[2]) { goto l_024BE1C4; } /* 024BE1A8: 4182001C */
    r4 = r0; /* 024BE1AC: 7C040378 */
    goto l_024BE1F0; /* 024BE1B0: 48000040 */
l_024BE1B4: ;
    r3 = 0u + 0x101D0000u; /* 024BE1B4: 3C60101D */
    r3 = g_ld32(r3 + 0x000015F4u); /* 024BE1B8: 806315F4 */
    decomp::call<u32>(0x024C134Cu, r3, r4, r5, r6, r7, r8, r9, r10); /* 024BE1BC: 48003191 */
    goto l_024BE1FC; /* 024BE1C0: 4800003C */
l_024BE1C4: ;
    r3 = 0u + 0x101D0000u; /* 024BE1C4: 3C60101D */
    r3 = g_ld32(r3 + 0x000015F4u); /* 024BE1C8: 806315F4 */
    r4 = r7; /* 024BE1CC: 7CE43B78 */
    decomp::call<u32>(0x024C134Cu, r3, r4, r5, r6, r7, r8, r9, r10); /* 024BE1D0: 4800317D */
    goto l_024BE1FC; /* 024BE1D4: 48000028 */
l_024BE1D8: ;
    r8 = g_ld32(r5 + 0x00000000u); /* 024BE1D8: 81050000 */
    r30 = r30 + 0x00000001u; /* 024BE1DC: 3BDE0001 */
    cr_set_u(cr, xer_so, 0, r30, r8); /* 024BE1E0: 7C1E4040 */
    r6 = r6 + 0x00000018u; /* 024BE1E4: 38C60018 */
    if (cr[0]) { goto l_024BE17C; } /* 024BE1E8: 4180FF94 */
l_024BE1EC: ;
    r4 = r0; /* 024BE1EC: 7C040378 */
l_024BE1F0: ;
    r3 = 0u + 0x101D0000u; /* 024BE1F0: 3C60101D */
    r3 = g_ld32(r3 + 0x000015F4u); /* 024BE1F4: 806315F4 */
    decomp::call<u32>(0x024C134Cu, r3, r4, r5, r6, r7, r8, r9, r10); /* 024BE1F8: 48003155 */
l_024BE1FC: ;
    r3 = 0u + 0x101C0000u; /* 024BE1FC: 3C60101C */
    r3 = g_ld32(r3 + 0x000030C8u); /* 024BE200: 806330C8 */
    r4 = 0u + 0x00000000u; /* 024BE204: 38800000 */
    decomp::call<u32>(0x0200959Cu, r3, r4, r5, r6, r7, r8, r9, r10); /* 024BE208: 4BB4B395 */
    r3 = 0u + 0x101E0000u; /* 024BE20C: 3C60101E */
    r3 = g_ld32(r3 + 0x00006994u); /* 024BE210: 80636994 */
    r4 = r31 + 0x00000124u; /* 024BE214: 389F0124 */
    decomp::call<u32>(0x0291713Cu, r3, r4, r5, r6, r7, r8, r9, r10);
    r3 = 0u + 0x101E0000u; /* 024BE21C: 3C60101E */
    r3 = g_ld32(r3 + 0xFFFFC398u); /* 024BE220: 8063C398 */
    r4 = r31 + 0x00000124u; /* 024BE224: 389F0124 */
    decomp::call<u32>(0x02742F9Cu, r3, r4, r5, r6, r7, r8, r9, r10);
    r3 = 0u + 0x101E0000u; /* 024BE22C: 3C60101E */
    r3 = g_ld32(r3 + 0xFFFFB06Cu); /* 024BE230: 8063B06C */
    decomp::call<u32>(0x0269BC94u, r3, r4, r5, r6, r7, r8, r9, r10);
    r3 = 0u + 0x101E0000u; /* 024BE238: 3C60101E */
    r3 = g_ld32(r3 + 0xFFFFAFC0u); /* 024BE23C: 8063AFC0 */
    r4 = 0u + 0x00000000u; /* 024BE240: 38800000 */
    decomp::call<u32>(0x0268E888u, r3, r4, r5, r6, r7, r8, r9, r10);
    r3 = 0u + 0x101E0000u; /* 024BE248: 3C60101E */
    r3 = g_ld32(r3 + 0xFFFFAFE8u); /* 024BE24C: 8063AFE8 */
    r4 = 0u + 0x00000000u; /* 024BE250: 38800000 */
    decomp::call<u32>(0x0268F7F0u, r3, r4, r5, r6, r7, r8, r9, r10);
    r3 = 0u + 0x101D0000u; /* 024BE258: 3C60101D */
    r3 = g_ld32(r3 + 0x00002DB0u); /* 024BE25C: 80632DB0 */
    decomp::call<u32>(0x0250A840u, r3, r4, r5, r6, r7, r8, r9, r10);
    r3 = g_ld32(r31 + 0x000000CCu); /* 024BE264: 807F00CC */
    cr_set_s(cr, xer_so, 0, (int32_t)r3, 0); /* 024BE268: 2C030000 */
    if (cr[2]) { goto l_024BE280; } /* 024BE26C: 41820014 */
    r5 = g_ld32(r3 + 0x000014A0u); /* 024BE270: 80A314A0 */
    r0 = g_ld32(r5 + 0x0000000Cu); /* 024BE274: 8005000C */
    r3 = decomp::call<u32>(static_cast<uint32_t>(r0), r3, r4, r5, r6, r7, r8, r9, r10);
l_024BE280: ;
    r3 = g_ld32(r31 + 0x000000D0u); /* 024BE280: 807F00D0 */
    cr_set_s(cr, xer_so, 0, (int32_t)r3, 0); /* 024BE284: 2C030000 */
    if (cr[2]) { goto l_024BE290; } /* 024BE288: 41820008 */
    decomp::call<u32>(0x02657CA4u, r3, r4, r5, r6, r7, r8, r9, r10);
l_024BE290: ;
    r3 = 0u + 0x101D0000u; /* 024BE290: 3C60101D */
    r3 = g_ld32(r3 + 0x00007284u); /* 024BE294: 80637284 */
    cr_set_s(cr, xer_so, 0, (int32_t)r3, 0); /* 024BE298: 2C030000 */
    if (cr[2]) { goto l_024BE2A4; } /* 024BE29C: 41820008 */
    decomp::call<u32>(0x025CE934u, r3, r4, r5, r6, r7, r8, r9, r10);
l_024BE2A4: ;
    r3 = 0u + 0x101D0000u; /* 024BE2A4: 3C60101D */
    r3 = g_ld32(r3 + 0x000031F8u); /* 024BE2A8: 806331F8 */
    cr_set_s(cr, xer_so, 0, (int32_t)r3, 0); /* 024BE2AC: 2C030000 */
    if (cr[2]) { goto l_024BE2B8; } /* 024BE2B0: 41820008 */
    decomp::call<u32>(0x0252E6C4u, r3, r4, r5, r6, r7, r8, r9, r10);
l_024BE2B8: ;
    r3 = 0u + 0x101D0000u; /* 024BE2B8: 3C60101D */
    r3 = g_ld32(r3 + 0x00005224u); /* 024BE2BC: 80635224 */
    cr_set_s(cr, xer_so, 0, (int32_t)r3, 0); /* 024BE2C0: 2C030000 */
    if (cr[2]) { goto l_024BE2CC; } /* 024BE2C4: 41820008 */
    decomp::call<u32>(0x0258B084u, r3, r4, r5, r6, r7, r8, r9, r10);
l_024BE2CC: ;
    r3 = 0u + 0x101D0000u; /* 024BE2CC: 3C60101D */
    r3 = g_ld32(r3 + 0x00003728u); /* 024BE2D0: 80633728 */
    cr_set_s(cr, xer_so, 0, (int32_t)r3, 0); /* 024BE2D4: 2C030000 */
    if (cr[2]) { goto l_024BE2E0; } /* 024BE2D8: 41820008 */
    decomp::call<u32>(0x0253B5CCu, r3, r4, r5, r6, r7, r8, r9, r10);
l_024BE2E0: ;
    r3 = g_ld32(r31 + 0x00000120u); /* 024BE2E0: 807F0120 */
    cr_set_s(cr, xer_so, 0, (int32_t)r3, 0); /* 024BE2E4: 2C030000 */
    if (cr[2]) { goto l_024BE2F0; } /* 024BE2E8: 41820008 */
    decomp::call<u32>(0x02532D14u, r3, r4, r5, r6, r7, r8, r9, r10); /* 024BE2EC: 48074A29 */
l_024BE2F0: ;
    r3 = g_ld32(r31 + 0x000000D4u); /* 024BE2F0: 807F00D4 */
    cr_set_s(cr, xer_so, 0, (int32_t)r3, 0); /* 024BE2F4: 2C030000 */
    if (cr[2]) { goto l_024BE300; } /* 024BE2F8: 41820008 */
    decomp::call<u32>(0x02666DA8u, r3, r4, r5, r6, r7, r8, r9, r10);
l_024BE300: ;
    r3 = g_ld32(r31 + 0x000000D8u); /* 024BE300: 807F00D8 */
    cr_set_s(cr, xer_so, 0, (int32_t)r3, 0); /* 024BE304: 2C030000 */
    if (cr[2]) { goto l_024BE310; } /* 024BE308: 41820008 */
    decomp::call<u32>(0x0258C1F0u, r3, r4, r5, r6, r7, r8, r9, r10);
l_024BE310: ;
    r3 = g_ld32(r31 + 0x000000E4u); /* 024BE310: 807F00E4 */
    cr_set_s(cr, xer_so, 0, (int32_t)r3, 0); /* 024BE314: 2C030000 */
    if (cr[2]) { goto l_024BE320; } /* 024BE318: 41820008 */
    decomp::call<u32>(0x02650F7Cu, r3, r4, r5, r6, r7, r8, r9, r10);
l_024BE320: ;
    r3 = g_ld32(r31 + 0x000000E8u); /* 024BE320: 807F00E8 */
    cr_set_s(cr, xer_so, 0, (int32_t)r3, 0); /* 024BE324: 2C030000 */
    if (cr[2]) { goto l_024BE330; } /* 024BE328: 41820008 */
    decomp::call<u32>(0x02650344u, r3, r4, r5, r6, r7, r8, r9, r10);
l_024BE330: ;
    r3 = g_ld32(r31 + 0x000000ECu); /* 024BE330: 807F00EC */
    cr_set_s(cr, xer_so, 0, (int32_t)r3, 0); /* 024BE334: 2C030000 */
    if (cr[2]) { goto l_024BE340; } /* 024BE338: 41820008 */
    decomp::call<u32>(0x0264E25Cu, r3, r4, r5, r6, r7, r8, r9, r10);
l_024BE340: ;
    r3 = g_ld32(r31 + 0x000000DCu); /* 024BE340: 807F00DC */
    cr_set_s(cr, xer_so, 0, (int32_t)r3, 0); /* 024BE344: 2C030000 */
    if (cr[2]) { goto l_024BE350; } /* 024BE348: 41820008 */
    decomp::call<u32>(0x02537290u, r3, r4, r5, r6, r7, r8, r9, r10);
l_024BE350: ;
    r3 = g_ld32(r31 + 0x000000E0u); /* 024BE350: 807F00E0 */
    cr_set_s(cr, xer_so, 0, (int32_t)r3, 0); /* 024BE354: 2C030000 */
    if (cr[2]) { goto l_024BE360; } /* 024BE358: 41820008 */
    decomp::call<u32>(0x025396C4u, r3, r4, r5, r6, r7, r8, r9, r10);
l_024BE360: ;
    r4 = g_ld32(r31 + 0x000000F4u); /* 024BE360: 809F00F4 */
    cr_set_s(cr, xer_so, 0, (int32_t)r4, 0); /* 024BE364: 2C040000 */
    if (cr[2]) { goto l_024BE384; } /* 024BE368: 4182001C */
    r3 = 0u + 0x101D0000u; /* 024BE36C: 3C60101D */
    r3 = g_ld32(r3 + 0x00002C60u); /* 024BE370: 80632C60 */
    r4 = 0u + 0x00000000u; /* 024BE374: 38800000 */
    decomp::call<u32>(0x024E4318u, r3, r4, r5, r6, r7, r8, r9, r10); /* 024BE378: 48025FA1 */
    r3 = g_ld32(r31 + 0x000000F4u); /* 024BE37C: 807F00F4 */
    decomp::call<u32>(0x02551B04u, r3, r4, r5, r6, r7, r8, r9, r10);
l_024BE384: ;
    r3 = g_ld32(r31 + 0x000000F8u); /* 024BE384: 807F00F8 */
    cr_set_s(cr, xer_so, 0, (int32_t)r3, 0); /* 024BE388: 2C030000 */
    if (cr[2]) { goto l_024BE394; } /* 024BE38C: 41820008 */
    decomp::call<u32>(0x025F4B24u, r3, r4, r5, r6, r7, r8, r9, r10);
l_024BE394: ;
    r3 = g_ld32(r31 + 0x000000FCu); /* 024BE394: 807F00FC */
    cr_set_s(cr, xer_so, 0, (int32_t)r3, 0); /* 024BE398: 2C030000 */
    if (cr[2]) { goto l_024BE3A4; } /* 024BE39C: 41820008 */
    decomp::call<u32>(0x025BE710u, r3, r4, r5, r6, r7, r8, r9, r10);
l_024BE3A4: ;
    r3 = g_ld32(r31 + 0x00000100u); /* 024BE3A4: 807F0100 */
    cr_set_s(cr, xer_so, 0, (int32_t)r3, 0); /* 024BE3A8: 2C030000 */
    if (cr[2]) { goto l_024BE3B4; } /* 024BE3AC: 41820008 */
    decomp::call<u32>(0x02646F58u, r3, r4, r5, r6, r7, r8, r9, r10);
l_024BE3B4: ;
    r3 = g_ld32(r31 + 0x0000010Cu); /* 024BE3B4: 807F010C */
    cr_set_s(cr, xer_so, 0, (int32_t)r3, 0); /* 024BE3B8: 2C030000 */
    if (cr[2]) { goto l_024BE3CC; } /* 024BE3BC: 41820010 */
    decomp::call<u32>(0x02627FF4u, r3, r4, r5, r6, r7, r8, r9, r10);
    r3 = g_ld32(r31 + 0x0000010Cu); /* 024BE3C4: 807F010C */
    decomp::call<u32>(0x026287BCu, r3, r4, r5, r6, r7, r8, r9, r10);
l_024BE3CC: ;
    r3 = g_ld32(r31 + 0x00000104u); /* 024BE3CC: 807F0104 */
    cr_set_s(cr, xer_so, 0, (int32_t)r3, 0); /* 024BE3D0: 2C030000 */
    if (cr[2]) { goto l_024BE3DC; } /* 024BE3D4: 41820008 */
    decomp::call<u32>(0x02614CD0u, r3, r4, r5, r6, r7, r8, r9, r10);
l_024BE3DC: ;
    r3 = g_ld32(r31 + 0x00000108u); /* 024BE3DC: 807F0108 */
    cr_set_s(cr, xer_so, 0, (int32_t)r3, 0); /* 024BE3E0: 2C030000 */
    if (cr[2]) { goto l_024BE3EC; } /* 024BE3E4: 41820008 */
    decomp::call<u32>(0x02534138u, r3, r4, r5, r6, r7, r8, r9, r10);
l_024BE3EC: ;
    r3 = g_ld32(r31 + 0x00000110u); /* 024BE3EC: 807F0110 */
    cr_set_s(cr, xer_so, 0, (int32_t)r3, 0); /* 024BE3F0: 2C030000 */
    if (cr[2]) { goto l_024BE3FC; } /* 024BE3F4: 41820008 */
    decomp::call<u32>(0x02667C9Cu, r3, r4, r5, r6, r7, r8, r9, r10);
l_024BE3FC: ;
    r3 = g_ld32(r31 + 0x00000114u); /* 024BE3FC: 807F0114 */
    cr_set_s(cr, xer_so, 0, (int32_t)r3, 0); /* 024BE400: 2C030000 */
    if (cr[2]) { goto l_024BE40C; } /* 024BE404: 41820008 */
    decomp::call<u32>(0x026533B0u, r3, r4, r5, r6, r7, r8, r9, r10);
l_024BE40C: ;
    r3 = g_ld32(r31 + 0x00000118u); /* 024BE40C: 807F0118 */
    cr_set_s(cr, xer_so, 0, (int32_t)r3, 0); /* 024BE410: 2C030000 */
    if (cr[2]) { goto l_024BE41C; } /* 024BE414: 41820008 */
    decomp::call<u32>(0x02657278u, r3, r4, r5, r6, r7, r8, r9, r10);
l_024BE41C: ;
    r3 = g_ld32(r31 + 0x0000011Cu); /* 024BE41C: 807F011C */
    cr_set_s(cr, xer_so, 0, (int32_t)r3, 0); /* 024BE420: 2C030000 */
    if (cr[2]) { goto l_024BE42C; } /* 024BE424: 41820008 */
    decomp::call<u32>(0x025846D4u, r3, r4, r5, r6, r7, r8, r9, r10);
l_024BE42C: ;
    r3 = g_ld32(r31 + 0x000000F0u); /* 024BE42C: 807F00F0 */
    cr_set_s(cr, xer_so, 0, (int32_t)r3, 0); /* 024BE430: 2C030000 */
    if (cr[2]) { goto l_024BE43C; } /* 024BE434: 41820008 */
    decomp::call<u32>(0x025F281Cu, r3, r4, r5, r6, r7, r8, r9, r10);
l_024BE43C: ;
    r3 = 0u + 0x101D0000u; /* 024BE43C: 3C60101D */
    r3 = g_ld32(r3 + 0x00001860u); /* 024BE440: 80631860 */
    decomp::call<u32>(0x024CC8E8u, r3, r4, r5, r6, r7, r8, r9, r10);
    r3 = 0u + 0x101D0000u; /* 024BE448: 3C60101D */
    r3 = g_ld32(r3 + 0x000015E8u); /* 024BE44C: 806315E8 */
    decomp::call<u32>(0x024BC4C4u, r3, r4, r5, r6, r7, r8, r9, r10); /* 024BE450: 4BFFE075 */
    r3 = 0u + 0x101D0000u; /* 024BE454: 3C60101D */
    r3 = g_ld32(r3 + 0x000017A8u); /* 024BE458: 806317A8 */
    decomp::call<u32>(0x024C63E0u, r3, r4, r5, r6, r7, r8, r9, r10); /* 024BE45C: 48007F85 */
    r3 = 0u + 0x101E0000u; /* 024BE460: 3C60101E */
    r3 = g_ld32(r3 + 0xFFFF830Cu); /* 024BE464: 8063830C */
    cr_set_s(cr, xer_so, 0, (int32_t)r3, 0); /* 024BE468: 2C030000 */
    if (cr[2]) { goto l_024BE474; } /* 024BE46C: 41820008 */
    decomp::call<u32>(0x025FBCF0u, r3, r4, r5, r6, r7, r8, r9, r10);
l_024BE474: ;
    r3 = 0u + 0x101D0000u; /* 024BE474: 3C60101D */
    r3 = g_ld32(r3 + 0x00007FE0u); /* 024BE478: 80637FE0 */
    decomp::call<u32>(0x025F2F50u, r3, r4, r5, r6, r7, r8, r9, r10);
    r3 = 0u + 0x101D0000u; /* 024BE480: 3C60101D */
    r3 = g_ld32(r3 + 0x0000157Cu); /* 024BE484: 8063157C */
    decomp::call<u32>(0x024B3544u, r3, r4, r5, r6, r7, r8, r9, r10);
    r3 = 0u + 0x101D0000u; /* 024BE48C: 3C60101D */
    r3 = g_ld32(r3 + 0x00004264u); /* 024BE490: 80634264 */
    cr_set_s(cr, xer_so, 0, (int32_t)r3, 0); /* 024BE494: 2C030000 */
    if (cr[2]) { goto l_024BE4A0; } /* 024BE498: 41820008 */
    decomp::call<u32>(0x0255B524u, r3, r4, r5, r6, r7, r8, r9, r10);
l_024BE4A0: ;
    r3 = 0u + 0x101E0000u; /* 024BE4A0: 3C60101E */
    r3 = g_ld32(r3 + 0xFFFF9AB0u); /* 024BE4A4: 80639AB0 */
    decomp::call<u32>(0x026444A8u, r3, r4, r5, r6, r7, r8, r9, r10);
    r3 = 0u + 0x101E0000u; /* 024BE4AC: 3C60101E */
    r3 = g_ld32(r3 + 0xFFFFA700u); /* 024BE4B0: 8063A700 */
    cr_set_s(cr, xer_so, 0, (int32_t)r3, 0); /* 024BE4B4: 2C030000 */
    if (cr[2]) { goto l_024BE4C0; } /* 024BE4B8: 41820008 */
    decomp::call<u32>(0x026661D8u, r3, r4, r5, r6, r7, r8, r9, r10);
l_024BE4C0: ;
    r3 = 0u + 0x00000000u; /* 024BE4C0: 38600000 */
    decomp::call<void>(0x02422BA0u); /* 024BE4C4: 4BF646DD */
    r3 = 0u + 0x101D0000u; /* 024BE4C8: 3C60101D */
    r3 = g_ld32(r3 + 0x00000264u); /* 024BE4CC: 80630264 */
    decomp::call<u32>(0x024230A8u, r3, r4, r5, r6, r7, r8, r9, r10);
    r3 = 0u + 0x101E0000u; /* 024BE4D4: 3C60101E */
    r3 = g_ld32(r3 + 0x00007B28u); /* 024BE4D8: 80637B28 */
    r4 = r31; /* 024BE4DC: 7FE4FB78 */
    decomp::call<u32>(0x02994044u, r3, r4, r5, r6, r7, r8, r9, r10);
    decomp::call<u32>(0x0202AEDCu, r3, r4, r5, r6, r7, r8, r9, r10);
    { uint32_t ea = sp + 0x00000060u; r20 = g_ld32(ea + 0); r21 = g_ld32(ea + 4); r22 = g_ld32(ea + 8); r23 = g_ld32(ea + 12); r24 = g_ld32(ea + 16); r25 = g_ld32(ea + 20); r26 = g_ld32(ea + 24); r27 = g_ld32(ea + 28); r28 = g_ld32(ea + 32); r29 = g_ld32(ea + 36); r30 = g_ld32(ea + 40); r31 = g_ld32(ea + 44); } /* 024BE4E8: BA810060 */
    r0 = g_ld32(sp + 0x00000094u); /* 024BE4EC: 80010094 */
    /* mtlr */ /* 024BE4F0: 7C0803A6 */
    sp = sp + 0x00000090u; /* 024BE4F4: 38210090 */
    return; /* 024BE4F8: 4E800020 */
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
