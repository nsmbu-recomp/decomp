#include <scene/Scene.h>

#include <cstdint>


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

inline float g_ldf32(uint32_t ea) { return static_cast<float>(decomp::bef32(ea)); }
inline void g_stf32(uint32_t ea, float v) { decomp::bef32(ea) = v; }

inline uint32_t rotl32(uint32_t v, int n)
{
    n &= 31;
    return (v << n) | (v >> (32 - n));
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

inline void cr_set_f(uint8_t* cr, uint8_t xer_so, int f, double a, double b)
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


// Address: 0x02029B9C
void sub_02029B9C(const sead::TaskClassID* next_scene, u32 snd_param_unused)
{
    uint32_t r0 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0;
    uint32_t r11 = 0, r12 = 0, r22 = 0, r23 = 0, r24 = 0, r25 = 0, r26 = 0, r27 = 0;
    uint32_t r28 = 0, r29 = 0, r30 = 0, r31 = 0;
    uint32_t sp = decomp::guest_gpr(1);
    uint32_t ctr = 0;
    uint8_t cr[32]{};
    uint8_t xer_so = 0;
    double f0 = 0.0;
    double f13 = 0.0;

    for (int gpr_idx = 0; gpr_idx < 32; ++gpr_idx)
    {
        uint32_t const v = decomp::guest_gpr(gpr_idx);
        switch (gpr_idx)
        {
        case 0: r0 = v; break;
        case 3: r3 = v; break;
        case 4: r4 = v; break;
        case 5: r5 = v; break;
        case 6: r6 = v; break;
        case 7: r7 = v; break;
        case 8: r8 = v; break;
        case 9: r9 = v; break;
        case 10: r10 = v; break;
        case 11: r11 = v; break;
        case 12: r12 = v; break;
        case 22: r22 = v; break;
        case 23: r23 = v; break;
        case 24: r24 = v; break;
        case 25: r25 = v; break;
        case 26: r26 = v; break;
        case 27: r27 = v; break;
        case 28: r28 = v; break;
        case 29: r29 = v; break;
        case 30: r30 = v; break;
        case 31: r31 = v; break;
        default: break;
        }
    }
    sp = decomp::guest_gpr(1);


    { uint32_t ea = sp + 0xFFFFFE90u; g_st32(ea, sp); sp = ea; } /* 02029B9C: 9421FE90 */
    { uint32_t ea = sp + 0x00000158u; g_st32(ea + 0, r26); g_st32(ea + 4, r27); g_st32(ea + 8, r28); g_st32(ea + 12, r29); g_st32(ea + 16, r30); g_st32(ea + 20, r31); } /* 02029BA0: BF410158 */
    /* mflr */ /* 02029BA4: 7C0802A6 */
    g_st32(sp + 0x00000174u, r0); /* 02029BA8: 90010174 */
    r31 = r3; /* 02029BAC: 7C7F1B78 */
    r0 = g_ld32(r31 + 0x00000000u); /* 02029BB0: 801F0000 */
    cr_set_s(cr, xer_so, 0, (int32_t)r0, 0); /* 02029BB4: 2C000000 */
    if (cr[2]) { goto l_0202AD80; } /* 02029BB8: 418211C8 */
    r30 = 0u + 0x101C0000u; /* 02029BBC: 3FC0101C */
    { uint32_t ea = r30 + 0x000063E0u; r5 = g_ld32(ea); r30 = ea; } /* 02029BC0: 84BE63E0 */
    cr_set_s(cr, xer_so, 0, (int32_t)r5, 0); /* 02029BC4: 2C050000 */
    if (cr[2]) { goto l_0202AD80; } /* 02029BC8: 418211B8 */
    r6 = 0u + 0x02030000u; /* 02029BCC: 3CC00203 */
    r29 = 0u + 0x10000000u; /* 02029BD0: 3FA01000 */
    r28 = 0u + 0x00040000u; /* 02029BD4: 3F800004 */
    r6 = r6 + 0xFFFFB4C8u; /* 02029BD8: 38C6B4C8 */
    r29 = r29 + 0x00004EE4u; /* 02029BDC: 3BBD4EE4 */
    cr_set_s(cr, xer_so, 0, (int32_t)r0, 2); /* 02029BE0: 2C000002 */
    r28 = r28 + 0x00000001u; /* 02029BE4: 3B9C0001 */
    g_st32(sp + 0x000000ECu, r6); /* 02029BE8: 90C100EC */
    if (!cr[2]) { goto l_02029CFC; } /* 02029BEC: 40820110 */
    cr_set_u(cr, xer_so, 0, r0, 0x0001u); /* 02029BF0: 28000001 */
    if (cr[0]) { goto l_02029CFC; } /* 02029BF4: 41800108 */
    if (cr[2]) { goto l_02029C20; } /* 02029BF8: 41820028 */
    cr_set_u(cr, xer_so, 0, r0, 0x0003u); /* 02029BFC: 28000003 */
    if (cr[0]) { goto l_02029C3C; } /* 02029C00: 4180003C */
    if (cr[2]) { goto l_02029C5C; } /* 02029C04: 41820058 */
    r11 = 0u + 0x02030000u; /* 02029C08: 3D600203 */
    r11 = r11 + 0xFFFF92B8u; /* 02029C0C: 396B92B8 */
    cr_set_s(cr, xer_so, 0, (int32_t)r0, 2); /* 02029C10: 2C000002 */
    g_st32(sp + 0x000000F4u, r11); /* 02029C14: 916100F4 */
    if (!cr[2]) { goto l_02029E8C; } /* 02029C18: 40820274 */
    goto l_02029D10; /* 02029C1C: 480000F4 */
l_02029C20: ;
    r7 = g_ld32(r31 + 0x00000004u); /* 02029C20: 80FF0004 */
    r8 = g_ld32(sp + 0x000000ECu); /* 02029C24: 810100EC */
    r9 = r7 ^ r8; /* 02029C28: 7CE94278 */
    r10 = r9 ? (uint32_t)__builtin_clz(r9) : 32; /* 02029C2C: 7D2A0034 */
    r11 = rotl32(r10, 27) & 0x07FFFFFFu; cr0_rc(cr, xer_so, r11); /* 02029C30: 554BD97F */
    if (!cr[2]) { goto l_02029E24; } /* 02029C34: 408201F0 */
    goto l_02029CF8; /* 02029C38: 480000C0 */
l_02029C3C: ;
    r12 = 0u + 0x02030000u; /* 02029C3C: 3D800203 */
    r11 = g_ld32(r31 + 0x00000004u); /* 02029C40: 817F0004 */
    r12 = r12 + 0xFFFFB4C8u; /* 02029C44: 398CB4C8 */
    r0 = r11 ^ r12; /* 02029C48: 7D606278 */
    r4 = r0 ? (uint32_t)__builtin_clz(r0) : 32; /* 02029C4C: 7C040034 */
    r11 = rotl32(r4, 27) & 0x07FFFFFFu; cr0_rc(cr, xer_so, r11); /* 02029C50: 548BD97F */
    if (!cr[2]) { goto l_02029E24; } /* 02029C54: 408201D0 */
    goto l_02029CF8; /* 02029C58: 480000A0 */
l_02029C5C: ;
    r12 = g_ld32(r31 + 0x00000004u); /* 02029C5C: 819F0004 */
    g_st32(sp + 0x0000007Cu, r29); /* 02029C60: 93A1007C */
    g_st32(sp + 0x00000008u, r12); /* 02029C64: 91810008 */
    r4 = g_ld32(sp + 0x000000ECu); /* 02029C68: 808100EC */
    g_st32(sp + 0x0000000Cu, r29); /* 02029C6C: 93A1000C */
    r3 = sp + 0x00000008u; /* 02029C70: 38610008 */
    g_st32(sp + 0x00000078u, r4); /* 02029C74: 90810078 */
    r3 = decomp::call<u32>(0x0202B314u, r3, r4, r5, r6, r7, r8, r9, r10); /* 02029C78: 4800169D */
    r5 = g_ld32(sp + 0x0000000Cu); /* 02029C7C: 80A1000C */
    r6 = g_ld32(r5 + 0x00000014u); /* 02029C80: 80C50014 */
    ctr = r6; /* 02029C84: 7CC903A6 */
    r3 = sp + 0x00000008u; /* 02029C88: 38610008 */
    decomp::call<void>(ctr, reinterpret_cast<void*>(static_cast<uintptr_t>(r3))); r3 = decomp::guest_gpr(3); /* 02029C8C: 4E800421 */
    r7 = g_ld32(sp + 0x0000007Cu); /* 02029C90: 80E1007C */
    r8 = g_ld32(r7 + 0x00000014u); /* 02029C94: 81070014 */
    ctr = r8; /* 02029C98: 7D0903A6 */
    r27 = g_ld32(sp + 0x00000008u); /* 02029C9C: 83610008 */
    r3 = sp + 0x00000078u; /* 02029CA0: 38610078 */
    decomp::call<void>(ctr, reinterpret_cast<void*>(static_cast<uintptr_t>(r3))); r3 = decomp::guest_gpr(3); /* 02029CA4: 4E800421 */
    r9 = g_ld32(sp + 0x00000078u); /* 02029CA8: 81210078 */
    cr_set_u(cr, xer_so, 0, r27, r9); /* 02029CAC: 7C1B4840 */
    if (!cr[2]) { goto l_02029CBC; } /* 02029CB0: 4082000C */
l_02029CB4: ;
    r11 = 0u + 0x00000001u; /* 02029CB4: 39600001 */
    goto l_02029CF0; /* 02029CB8: 48000038 */
l_02029CBC: ;
    r8 = g_ld32(sp + 0x00000078u); /* 02029CBC: 81010078 */
    ctr = r28; /* 02029CC0: 7F8903A6 */
    r7 = g_ld32(sp + 0x00000008u); /* 02029CC4: 80E10008 */
    r8 = r8 + 0xFFFFFFFFu; /* 02029CC8: 3908FFFF */
l_02029CCC: ;
    r9 = g_ld8(r7 + 0x00000000u); /* 02029CCC: 89270000 */
    { uint32_t ea = r8 + 0x00000001u; r10 = g_ld8(ea); r8 = ea; } /* 02029CD0: 8D480001 */
    cr_set_u(cr, xer_so, 0, r9, r10); /* 02029CD4: 7C095040 */
    if (!cr[2]) { goto l_02029CEC; } /* 02029CD8: 40820014 */
    cr_set_s(cr, xer_so, 0, (int32_t)r9, 0); /* 02029CDC: 2C090000 */
    if (cr[2]) { goto l_02029CB4; } /* 02029CE0: 4182FFD4 */
    r7 = r7 + 0x00000001u; /* 02029CE4: 38E70001 */
    ctr--; if (ctr != 0) { goto l_02029CCC; } /* 02029CE8: 4200FFE4 */
l_02029CEC: ;
    r11 = 0u + 0x00000000u; /* 02029CEC: 39600000 */
l_02029CF0: ;
    cr_set_s(cr, xer_so, 0, (int32_t)r11, 0); /* 02029CF0: 2C0B0000 */
    if (!cr[2]) { goto l_02029E24; } /* 02029CF4: 40820130 */
l_02029CF8: ;
    r0 = g_ld32(r31 + 0x00000000u); /* 02029CF8: 801F0000 */
l_02029CFC: ;
    r11 = 0u + 0x02030000u; /* 02029CFC: 3D600203 */
    r11 = r11 + 0xFFFF92B8u; /* 02029D00: 396B92B8 */
    cr_set_s(cr, xer_so, 0, (int32_t)r0, 2); /* 02029D04: 2C000002 */
    g_st32(sp + 0x000000F4u, r11); /* 02029D08: 916100F4 */
    if (!cr[2]) { goto l_02029E8C; } /* 02029D0C: 40820180 */
l_02029D10: ;
    cr_set_u(cr, xer_so, 0, r0, 0x0001u); /* 02029D10: 28000001 */
    if (cr[0]) { goto l_02029E8C; } /* 02029D14: 41800178 */
    if (cr[2]) { goto l_02029D38; } /* 02029D18: 41820020 */
    cr_set_u(cr, xer_so, 0, r0, 0x0003u); /* 02029D1C: 28000003 */
    if (cr[0]) { goto l_02029D54; } /* 02029D20: 41800034 */
    if (cr[2]) { goto l_02029D74; } /* 02029D24: 41820050 */
    r7 = 0u + 0x02030000u; /* 02029D28: 3CE00203 */
    r7 = r7 + 0xFFFF930Cu; /* 02029D2C: 38E7930C */
    g_st32(sp + 0x000000FCu, r7); /* 02029D30: 90E100FC */
    goto l_02029E98; /* 02029D34: 48000164 */
l_02029D38: ;
    r12 = g_ld32(r31 + 0x00000004u); /* 02029D38: 819F0004 */
    r0 = g_ld32(sp + 0x000000F4u); /* 02029D3C: 800100F4 */
    r4 = r12 ^ r0; /* 02029D40: 7D840278 */
    r5 = r4 ? (uint32_t)__builtin_clz(r4) : 32; /* 02029D44: 7C850034 */
    r0 = rotl32(r5, 27) & 0x07FFFFFFu; cr0_rc(cr, xer_so, r0); /* 02029D48: 54A0D97F */
    if (!cr[2]) { goto l_02029E24; } /* 02029D4C: 408200D8 */
    goto l_02029E10; /* 02029D50: 480000C0 */
l_02029D54: ;
    r7 = 0u + 0x02030000u; /* 02029D54: 3CE00203 */
    r6 = g_ld32(r31 + 0x00000004u); /* 02029D58: 80DF0004 */
    r7 = r7 + 0xFFFF92B8u; /* 02029D5C: 38E792B8 */
    r8 = r6 ^ r7; /* 02029D60: 7CC83A78 */
    r9 = r8 ? (uint32_t)__builtin_clz(r8) : 32; /* 02029D64: 7D090034 */
    r0 = rotl32(r9, 27) & 0x07FFFFFFu; cr0_rc(cr, xer_so, r0); /* 02029D68: 5520D97F */
    if (!cr[2]) { goto l_02029E24; } /* 02029D6C: 408200B8 */
    goto l_02029E10; /* 02029D70: 480000A0 */
l_02029D74: ;
    r8 = g_ld32(r31 + 0x00000004u); /* 02029D74: 811F0004 */
    g_st32(sp + 0x00000084u, r29); /* 02029D78: 93A10084 */
    g_st32(sp + 0x00000010u, r8); /* 02029D7C: 91010010 */
    r11 = g_ld32(sp + 0x000000F4u); /* 02029D80: 816100F4 */
    g_st32(sp + 0x00000014u, r29); /* 02029D84: 93A10014 */
    r3 = sp + 0x00000010u; /* 02029D88: 38610010 */
    g_st32(sp + 0x00000080u, r11); /* 02029D8C: 91610080 */
    r3 = decomp::call<u32>(0x0202B314u, r3, r4, r5, r6, r7, r8, r9, r10); /* 02029D90: 48001585 */
    r10 = g_ld32(sp + 0x00000014u); /* 02029D94: 81410014 */
    r0 = g_ld32(r10 + 0x00000014u); /* 02029D98: 800A0014 */
    ctr = r0; /* 02029D9C: 7C0903A6 */
    r3 = sp + 0x00000010u; /* 02029DA0: 38610010 */
    decomp::call<void>(ctr, reinterpret_cast<void*>(static_cast<uintptr_t>(r3))); r3 = decomp::guest_gpr(3); /* 02029DA4: 4E800421 */
    r12 = g_ld32(sp + 0x00000084u); /* 02029DA8: 81810084 */
    r4 = g_ld32(r12 + 0x00000014u); /* 02029DAC: 808C0014 */
    ctr = r4; /* 02029DB0: 7C8903A6 */
    r27 = g_ld32(sp + 0x00000010u); /* 02029DB4: 83610010 */
    r3 = sp + 0x00000080u; /* 02029DB8: 38610080 */
    decomp::call<void>(ctr, reinterpret_cast<void*>(static_cast<uintptr_t>(r3))); r3 = decomp::guest_gpr(3); /* 02029DBC: 4E800421 */
    r5 = g_ld32(sp + 0x00000080u); /* 02029DC0: 80A10080 */
    cr_set_u(cr, xer_so, 0, r27, r5); /* 02029DC4: 7C1B2840 */
    if (!cr[2]) { goto l_02029DD4; } /* 02029DC8: 4082000C */
l_02029DCC: ;
    r0 = 0u + 0x00000001u; /* 02029DCC: 38000001 */
    goto l_02029E08; /* 02029DD0: 48000038 */
l_02029DD4: ;
    r5 = g_ld32(sp + 0x00000080u); /* 02029DD4: 80A10080 */
    ctr = r28; /* 02029DD8: 7F8903A6 */
    r4 = g_ld32(sp + 0x00000010u); /* 02029DDC: 80810010 */
    r5 = r5 + 0xFFFFFFFFu; /* 02029DE0: 38A5FFFF */
l_02029DE4: ;
    r0 = g_ld8(r4 + 0x00000000u); /* 02029DE4: 88040000 */
    { uint32_t ea = r5 + 0x00000001u; r6 = g_ld8(ea); r5 = ea; } /* 02029DE8: 8CC50001 */
    cr_set_u(cr, xer_so, 0, r0, r6); /* 02029DEC: 7C003040 */
    if (!cr[2]) { goto l_02029E04; } /* 02029DF0: 40820014 */
    cr_set_s(cr, xer_so, 0, (int32_t)r0, 0); /* 02029DF4: 2C000000 */
    if (cr[2]) { goto l_02029DCC; } /* 02029DF8: 4182FFD4 */
    r4 = r4 + 0x00000001u; /* 02029DFC: 38840001 */
    ctr--; if (ctr != 0) { goto l_02029DE4; } /* 02029E00: 4200FFE4 */
l_02029E04: ;
    r0 = 0u + 0x00000000u; /* 02029E04: 38000000 */
l_02029E08: ;
    cr_set_s(cr, xer_so, 0, (int32_t)r0, 0); /* 02029E08: 2C000000 */
    if (!cr[2]) { goto l_02029E24; } /* 02029E0C: 40820018 */
l_02029E10: ;
    r7 = 0u + 0x02030000u; /* 02029E10: 3CE00203 */
    r0 = g_ld32(r31 + 0x00000000u); /* 02029E14: 801F0000 */
    r7 = r7 + 0xFFFF930Cu; /* 02029E18: 38E7930C */
    g_st32(sp + 0x000000FCu, r7); /* 02029E1C: 90E100FC */
    goto l_02029E98; /* 02029E20: 48000078 */
l_02029E24: ;
    r12 = 0u + 0x101D0000u; /* 02029E24: 3D80101D */
    r12 = g_ld32(r12 + 0x000018ECu); /* 02029E28: 818C18EC */
    r29 = g_ld8(r12 + 0x0000001Du); /* 02029E2C: 8BAC001D */
    r3 = r29; /* 02029E30: 7FA3EB78 */
    r3 = decomp::call<u32>(0x024D3918u, r3, r4, r5, r6, r7, r8, r9, r10); /* 02029E34: 484A9AE5 */
    cr_set_s(cr, xer_so, 0, (int32_t)r3, 0); /* 02029E38: 2C030000 */
    if (cr[2]) { goto l_02029E54; } /* 02029E3C: 41820018 */
    r3 = g_ld32(r30 + 0x00000000u); /* 02029E40: 807E0000 */
    r4 = r31; /* 02029E44: 7FE4FB78 */
    r5 = 0u + 0x00000018u; /* 02029E48: 38A00018 */
    r3 = decomp::call<u32>(0x02028898u, r3, r4, r5, r6, r7, r8, r9, r10); /* 02029E4C: 4BFFEA4D */
    goto l_0202AD80; /* 02029E50: 48000F30 */
l_02029E54: ;
    r3 = r29; /* 02029E54: 7FA3EB78 */
    r3 = decomp::call<u32>(0x024D3930u, r3, r4, r5, r6, r7, r8, r9, r10); /* 02029E58: 484A9AD9 */
    cr_set_s(cr, xer_so, 0, (int32_t)r3, 0); /* 02029E5C: 2C030000 */
    if (!cr[2]) { goto l_0202A018; } /* 02029E60: 408201B8 */
    r3 = 0u + 0x101D0000u; /* 02029E64: 3C60101D */
    r3 = g_ld32(r3 + 0x000018B8u); /* 02029E68: 806318B8 */
    r3 = decomp::call<u32>(0x024D0FF4u, r3, r4, r5, r6, r7, r8, r9, r10); /* 02029E6C: 484A7189 */
    cr_set_s(cr, xer_so, 0, (int32_t)r3, 0); /* 02029E70: 2C030000 */
    if (!cr[2]) { goto l_0202A018; } /* 02029E74: 408201A4 */
    r3 = g_ld32(r30 + 0x00000000u); /* 02029E78: 807E0000 */
    r4 = r31; /* 02029E7C: 7FE4FB78 */
    r5 = 0u + 0x00000011u; /* 02029E80: 38A00011 */
    r3 = decomp::call<u32>(0x02028898u, r3, r4, r5, r6, r7, r8, r9, r10); /* 02029E84: 4BFFEA15 */
    goto l_0202AD80; /* 02029E88: 48000EF8 */
l_02029E8C: ;
    r7 = 0u + 0x02030000u; /* 02029E8C: 3CE00203 */
    r7 = r7 + 0xFFFF930Cu; /* 02029E90: 38E7930C */
    g_st32(sp + 0x000000FCu, r7); /* 02029E94: 90E100FC */
l_02029E98: ;
    cr_set_s(cr, xer_so, 0, (int32_t)r0, 2); /* 02029E98: 2C000002 */
    if (!cr[2]) { goto l_02029FC4; } /* 02029E9C: 40820128 */
    cr_set_u(cr, xer_so, 0, r0, 0x0001u); /* 02029EA0: 28000001 */
    if (cr[0]) { goto l_02029FC4; } /* 02029EA4: 41800120 */
    if (cr[2]) { goto l_02029EC8; } /* 02029EA8: 41820020 */
    cr_set_u(cr, xer_so, 0, r0, 0x0003u); /* 02029EAC: 28000003 */
    if (cr[0]) { goto l_02029EF4; } /* 02029EB0: 41800044 */
    if (cr[2]) { goto l_02029F14; } /* 02029EB4: 41820060 */
    r12 = 0u + 0x02030000u; /* 02029EB8: 3D800203 */
    r12 = r12 + 0xFFFFB51Cu; /* 02029EBC: 398CB51C */
    g_st32(sp + 0x00000104u, r12); /* 02029EC0: 91810104 */
    goto l_02029FD0; /* 02029EC4: 4800010C */
l_02029EC8: ;
    r8 = g_ld32(r31 + 0x00000004u); /* 02029EC8: 811F0004 */
    r9 = g_ld32(sp + 0x000000FCu); /* 02029ECC: 812100FC */
    r10 = r8 ^ r9; /* 02029ED0: 7D0A4A78 */
    r11 = r10 ? (uint32_t)__builtin_clz(r10) : 32; /* 02029ED4: 7D4B0034 */
    r7 = rotl32(r11, 27) & 0x07FFFFFFu; cr0_rc(cr, xer_so, r7); /* 02029ED8: 5567D97F */
    if (cr[2]) { goto l_02029FB0; } /* 02029EDC: 418200D4 */
l_02029EE0: ;
    r3 = g_ld32(r30 + 0x00000000u); /* 02029EE0: 807E0000 */
    r4 = r31; /* 02029EE4: 7FE4FB78 */
    r5 = 0u + 0x00000000u; /* 02029EE8: 38A00000 */
    r3 = decomp::call<u32>(0x02028898u, r3, r4, r5, r6, r7, r8, r9, r10); /* 02029EEC: 4BFFE9AD */
    goto l_0202AD80; /* 02029EF0: 48000E90 */
l_02029EF4: ;
    r0 = 0u + 0x02030000u; /* 02029EF4: 3C000203 */
    r12 = g_ld32(r31 + 0x00000004u); /* 02029EF8: 819F0004 */
    { uint64_t t = (uint64_t)r0 + 0xFFFF930Cu; r0 = (uint32_t)t; xer_so = (uint8_t)(t >> 32); } /* 02029EFC: 3000930C */
    r4 = r12 ^ r0; /* 02029F00: 7D840278 */
    r5 = r4 ? (uint32_t)__builtin_clz(r4) : 32; /* 02029F04: 7C850034 */
    r7 = rotl32(r5, 27) & 0x07FFFFFFu; cr0_rc(cr, xer_so, r7); /* 02029F08: 54A7D97F */
    if (!cr[2]) { goto l_02029EE0; } /* 02029F0C: 4082FFD4 */
    goto l_02029FB0; /* 02029F10: 480000A0 */
l_02029F14: ;
    r7 = g_ld32(r31 + 0x00000004u); /* 02029F14: 80FF0004 */
    g_st32(sp + 0x0000008Cu, r29); /* 02029F18: 93A1008C */
    g_st32(sp + 0x00000018u, r7); /* 02029F1C: 90E10018 */
    r9 = g_ld32(sp + 0x000000FCu); /* 02029F20: 812100FC */
    g_st32(sp + 0x0000001Cu, r29); /* 02029F24: 93A1001C */
    r3 = sp + 0x00000018u; /* 02029F28: 38610018 */
    g_st32(sp + 0x00000088u, r9); /* 02029F2C: 91210088 */
    r3 = decomp::call<u32>(0x0202B314u, r3, r4, r5, r6, r7, r8, r9, r10); /* 02029F30: 480013E5 */
    r6 = g_ld32(sp + 0x0000001Cu); /* 02029F34: 80C1001C */
    r7 = g_ld32(r6 + 0x00000014u); /* 02029F38: 80E60014 */
    ctr = r7; /* 02029F3C: 7CE903A6 */
    r3 = sp + 0x00000018u; /* 02029F40: 38610018 */
    decomp::call<void>(ctr, reinterpret_cast<void*>(static_cast<uintptr_t>(r3))); r3 = decomp::guest_gpr(3); /* 02029F44: 4E800421 */
    r8 = g_ld32(sp + 0x0000008Cu); /* 02029F48: 8101008C */
    r9 = g_ld32(r8 + 0x00000014u); /* 02029F4C: 81280014 */
    ctr = r9; /* 02029F50: 7D2903A6 */
    r27 = g_ld32(sp + 0x00000018u); /* 02029F54: 83610018 */
    r3 = sp + 0x00000088u; /* 02029F58: 38610088 */
    decomp::call<void>(ctr, reinterpret_cast<void*>(static_cast<uintptr_t>(r3))); r3 = decomp::guest_gpr(3); /* 02029F5C: 4E800421 */
    r10 = g_ld32(sp + 0x00000088u); /* 02029F60: 81410088 */
    cr_set_u(cr, xer_so, 0, r27, r10); /* 02029F64: 7C1B5040 */
    if (!cr[2]) { goto l_02029F74; } /* 02029F68: 4082000C */
l_02029F6C: ;
    r7 = 0u + 0x00000001u; /* 02029F6C: 38E00001 */
    goto l_02029FA8; /* 02029F70: 48000038 */
l_02029F74: ;
    r11 = g_ld32(sp + 0x00000088u); /* 02029F74: 81610088 */
    ctr = r28; /* 02029F78: 7F8903A6 */
    r10 = g_ld32(sp + 0x00000018u); /* 02029F7C: 81410018 */
    r11 = r11 + 0xFFFFFFFFu; /* 02029F80: 396BFFFF */
l_02029F84: ;
    r12 = g_ld8(r10 + 0x00000000u); /* 02029F84: 898A0000 */
    { uint32_t ea = r11 + 0x00000001u; r0 = g_ld8(ea); r11 = ea; } /* 02029F88: 8C0B0001 */
    cr_set_u(cr, xer_so, 0, r12, r0); /* 02029F8C: 7C0C0040 */
    if (!cr[2]) { goto l_02029FA4; } /* 02029F90: 40820014 */
    cr_set_s(cr, xer_so, 0, (int32_t)r12, 0); /* 02029F94: 2C0C0000 */
    if (cr[2]) { goto l_02029F6C; } /* 02029F98: 4182FFD4 */
    r10 = r10 + 0x00000001u; /* 02029F9C: 394A0001 */
    ctr--; if (ctr != 0) { goto l_02029F84; } /* 02029FA0: 4200FFE4 */
l_02029FA4: ;
    r7 = 0u + 0x00000000u; /* 02029FA4: 38E00000 */
l_02029FA8: ;
    cr_set_s(cr, xer_so, 0, (int32_t)r7, 0); /* 02029FA8: 2C070000 */
    if (!cr[2]) { goto l_02029EE0; } /* 02029FAC: 4082FF34 */
l_02029FB0: ;
    r12 = 0u + 0x02030000u; /* 02029FB0: 3D800203 */
    r0 = g_ld32(r31 + 0x00000000u); /* 02029FB4: 801F0000 */
    r12 = r12 + 0xFFFFB51Cu; /* 02029FB8: 398CB51C */
    g_st32(sp + 0x00000104u, r12); /* 02029FBC: 91810104 */
    goto l_02029FD0; /* 02029FC0: 48000010 */
l_02029FC4: ;
    r12 = 0u + 0x02030000u; /* 02029FC4: 3D800203 */
    r12 = r12 + 0xFFFFB51Cu; /* 02029FC8: 398CB51C */
    g_st32(sp + 0x00000104u, r12); /* 02029FCC: 91810104 */
l_02029FD0: ;
    cr_set_s(cr, xer_so, 0, (int32_t)r0, 2); /* 02029FD0: 2C000002 */
    if (!cr[2]) { goto l_0202A0FC; } /* 02029FD4: 40820128 */
    cr_set_u(cr, xer_so, 0, r0, 0x0001u); /* 02029FD8: 28000001 */
    if (cr[0]) { goto l_0202A0FC; } /* 02029FDC: 41800120 */
    if (cr[2]) { goto l_0202A000; } /* 02029FE0: 41820020 */
    cr_set_u(cr, xer_so, 0, r0, 0x0003u); /* 02029FE4: 28000003 */
    if (cr[0]) { goto l_0202A02C; } /* 02029FE8: 41800044 */
    if (cr[2]) { goto l_0202A04C; } /* 02029FEC: 41820060 */
    r9 = 0u + 0x02030000u; /* 02029FF0: 3D200203 */
    r9 = r9 + 0xFFFFB570u; /* 02029FF4: 3929B570 */
    g_st32(sp + 0x0000010Cu, r9); /* 02029FF8: 9121010C */
    goto l_0202A108; /* 02029FFC: 4800010C */
l_0202A000: ;
    r4 = g_ld32(r31 + 0x00000004u); /* 0202A000: 809F0004 */
    r5 = g_ld32(sp + 0x00000104u); /* 0202A004: 80A10104 */
    r6 = r4 ^ r5; /* 0202A008: 7C862A78 */
    r7 = r6 ? (uint32_t)__builtin_clz(r6) : 32; /* 0202A00C: 7CC70034 */
    r10 = rotl32(r7, 27) & 0x07FFFFFFu; cr0_rc(cr, xer_so, r10); /* 0202A010: 54EAD97F */
    if (cr[2]) { goto l_0202A0E8; } /* 0202A014: 418200D4 */
l_0202A018: ;
    r3 = g_ld32(r30 + 0x00000000u); /* 0202A018: 807E0000 */
    r4 = r31; /* 0202A01C: 7FE4FB78 */
    r5 = 0u + 0x00000003u; /* 0202A020: 38A00003 */
    r3 = decomp::call<u32>(0x02028898u, r3, r4, r5, r6, r7, r8, r9, r10); /* 0202A024: 4BFFE875 */
    goto l_0202AD80; /* 0202A028: 48000D58 */
l_0202A02C: ;
    r9 = 0u + 0x02030000u; /* 0202A02C: 3D200203 */
    r8 = g_ld32(r31 + 0x00000004u); /* 0202A030: 811F0004 */
    r9 = r9 + 0xFFFFB51Cu; /* 0202A034: 3929B51C */
    r10 = r8 ^ r9; /* 0202A038: 7D0A4A78 */
    r0 = r10 ? (uint32_t)__builtin_clz(r10) : 32; /* 0202A03C: 7D400034 */
    r10 = rotl32(r0, 27) & 0x07FFFFFFu; cr0_rc(cr, xer_so, r10); /* 0202A040: 540AD97F */
    if (!cr[2]) { goto l_0202A018; } /* 0202A044: 4082FFD4 */
    goto l_0202A0E8; /* 0202A048: 480000A0 */
l_0202A04C: ;
    r4 = g_ld32(r31 + 0x00000004u); /* 0202A04C: 809F0004 */
    g_st32(sp + 0x00000094u, r29); /* 0202A050: 93A10094 */
    g_st32(sp + 0x00000020u, r4); /* 0202A054: 90810020 */
    r6 = g_ld32(sp + 0x00000104u); /* 0202A058: 80C10104 */
    g_st32(sp + 0x00000024u, r29); /* 0202A05C: 93A10024 */
    r3 = sp + 0x00000020u; /* 0202A060: 38610020 */
    g_st32(sp + 0x00000090u, r6); /* 0202A064: 90C10090 */
    r3 = decomp::call<u32>(0x0202B314u, r3, r4, r5, r6, r7, r8, r9, r10); /* 0202A068: 480012AD */
    r12 = g_ld32(sp + 0x00000024u); /* 0202A06C: 81810024 */
    r4 = g_ld32(r12 + 0x00000014u); /* 0202A070: 808C0014 */
    ctr = r4; /* 0202A074: 7C8903A6 */
    r3 = sp + 0x00000020u; /* 0202A078: 38610020 */
    decomp::call<void>(ctr, reinterpret_cast<void*>(static_cast<uintptr_t>(r3))); r3 = decomp::guest_gpr(3); /* 0202A07C: 4E800421 */
    r5 = g_ld32(sp + 0x00000094u); /* 0202A080: 80A10094 */
    r6 = g_ld32(r5 + 0x00000014u); /* 0202A084: 80C50014 */
    ctr = r6; /* 0202A088: 7CC903A6 */
    r27 = g_ld32(sp + 0x00000020u); /* 0202A08C: 83610020 */
    r3 = sp + 0x00000090u; /* 0202A090: 38610090 */
    decomp::call<void>(ctr, reinterpret_cast<void*>(static_cast<uintptr_t>(r3))); r3 = decomp::guest_gpr(3); /* 0202A094: 4E800421 */
    r7 = g_ld32(sp + 0x00000090u); /* 0202A098: 80E10090 */
    cr_set_u(cr, xer_so, 0, r27, r7); /* 0202A09C: 7C1B3840 */
    if (!cr[2]) { goto l_0202A0AC; } /* 0202A0A0: 4082000C */
l_0202A0A4: ;
    r10 = 0u + 0x00000001u; /* 0202A0A4: 39400001 */
    goto l_0202A0E0; /* 0202A0A8: 48000038 */
l_0202A0AC: ;
    r9 = g_ld32(sp + 0x00000090u); /* 0202A0AC: 81210090 */
    ctr = r28; /* 0202A0B0: 7F8903A6 */
    r7 = g_ld32(sp + 0x00000020u); /* 0202A0B4: 80E10020 */
    r9 = r9 + 0xFFFFFFFFu; /* 0202A0B8: 3929FFFF */
l_0202A0BC: ;
    r4 = g_ld8(r7 + 0x00000000u); /* 0202A0BC: 88870000 */
    { uint32_t ea = r9 + 0x00000001u; r8 = g_ld8(ea); r9 = ea; } /* 0202A0C0: 8D090001 */
    cr_set_u(cr, xer_so, 0, r4, r8); /* 0202A0C4: 7C044040 */
    if (!cr[2]) { goto l_0202A0DC; } /* 0202A0C8: 40820014 */
    cr_set_s(cr, xer_so, 0, (int32_t)r4, 0); /* 0202A0CC: 2C040000 */
    if (cr[2]) { goto l_0202A0A4; } /* 0202A0D0: 4182FFD4 */
    r7 = r7 + 0x00000001u; /* 0202A0D4: 38E70001 */
    ctr--; if (ctr != 0) { goto l_0202A0BC; } /* 0202A0D8: 4200FFE4 */
l_0202A0DC: ;
    r10 = 0u + 0x00000000u; /* 0202A0DC: 39400000 */
l_0202A0E0: ;
    cr_set_s(cr, xer_so, 0, (int32_t)r10, 0); /* 0202A0E0: 2C0A0000 */
    if (!cr[2]) { goto l_0202A018; } /* 0202A0E4: 4082FF34 */
l_0202A0E8: ;
    r9 = 0u + 0x02030000u; /* 0202A0E8: 3D200203 */
    r0 = g_ld32(r31 + 0x00000000u); /* 0202A0EC: 801F0000 */
    r9 = r9 + 0xFFFFB570u; /* 0202A0F0: 3929B570 */
    g_st32(sp + 0x0000010Cu, r9); /* 0202A0F4: 9121010C */
    goto l_0202A108; /* 0202A0F8: 48000010 */
l_0202A0FC: ;
    r9 = 0u + 0x02030000u; /* 0202A0FC: 3D200203 */
    r9 = r9 + 0xFFFFB570u; /* 0202A100: 3929B570 */
    g_st32(sp + 0x0000010Cu, r9); /* 0202A104: 9121010C */
l_0202A108: ;
    cr_set_s(cr, xer_so, 0, (int32_t)r0, 2); /* 0202A108: 2C000002 */
    r27 = 0u + 0x101E0000u; /* 0202A10C: 3F60101E */
    if (!cr[2]) { goto l_0202A274; } /* 0202A110: 40820164 */
    cr_set_u(cr, xer_so, 0, r0, 0x0001u); /* 0202A114: 28000001 */
    if (cr[0]) { goto l_0202A274; } /* 0202A118: 4180015C */
    if (cr[2]) { goto l_0202A13C; } /* 0202A11C: 41820020 */
    cr_set_u(cr, xer_so, 0, r0, 0x0003u); /* 0202A120: 28000003 */
    if (cr[0]) { goto l_0202A158; } /* 0202A124: 41800034 */
    if (cr[2]) { goto l_0202A178; } /* 0202A128: 41820050 */
    r7 = 0u + 0x02030000u; /* 0202A12C: 3CE00203 */
    r7 = r7 + 0xFFFFB5C8u; /* 0202A130: 38E7B5C8 */
    g_st32(sp + 0x00000114u, r7); /* 0202A134: 90E10114 */
    goto l_0202A280; /* 0202A138: 48000148 */
l_0202A13C: ;
    r10 = g_ld32(r31 + 0x00000004u); /* 0202A13C: 815F0004 */
    r11 = g_ld32(sp + 0x0000010Cu); /* 0202A140: 8161010C */
    r12 = r10 ^ r11; /* 0202A144: 7D4C5A78 */
    r0 = r12 ? (uint32_t)__builtin_clz(r12) : 32; /* 0202A148: 7D800034 */
    r8 = rotl32(r0, 27) & 0x07FFFFFFu; cr0_rc(cr, xer_so, r8); /* 0202A14C: 5408D97F */
    if (!cr[2]) { goto l_0202A228; } /* 0202A150: 408200D8 */
    goto l_0202A214; /* 0202A154: 480000C0 */
l_0202A158: ;
    r5 = 0u + 0x02030000u; /* 0202A158: 3CA00203 */
    r4 = g_ld32(r31 + 0x00000004u); /* 0202A15C: 809F0004 */
    r5 = r5 + 0xFFFFB570u; /* 0202A160: 38A5B570 */
    r6 = r4 ^ r5; /* 0202A164: 7C862A78 */
    r7 = r6 ? (uint32_t)__builtin_clz(r6) : 32; /* 0202A168: 7CC70034 */
    r8 = rotl32(r7, 27) & 0x07FFFFFFu; cr0_rc(cr, xer_so, r8); /* 0202A16C: 54E8D97F */
    if (!cr[2]) { goto l_0202A228; } /* 0202A170: 408200B8 */
    goto l_0202A214; /* 0202A174: 480000A0 */
l_0202A178: ;
    r11 = g_ld32(r31 + 0x00000004u); /* 0202A178: 817F0004 */
    g_st32(sp + 0x0000009Cu, r29); /* 0202A17C: 93A1009C */
    g_st32(sp + 0x00000028u, r11); /* 0202A180: 91610028 */
    r0 = g_ld32(sp + 0x0000010Cu); /* 0202A184: 8001010C */
    g_st32(sp + 0x0000002Cu, r29); /* 0202A188: 93A1002C */
    r3 = sp + 0x00000028u; /* 0202A18C: 38610028 */
    g_st32(sp + 0x00000098u, r0); /* 0202A190: 90010098 */
    r3 = decomp::call<u32>(0x0202B314u, r3, r4, r5, r6, r7, r8, r9, r10); /* 0202A194: 48001181 */
    r8 = g_ld32(sp + 0x0000002Cu); /* 0202A198: 8101002C */
    r9 = g_ld32(r8 + 0x00000014u); /* 0202A19C: 81280014 */
    ctr = r9; /* 0202A1A0: 7D2903A6 */
    r3 = sp + 0x00000028u; /* 0202A1A4: 38610028 */
    decomp::call<void>(ctr, reinterpret_cast<void*>(static_cast<uintptr_t>(r3))); r3 = decomp::guest_gpr(3); /* 0202A1A8: 4E800421 */
    r10 = g_ld32(sp + 0x0000009Cu); /* 0202A1AC: 8141009C */
    r11 = g_ld32(r10 + 0x00000014u); /* 0202A1B0: 816A0014 */
    ctr = r11; /* 0202A1B4: 7D6903A6 */
    r26 = g_ld32(sp + 0x00000028u); /* 0202A1B8: 83410028 */
    r3 = sp + 0x00000098u; /* 0202A1BC: 38610098 */
    decomp::call<void>(ctr, reinterpret_cast<void*>(static_cast<uintptr_t>(r3))); r3 = decomp::guest_gpr(3); /* 0202A1C0: 4E800421 */
    r12 = g_ld32(sp + 0x00000098u); /* 0202A1C4: 81810098 */
    cr_set_u(cr, xer_so, 0, r26, r12); /* 0202A1C8: 7C1A6040 */
    if (!cr[2]) { goto l_0202A1D8; } /* 0202A1CC: 4082000C */
l_0202A1D0: ;
    r8 = 0u + 0x00000001u; /* 0202A1D0: 39000001 */
    goto l_0202A20C; /* 0202A1D4: 48000038 */
l_0202A1D8: ;
    r6 = g_ld32(sp + 0x00000098u); /* 0202A1D8: 80C10098 */
    ctr = r28; /* 0202A1DC: 7F8903A6 */
    r4 = g_ld32(sp + 0x00000028u); /* 0202A1E0: 80810028 */
    r6 = r6 + 0xFFFFFFFFu; /* 0202A1E4: 38C6FFFF */
l_0202A1E8: ;
    r5 = g_ld8(r4 + 0x00000000u); /* 0202A1E8: 88A40000 */
    { uint32_t ea = r6 + 0x00000001u; r0 = g_ld8(ea); r6 = ea; } /* 0202A1EC: 8C060001 */
    cr_set_u(cr, xer_so, 0, r5, r0); /* 0202A1F0: 7C050040 */
    if (!cr[2]) { goto l_0202A208; } /* 0202A1F4: 40820014 */
    cr_set_s(cr, xer_so, 0, (int32_t)r5, 0); /* 0202A1F8: 2C050000 */
    if (cr[2]) { goto l_0202A1D0; } /* 0202A1FC: 4182FFD4 */
    r4 = r4 + 0x00000001u; /* 0202A200: 38840001 */
    ctr--; if (ctr != 0) { goto l_0202A1E8; } /* 0202A204: 4200FFE4 */
l_0202A208: ;
    r8 = 0u + 0x00000000u; /* 0202A208: 39000000 */
l_0202A20C: ;
    cr_set_s(cr, xer_so, 0, (int32_t)r8, 0); /* 0202A20C: 2C080000 */
    if (!cr[2]) { goto l_0202A228; } /* 0202A210: 40820018 */
l_0202A214: ;
    r7 = 0u + 0x02030000u; /* 0202A214: 3CE00203 */
    r0 = g_ld32(r31 + 0x00000000u); /* 0202A218: 801F0000 */
    r7 = r7 + 0xFFFFB5C8u; /* 0202A21C: 38E7B5C8 */
    g_st32(sp + 0x00000114u, r7); /* 0202A220: 90E10114 */
    goto l_0202A280; /* 0202A224: 4800005C */
l_0202A228: ;
    r6 = g_ld32(r27 + 0x00007D7Cu); /* 0202A228: 80DB7D7C */
    r5 = r6 + 0x00020000u; /* 0202A22C: 3CA60002 */
    r4 = g_ld16(r5 + 0x00001E0Au); /* 0202A230: A0851E0A */
    cr_set_u(cr, xer_so, 0, r4, 0x000Au); /* 0202A234: 2804000A */
    if (cr[2]) { goto l_0202A24C; } /* 0202A238: 41820014 */
    cr_set_u(cr, xer_so, 0, r4, 0x008Au); /* 0202A23C: 2804008A */
    if (cr[2]) { goto l_0202A24C; } /* 0202A240: 4182000C */
    cr_set_u(cr, xer_so, 0, r4, 0x808Au); /* 0202A244: 2804808A */
    if (!cr[2]) { goto l_0202A260; } /* 0202A248: 40820018 */
l_0202A24C: ;
    r3 = g_ld32(r30 + 0x00000000u); /* 0202A24C: 807E0000 */
    r4 = r31; /* 0202A250: 7FE4FB78 */
    r5 = 0u + 0x00000016u; /* 0202A254: 38A00016 */
    r3 = decomp::call<u32>(0x02028898u, r3, r4, r5, r6, r7, r8, r9, r10); /* 0202A258: 4BFFE641 */
    goto l_0202AD80; /* 0202A25C: 48000B24 */
l_0202A260: ;
    r3 = g_ld32(r30 + 0x00000000u); /* 0202A260: 807E0000 */
    r4 = r31; /* 0202A264: 7FE4FB78 */
    r5 = 0u + 0x00000015u; /* 0202A268: 38A00015 */
    r3 = decomp::call<u32>(0x02028898u, r3, r4, r5, r6, r7, r8, r9, r10); /* 0202A26C: 4BFFE62D */
    goto l_0202AD80; /* 0202A270: 48000B10 */
l_0202A274: ;
    r7 = 0u + 0x02030000u; /* 0202A274: 3CE00203 */
    r7 = r7 + 0xFFFFB5C8u; /* 0202A278: 38E7B5C8 */
    g_st32(sp + 0x00000114u, r7); /* 0202A27C: 90E10114 */
l_0202A280: ;
    cr_set_s(cr, xer_so, 0, (int32_t)r0, 2); /* 0202A280: 2C000002 */
    if (!cr[2]) { goto l_0202A3AC; } /* 0202A284: 40820128 */
    cr_set_u(cr, xer_so, 0, r0, 0x0001u); /* 0202A288: 28000001 */
    if (cr[0]) { goto l_0202A3AC; } /* 0202A28C: 41800120 */
    if (cr[2]) { goto l_0202A2B0; } /* 0202A290: 41820020 */
    cr_set_u(cr, xer_so, 0, r0, 0x0003u); /* 0202A294: 28000003 */
    if (cr[0]) { goto l_0202A2DC; } /* 0202A298: 41800044 */
    if (cr[2]) { goto l_0202A2FC; } /* 0202A29C: 41820060 */
    r12 = 0u + 0x02030000u; /* 0202A2A0: 3D800203 */
    r12 = r12 + 0xFFFFB61Cu; /* 0202A2A4: 398CB61C */
    g_st32(sp + 0x0000011Cu, r12); /* 0202A2A8: 9181011C */
    goto l_0202A3B8; /* 0202A2AC: 4800010C */
l_0202A2B0: ;
    r8 = g_ld32(r31 + 0x00000004u); /* 0202A2B0: 811F0004 */
    r9 = g_ld32(sp + 0x00000114u); /* 0202A2B4: 81210114 */
    r10 = r8 ^ r9; /* 0202A2B8: 7D0A4A78 */
    r11 = r10 ? (uint32_t)__builtin_clz(r10) : 32; /* 0202A2BC: 7D4B0034 */
    r4 = rotl32(r11, 27) & 0x07FFFFFFu; cr0_rc(cr, xer_so, r4); /* 0202A2C0: 5564D97F */
    if (cr[2]) { goto l_0202A398; } /* 0202A2C4: 418200D4 */
l_0202A2C8: ;
    r3 = g_ld32(r30 + 0x00000000u); /* 0202A2C8: 807E0000 */
    r4 = r31; /* 0202A2CC: 7FE4FB78 */
    r5 = 0u + 0x00000019u; /* 0202A2D0: 38A00019 */
    r3 = decomp::call<u32>(0x02028898u, r3, r4, r5, r6, r7, r8, r9, r10); /* 0202A2D4: 4BFFE5C5 */
    goto l_0202AD80; /* 0202A2D8: 48000AA8 */
l_0202A2DC: ;
    r0 = 0u + 0x02030000u; /* 0202A2DC: 3C000203 */
    r12 = g_ld32(r31 + 0x00000004u); /* 0202A2E0: 819F0004 */
    { uint64_t t = (uint64_t)r0 + 0xFFFFB5C8u; r0 = (uint32_t)t; xer_so = (uint8_t)(t >> 32); } /* 0202A2E4: 3000B5C8 */
    r4 = r12 ^ r0; /* 0202A2E8: 7D840278 */
    r5 = r4 ? (uint32_t)__builtin_clz(r4) : 32; /* 0202A2EC: 7C850034 */
    r4 = rotl32(r5, 27) & 0x07FFFFFFu; cr0_rc(cr, xer_so, r4); /* 0202A2F0: 54A4D97F */
    if (!cr[2]) { goto l_0202A2C8; } /* 0202A2F4: 4082FFD4 */
    goto l_0202A398; /* 0202A2F8: 480000A0 */
l_0202A2FC: ;
    r8 = g_ld32(r31 + 0x00000004u); /* 0202A2FC: 811F0004 */
    g_st32(sp + 0x000000A4u, r29); /* 0202A300: 93A100A4 */
    g_st32(sp + 0x00000030u, r8); /* 0202A304: 91010030 */
    r0 = g_ld32(sp + 0x00000114u); /* 0202A308: 80010114 */
    g_st32(sp + 0x00000034u, r29); /* 0202A30C: 93A10034 */
    r3 = sp + 0x00000030u; /* 0202A310: 38610030 */
    g_st32(sp + 0x000000A0u, r0); /* 0202A314: 900100A0 */
    r3 = decomp::call<u32>(0x0202B314u, r3, r4, r5, r6, r7, r8, r9, r10); /* 0202A318: 48000FFD */
    r6 = g_ld32(sp + 0x00000034u); /* 0202A31C: 80C10034 */
    r7 = g_ld32(r6 + 0x00000014u); /* 0202A320: 80E60014 */
    ctr = r7; /* 0202A324: 7CE903A6 */
    r3 = sp + 0x00000030u; /* 0202A328: 38610030 */
    decomp::call<void>(ctr, reinterpret_cast<void*>(static_cast<uintptr_t>(r3))); r3 = decomp::guest_gpr(3); /* 0202A32C: 4E800421 */
    r8 = g_ld32(sp + 0x000000A4u); /* 0202A330: 810100A4 */
    r9 = g_ld32(r8 + 0x00000014u); /* 0202A334: 81280014 */
    ctr = r9; /* 0202A338: 7D2903A6 */
    r26 = g_ld32(sp + 0x00000030u); /* 0202A33C: 83410030 */
    r3 = sp + 0x000000A0u; /* 0202A340: 386100A0 */
    decomp::call<void>(ctr, reinterpret_cast<void*>(static_cast<uintptr_t>(r3))); r3 = decomp::guest_gpr(3); /* 0202A344: 4E800421 */
    r10 = g_ld32(sp + 0x000000A0u); /* 0202A348: 814100A0 */
    cr_set_u(cr, xer_so, 0, r26, r10); /* 0202A34C: 7C1A5040 */
    if (!cr[2]) { goto l_0202A35C; } /* 0202A350: 4082000C */
l_0202A354: ;
    r4 = 0u + 0x00000001u; /* 0202A354: 38800001 */
    goto l_0202A390; /* 0202A358: 48000038 */
l_0202A35C: ;
    r12 = g_ld32(sp + 0x000000A0u); /* 0202A35C: 818100A0 */
    ctr = r28; /* 0202A360: 7F8903A6 */
    r11 = g_ld32(sp + 0x00000030u); /* 0202A364: 81610030 */
    r12 = r12 + 0xFFFFFFFFu; /* 0202A368: 398CFFFF */
l_0202A36C: ;
    r6 = g_ld8(r11 + 0x00000000u); /* 0202A36C: 88CB0000 */
    { uint32_t ea = r12 + 0x00000001u; r0 = g_ld8(ea); r12 = ea; } /* 0202A370: 8C0C0001 */
    cr_set_u(cr, xer_so, 0, r6, r0); /* 0202A374: 7C060040 */
    if (!cr[2]) { goto l_0202A38C; } /* 0202A378: 40820014 */
    cr_set_s(cr, xer_so, 0, (int32_t)r6, 0); /* 0202A37C: 2C060000 */
    if (cr[2]) { goto l_0202A354; } /* 0202A380: 4182FFD4 */
    r11 = r11 + 0x00000001u; /* 0202A384: 396B0001 */
    ctr--; if (ctr != 0) { goto l_0202A36C; } /* 0202A388: 4200FFE4 */
l_0202A38C: ;
    r4 = 0u + 0x00000000u; /* 0202A38C: 38800000 */
l_0202A390: ;
    cr_set_s(cr, xer_so, 0, (int32_t)r4, 0); /* 0202A390: 2C040000 */
    if (!cr[2]) { goto l_0202A2C8; } /* 0202A394: 4082FF34 */
l_0202A398: ;
    r12 = 0u + 0x02030000u; /* 0202A398: 3D800203 */
    r0 = g_ld32(r31 + 0x00000000u); /* 0202A39C: 801F0000 */
    r12 = r12 + 0xFFFFB61Cu; /* 0202A3A0: 398CB61C */
    g_st32(sp + 0x0000011Cu, r12); /* 0202A3A4: 9181011C */
    goto l_0202A3B8; /* 0202A3A8: 48000010 */
l_0202A3AC: ;
    r12 = 0u + 0x02030000u; /* 0202A3AC: 3D800203 */
    r12 = r12 + 0xFFFFB61Cu; /* 0202A3B0: 398CB61C */
    g_st32(sp + 0x0000011Cu, r12); /* 0202A3B4: 9181011C */
l_0202A3B8: ;
    cr_set_s(cr, xer_so, 0, (int32_t)r0, 2); /* 0202A3B8: 2C000002 */
    if (!cr[2]) { goto l_0202A4E4; } /* 0202A3BC: 40820128 */
    cr_set_u(cr, xer_so, 0, r0, 0x0001u); /* 0202A3C0: 28000001 */
    if (cr[0]) { goto l_0202A4E4; } /* 0202A3C4: 41800120 */
    if (cr[2]) { goto l_0202A3E8; } /* 0202A3C8: 41820020 */
    cr_set_u(cr, xer_so, 0, r0, 0x0003u); /* 0202A3CC: 28000003 */
    if (cr[0]) { goto l_0202A414; } /* 0202A3D0: 41800044 */
    if (cr[2]) { goto l_0202A434; } /* 0202A3D4: 41820060 */
    r9 = 0u + 0x02030000u; /* 0202A3D8: 3D200203 */
    r9 = r9 + 0xFFFFB670u; /* 0202A3DC: 3929B670 */
    g_st32(sp + 0x00000124u, r9); /* 0202A3E0: 91210124 */
    goto l_0202A4F0; /* 0202A3E4: 4800010C */
l_0202A3E8: ;
    r4 = g_ld32(r31 + 0x00000004u); /* 0202A3E8: 809F0004 */
    r5 = g_ld32(sp + 0x0000011Cu); /* 0202A3EC: 80A1011C */
    r6 = r4 ^ r5; /* 0202A3F0: 7C862A78 */
    r7 = r6 ? (uint32_t)__builtin_clz(r6) : 32; /* 0202A3F4: 7CC70034 */
    r0 = rotl32(r7, 27) & 0x07FFFFFFu; cr0_rc(cr, xer_so, r0); /* 0202A3F8: 54E0D97F */
    if (cr[2]) { goto l_0202A4D0; } /* 0202A3FC: 418200D4 */
l_0202A400: ;
    r3 = g_ld32(r30 + 0x00000000u); /* 0202A400: 807E0000 */
    r4 = r31; /* 0202A404: 7FE4FB78 */
    r5 = 0u + 0x0000001Au; /* 0202A408: 38A0001A */
    r3 = decomp::call<u32>(0x02028898u, r3, r4, r5, r6, r7, r8, r9, r10); /* 0202A40C: 4BFFE48D */
    goto l_0202AD80; /* 0202A410: 48000970 */
l_0202A414: ;
    r9 = 0u + 0x02030000u; /* 0202A414: 3D200203 */
    r8 = g_ld32(r31 + 0x00000004u); /* 0202A418: 811F0004 */
    r9 = r9 + 0xFFFFB61Cu; /* 0202A41C: 3929B61C */
    r10 = r8 ^ r9; /* 0202A420: 7D0A4A78 */
    r0 = r10 ? (uint32_t)__builtin_clz(r10) : 32; /* 0202A424: 7D400034 */
    r0 = rotl32(r0, 27) & 0x07FFFFFFu; cr0_rc(cr, xer_so, r0); /* 0202A428: 5400D97F */
    if (!cr[2]) { goto l_0202A400; } /* 0202A42C: 4082FFD4 */
    goto l_0202A4D0; /* 0202A430: 480000A0 */
l_0202A434: ;
    r4 = g_ld32(r31 + 0x00000004u); /* 0202A434: 809F0004 */
    g_st32(sp + 0x000000ACu, r29); /* 0202A438: 93A100AC */
    g_st32(sp + 0x00000038u, r4); /* 0202A43C: 90810038 */
    r0 = g_ld32(sp + 0x0000011Cu); /* 0202A440: 8001011C */
    g_st32(sp + 0x0000003Cu, r29); /* 0202A444: 93A1003C */
    r3 = sp + 0x00000038u; /* 0202A448: 38610038 */
    g_st32(sp + 0x000000A8u, r0); /* 0202A44C: 900100A8 */
    r3 = decomp::call<u32>(0x0202B314u, r3, r4, r5, r6, r7, r8, r9, r10); /* 0202A450: 48000EC5 */
    r12 = g_ld32(sp + 0x0000003Cu); /* 0202A454: 8181003C */
    r4 = g_ld32(r12 + 0x00000014u); /* 0202A458: 808C0014 */
    ctr = r4; /* 0202A45C: 7C8903A6 */
    r3 = sp + 0x00000038u; /* 0202A460: 38610038 */
    decomp::call<void>(ctr, reinterpret_cast<void*>(static_cast<uintptr_t>(r3))); r3 = decomp::guest_gpr(3); /* 0202A464: 4E800421 */
    r5 = g_ld32(sp + 0x000000ACu); /* 0202A468: 80A100AC */
    r6 = g_ld32(r5 + 0x00000014u); /* 0202A46C: 80C50014 */
    ctr = r6; /* 0202A470: 7CC903A6 */
    r26 = g_ld32(sp + 0x00000038u); /* 0202A474: 83410038 */
    r3 = sp + 0x000000A8u; /* 0202A478: 386100A8 */
    decomp::call<void>(ctr, reinterpret_cast<void*>(static_cast<uintptr_t>(r3))); r3 = decomp::guest_gpr(3); /* 0202A47C: 4E800421 */
    r7 = g_ld32(sp + 0x000000A8u); /* 0202A480: 80E100A8 */
    cr_set_u(cr, xer_so, 0, r26, r7); /* 0202A484: 7C1A3840 */
    if (!cr[2]) { goto l_0202A494; } /* 0202A488: 4082000C */
l_0202A48C: ;
    r0 = 0u + 0x00000001u; /* 0202A48C: 38000001 */
    goto l_0202A4C8; /* 0202A490: 48000038 */
l_0202A494: ;
    r10 = g_ld32(sp + 0x000000A8u); /* 0202A494: 814100A8 */
    ctr = r28; /* 0202A498: 7F8903A6 */
    r9 = g_ld32(sp + 0x00000038u); /* 0202A49C: 81210038 */
    r10 = r10 + 0xFFFFFFFFu; /* 0202A4A0: 394AFFFF */
l_0202A4A4: ;
    r7 = g_ld8(r9 + 0x00000000u); /* 0202A4A4: 88E90000 */
    { uint32_t ea = r10 + 0x00000001u; r8 = g_ld8(ea); r10 = ea; } /* 0202A4A8: 8D0A0001 */
    cr_set_u(cr, xer_so, 0, r7, r8); /* 0202A4AC: 7C074040 */
    if (!cr[2]) { goto l_0202A4C4; } /* 0202A4B0: 40820014 */
    cr_set_s(cr, xer_so, 0, (int32_t)r7, 0); /* 0202A4B4: 2C070000 */
    if (cr[2]) { goto l_0202A48C; } /* 0202A4B8: 4182FFD4 */
    r9 = r9 + 0x00000001u; /* 0202A4BC: 39290001 */
    ctr--; if (ctr != 0) { goto l_0202A4A4; } /* 0202A4C0: 4200FFE4 */
l_0202A4C4: ;
    r0 = 0u + 0x00000000u; /* 0202A4C4: 38000000 */
l_0202A4C8: ;
    cr_set_s(cr, xer_so, 0, (int32_t)r0, 0); /* 0202A4C8: 2C000000 */
    if (!cr[2]) { goto l_0202A400; } /* 0202A4CC: 4082FF34 */
l_0202A4D0: ;
    r9 = 0u + 0x02030000u; /* 0202A4D0: 3D200203 */
    r0 = g_ld32(r31 + 0x00000000u); /* 0202A4D4: 801F0000 */
    r9 = r9 + 0xFFFFB670u; /* 0202A4D8: 3929B670 */
    g_st32(sp + 0x00000124u, r9); /* 0202A4DC: 91210124 */
    goto l_0202A4F0; /* 0202A4E0: 48000010 */
l_0202A4E4: ;
    r9 = 0u + 0x02030000u; /* 0202A4E4: 3D200203 */
    r9 = r9 + 0xFFFFB670u; /* 0202A4E8: 3929B670 */
    g_st32(sp + 0x00000124u, r9); /* 0202A4EC: 91210124 */
l_0202A4F0: ;
    cr_set_s(cr, xer_so, 0, (int32_t)r0, 2); /* 0202A4F0: 2C000002 */
    if (!cr[2]) { goto l_0202A61C; } /* 0202A4F4: 40820128 */
    cr_set_u(cr, xer_so, 0, r0, 0x0001u); /* 0202A4F8: 28000001 */
    if (cr[0]) { goto l_0202A61C; } /* 0202A4FC: 41800120 */
    if (cr[2]) { goto l_0202A520; } /* 0202A500: 41820020 */
    cr_set_u(cr, xer_so, 0, r0, 0x0003u); /* 0202A504: 28000003 */
    if (cr[0]) { goto l_0202A54C; } /* 0202A508: 41800044 */
    if (cr[2]) { goto l_0202A56C; } /* 0202A50C: 41820060 */
    r4 = 0u + 0x02030000u; /* 0202A510: 3C800203 */
    r4 = r4 + 0xFFFFB6C4u; /* 0202A514: 3884B6C4 */
    g_st32(sp + 0x0000012Cu, r4); /* 0202A518: 9081012C */
    goto l_0202A628; /* 0202A51C: 4800010C */
l_0202A520: ;
    r10 = g_ld32(r31 + 0x00000004u); /* 0202A520: 815F0004 */
    r11 = g_ld32(sp + 0x00000124u); /* 0202A524: 81610124 */
    r12 = r10 ^ r11; /* 0202A528: 7D4C5A78 */
    r0 = r12 ? (uint32_t)__builtin_clz(r12) : 32; /* 0202A52C: 7D800034 */
    r11 = rotl32(r0, 27) & 0x07FFFFFFu; cr0_rc(cr, xer_so, r11); /* 0202A530: 540BD97F */
    if (cr[2]) { goto l_0202A608; } /* 0202A534: 418200D4 */
l_0202A538: ;
    r3 = g_ld32(r30 + 0x00000000u); /* 0202A538: 807E0000 */
    r4 = r31; /* 0202A53C: 7FE4FB78 */
    r5 = 0u + 0x00000012u; /* 0202A540: 38A00012 */
    r3 = decomp::call<u32>(0x02028898u, r3, r4, r5, r6, r7, r8, r9, r10); /* 0202A544: 4BFFE355 */
    goto l_0202AD80; /* 0202A548: 48000838 */
l_0202A54C: ;
    r5 = 0u + 0x02030000u; /* 0202A54C: 3CA00203 */
    r4 = g_ld32(r31 + 0x00000004u); /* 0202A550: 809F0004 */
    r5 = r5 + 0xFFFFB670u; /* 0202A554: 38A5B670 */
    r6 = r4 ^ r5; /* 0202A558: 7C862A78 */
    r7 = r6 ? (uint32_t)__builtin_clz(r6) : 32; /* 0202A55C: 7CC70034 */
    r11 = rotl32(r7, 27) & 0x07FFFFFFu; cr0_rc(cr, xer_so, r11); /* 0202A560: 54EBD97F */
    if (!cr[2]) { goto l_0202A538; } /* 0202A564: 4082FFD4 */
    goto l_0202A608; /* 0202A568: 480000A0 */
l_0202A56C: ;
    r6 = g_ld32(r31 + 0x00000004u); /* 0202A56C: 80DF0004 */
    g_st32(sp + 0x000000B4u, r29); /* 0202A570: 93A100B4 */
    g_st32(sp + 0x00000040u, r6); /* 0202A574: 90C10040 */
    r0 = g_ld32(sp + 0x00000124u); /* 0202A578: 80010124 */
    g_st32(sp + 0x00000044u, r29); /* 0202A57C: 93A10044 */
    r3 = sp + 0x00000040u; /* 0202A580: 38610040 */
    g_st32(sp + 0x000000B0u, r0); /* 0202A584: 900100B0 */
    r3 = decomp::call<u32>(0x0202B314u, r3, r4, r5, r6, r7, r8, r9, r10); /* 0202A588: 48000D8D */
    r8 = g_ld32(sp + 0x00000044u); /* 0202A58C: 81010044 */
    r9 = g_ld32(r8 + 0x00000014u); /* 0202A590: 81280014 */
    ctr = r9; /* 0202A594: 7D2903A6 */
    r3 = sp + 0x00000040u; /* 0202A598: 38610040 */
    decomp::call<void>(ctr, reinterpret_cast<void*>(static_cast<uintptr_t>(r3))); r3 = decomp::guest_gpr(3); /* 0202A59C: 4E800421 */
    r10 = g_ld32(sp + 0x000000B4u); /* 0202A5A0: 814100B4 */
    r11 = g_ld32(r10 + 0x00000014u); /* 0202A5A4: 816A0014 */
    ctr = r11; /* 0202A5A8: 7D6903A6 */
    r26 = g_ld32(sp + 0x00000040u); /* 0202A5AC: 83410040 */
    r3 = sp + 0x000000B0u; /* 0202A5B0: 386100B0 */
    decomp::call<void>(ctr, reinterpret_cast<void*>(static_cast<uintptr_t>(r3))); r3 = decomp::guest_gpr(3); /* 0202A5B4: 4E800421 */
    r12 = g_ld32(sp + 0x000000B0u); /* 0202A5B8: 818100B0 */
    cr_set_u(cr, xer_so, 0, r26, r12); /* 0202A5BC: 7C1A6040 */
    if (!cr[2]) { goto l_0202A5CC; } /* 0202A5C0: 4082000C */
l_0202A5C4: ;
    r11 = 0u + 0x00000001u; /* 0202A5C4: 39600001 */
    goto l_0202A600; /* 0202A5C8: 48000038 */
l_0202A5CC: ;
    r7 = g_ld32(sp + 0x000000B0u); /* 0202A5CC: 80E100B0 */
    ctr = r28; /* 0202A5D0: 7F8903A6 */
    r6 = g_ld32(sp + 0x00000040u); /* 0202A5D4: 80C10040 */
    r7 = r7 + 0xFFFFFFFFu; /* 0202A5D8: 38E7FFFF */
l_0202A5DC: ;
    r8 = g_ld8(r6 + 0x00000000u); /* 0202A5DC: 89060000 */
    { uint32_t ea = r7 + 0x00000001u; r0 = g_ld8(ea); r7 = ea; } /* 0202A5E0: 8C070001 */
    cr_set_u(cr, xer_so, 0, r8, r0); /* 0202A5E4: 7C080040 */
    if (!cr[2]) { goto l_0202A5FC; } /* 0202A5E8: 40820014 */
    cr_set_s(cr, xer_so, 0, (int32_t)r8, 0); /* 0202A5EC: 2C080000 */
    if (cr[2]) { goto l_0202A5C4; } /* 0202A5F0: 4182FFD4 */
    r6 = r6 + 0x00000001u; /* 0202A5F4: 38C60001 */
    ctr--; if (ctr != 0) { goto l_0202A5DC; } /* 0202A5F8: 4200FFE4 */
l_0202A5FC: ;
    r11 = 0u + 0x00000000u; /* 0202A5FC: 39600000 */
l_0202A600: ;
    cr_set_s(cr, xer_so, 0, (int32_t)r11, 0); /* 0202A600: 2C0B0000 */
    if (!cr[2]) { goto l_0202A538; } /* 0202A604: 4082FF34 */
l_0202A608: ;
    r4 = 0u + 0x02030000u; /* 0202A608: 3C800203 */
    r0 = g_ld32(r31 + 0x00000000u); /* 0202A60C: 801F0000 */
    r4 = r4 + 0xFFFFB6C4u; /* 0202A610: 3884B6C4 */
    g_st32(sp + 0x0000012Cu, r4); /* 0202A614: 9081012C */
    goto l_0202A628; /* 0202A618: 48000010 */
l_0202A61C: ;
    r4 = 0u + 0x02030000u; /* 0202A61C: 3C800203 */
    r4 = r4 + 0xFFFFB6C4u; /* 0202A620: 3884B6C4 */
    g_st32(sp + 0x0000012Cu, r4); /* 0202A624: 9081012C */
l_0202A628: ;
    cr_set_s(cr, xer_so, 0, (int32_t)r0, 2); /* 0202A628: 2C000002 */
    if (!cr[2]) { goto l_0202A754; } /* 0202A62C: 40820128 */
    cr_set_u(cr, xer_so, 0, r0, 0x0001u); /* 0202A630: 28000001 */
    if (cr[0]) { goto l_0202A754; } /* 0202A634: 41800120 */
    if (cr[2]) { goto l_0202A658; } /* 0202A638: 41820020 */
    cr_set_u(cr, xer_so, 0, r0, 0x0003u); /* 0202A63C: 28000003 */
    if (cr[0]) { goto l_0202A684; } /* 0202A640: 41800044 */
    if (cr[2]) { goto l_0202A6A4; } /* 0202A644: 41820060 */
    r11 = 0u + 0x02030000u; /* 0202A648: 3D600203 */
    r11 = r11 + 0xFFFFB71Cu; /* 0202A64C: 396BB71C */
    g_st32(sp + 0x00000134u, r11); /* 0202A650: 91610134 */
    goto l_0202A760; /* 0202A654: 4800010C */
l_0202A658: ;
    r5 = g_ld32(r31 + 0x00000004u); /* 0202A658: 80BF0004 */
    r6 = g_ld32(sp + 0x0000012Cu); /* 0202A65C: 80C1012C */
    r7 = r5 ^ r6; /* 0202A660: 7CA73278 */
    r10 = r7 ? (uint32_t)__builtin_clz(r7) : 32; /* 0202A664: 7CEA0034 */
    r9 = rotl32(r10, 27) & 0x07FFFFFFu; cr0_rc(cr, xer_so, r9); /* 0202A668: 5549D97F */
    if (cr[2]) { goto l_0202A740; } /* 0202A66C: 418200D4 */
l_0202A670: ;
    r3 = g_ld32(r30 + 0x00000000u); /* 0202A670: 807E0000 */
    r4 = r31; /* 0202A674: 7FE4FB78 */
    r5 = 0u + 0x00000005u; /* 0202A678: 38A00005 */
    r3 = decomp::call<u32>(0x02028898u, r3, r4, r5, r6, r7, r8, r9, r10); /* 0202A67C: 4BFFE21D */
    goto l_0202AD80; /* 0202A680: 48000700 */
l_0202A684: ;
    r12 = 0u + 0x02030000u; /* 0202A684: 3D800203 */
    r11 = g_ld32(r31 + 0x00000004u); /* 0202A688: 817F0004 */
    r12 = r12 + 0xFFFFB6C4u; /* 0202A68C: 398CB6C4 */
    r0 = r11 ^ r12; /* 0202A690: 7D606278 */
    r4 = r0 ? (uint32_t)__builtin_clz(r0) : 32; /* 0202A694: 7C040034 */
    r9 = rotl32(r4, 27) & 0x07FFFFFFu; cr0_rc(cr, xer_so, r9); /* 0202A698: 5489D97F */
    if (!cr[2]) { goto l_0202A670; } /* 0202A69C: 4082FFD4 */
    goto l_0202A740; /* 0202A6A0: 480000A0 */
l_0202A6A4: ;
    r8 = g_ld32(r31 + 0x00000004u); /* 0202A6A4: 811F0004 */
    g_st32(sp + 0x000000BCu, r29); /* 0202A6A8: 93A100BC */
    g_st32(sp + 0x00000048u, r8); /* 0202A6AC: 91010048 */
    r0 = g_ld32(sp + 0x0000012Cu); /* 0202A6B0: 8001012C */
    g_st32(sp + 0x0000004Cu, r29); /* 0202A6B4: 93A1004C */
    r3 = sp + 0x00000048u; /* 0202A6B8: 38610048 */
    g_st32(sp + 0x000000B8u, r0); /* 0202A6BC: 900100B8 */
    r3 = decomp::call<u32>(0x0202B314u, r3, r4, r5, r6, r7, r8, r9, r10); /* 0202A6C0: 48000C55 */
    r5 = g_ld32(sp + 0x0000004Cu); /* 0202A6C4: 80A1004C */
    r6 = g_ld32(r5 + 0x00000014u); /* 0202A6C8: 80C50014 */
    ctr = r6; /* 0202A6CC: 7CC903A6 */
    r3 = sp + 0x00000048u; /* 0202A6D0: 38610048 */
    decomp::call<void>(ctr, reinterpret_cast<void*>(static_cast<uintptr_t>(r3))); r3 = decomp::guest_gpr(3); /* 0202A6D4: 4E800421 */
    r7 = g_ld32(sp + 0x000000BCu); /* 0202A6D8: 80E100BC */
    r8 = g_ld32(r7 + 0x00000014u); /* 0202A6DC: 81070014 */
    ctr = r8; /* 0202A6E0: 7D0903A6 */
    r26 = g_ld32(sp + 0x00000048u); /* 0202A6E4: 83410048 */
    r3 = sp + 0x000000B8u; /* 0202A6E8: 386100B8 */
    decomp::call<void>(ctr, reinterpret_cast<void*>(static_cast<uintptr_t>(r3))); r3 = decomp::guest_gpr(3); /* 0202A6EC: 4E800421 */
    r9 = g_ld32(sp + 0x000000B8u); /* 0202A6F0: 812100B8 */
    cr_set_u(cr, xer_so, 0, r26, r9); /* 0202A6F4: 7C1A4840 */
    if (!cr[2]) { goto l_0202A704; } /* 0202A6F8: 4082000C */
l_0202A6FC: ;
    r9 = 0u + 0x00000001u; /* 0202A6FC: 39200001 */
    goto l_0202A738; /* 0202A700: 48000038 */
l_0202A704: ;
    r5 = g_ld32(sp + 0x000000B8u); /* 0202A704: 80A100B8 */
    ctr = r28; /* 0202A708: 7F8903A6 */
    r4 = g_ld32(sp + 0x00000048u); /* 0202A70C: 80810048 */
    r5 = r5 + 0xFFFFFFFFu; /* 0202A710: 38A5FFFF */
l_0202A714: ;
    r9 = g_ld8(r4 + 0x00000000u); /* 0202A714: 89240000 */
    { uint32_t ea = r5 + 0x00000001u; r10 = g_ld8(ea); r5 = ea; } /* 0202A718: 8D450001 */
    cr_set_u(cr, xer_so, 0, r9, r10); /* 0202A71C: 7C095040 */
    if (!cr[2]) { goto l_0202A734; } /* 0202A720: 40820014 */
    cr_set_s(cr, xer_so, 0, (int32_t)r9, 0); /* 0202A724: 2C090000 */
    if (cr[2]) { goto l_0202A6FC; } /* 0202A728: 4182FFD4 */
    r4 = r4 + 0x00000001u; /* 0202A72C: 38840001 */
    ctr--; if (ctr != 0) { goto l_0202A714; } /* 0202A730: 4200FFE4 */
l_0202A734: ;
    r9 = 0u + 0x00000000u; /* 0202A734: 39200000 */
l_0202A738: ;
    cr_set_s(cr, xer_so, 0, (int32_t)r9, 0); /* 0202A738: 2C090000 */
    if (!cr[2]) { goto l_0202A670; } /* 0202A73C: 4082FF34 */
l_0202A740: ;
    r11 = 0u + 0x02030000u; /* 0202A740: 3D600203 */
    r0 = g_ld32(r31 + 0x00000000u); /* 0202A744: 801F0000 */
    r11 = r11 + 0xFFFFB71Cu; /* 0202A748: 396BB71C */
    g_st32(sp + 0x00000134u, r11); /* 0202A74C: 91610134 */
    goto l_0202A760; /* 0202A750: 48000010 */
l_0202A754: ;
    r11 = 0u + 0x02030000u; /* 0202A754: 3D600203 */
    r11 = r11 + 0xFFFFB71Cu; /* 0202A758: 396BB71C */
    g_st32(sp + 0x00000134u, r11); /* 0202A75C: 91610134 */
l_0202A760: ;
    cr_set_s(cr, xer_so, 0, (int32_t)r0, 2); /* 0202A760: 2C000002 */
    if (!cr[2]) { goto l_0202A88C; } /* 0202A764: 40820128 */
    cr_set_u(cr, xer_so, 0, r0, 0x0001u); /* 0202A768: 28000001 */
    if (cr[0]) { goto l_0202A88C; } /* 0202A76C: 41800120 */
    if (cr[2]) { goto l_0202A790; } /* 0202A770: 41820020 */
    cr_set_u(cr, xer_so, 0, r0, 0x0003u); /* 0202A774: 28000003 */
    if (cr[0]) { goto l_0202A7BC; } /* 0202A778: 41800044 */
    if (cr[2]) { goto l_0202A7DC; } /* 0202A77C: 41820060 */
    r10 = 0u + 0x02030000u; /* 0202A780: 3D400203 */
    r10 = r10 + 0xFFFFB770u; /* 0202A784: 394AB770 */
    g_st32(sp + 0x0000013Cu, r10); /* 0202A788: 9141013C */
    goto l_0202A898; /* 0202A78C: 4800010C */
l_0202A790: ;
    r0 = g_ld32(r31 + 0x00000004u); /* 0202A790: 801F0004 */
    r5 = g_ld32(sp + 0x00000134u); /* 0202A794: 80A10134 */
    r6 = r0 ^ r5; /* 0202A798: 7C062A78 */
    r0 = r6 ? (uint32_t)__builtin_clz(r6) : 32; /* 0202A79C: 7CC00034 */
    r6 = rotl32(r0, 27) & 0x07FFFFFFu; cr0_rc(cr, xer_so, r6); /* 0202A7A0: 5406D97F */
    if (cr[2]) { goto l_0202A878; } /* 0202A7A4: 418200D4 */
l_0202A7A8: ;
    r3 = g_ld32(r30 + 0x00000000u); /* 0202A7A8: 807E0000 */
    r4 = r31; /* 0202A7AC: 7FE4FB78 */
    r5 = 0u + 0x00000006u; /* 0202A7B0: 38A00006 */
    r3 = decomp::call<u32>(0x02028898u, r3, r4, r5, r6, r7, r8, r9, r10); /* 0202A7B4: 4BFFE0E5 */
    goto l_0202AD80; /* 0202A7B8: 480005C8 */
l_0202A7BC: ;
    r9 = 0u + 0x02030000u; /* 0202A7BC: 3D200203 */
    r8 = g_ld32(r31 + 0x00000004u); /* 0202A7C0: 811F0004 */
    r9 = r9 + 0xFFFFB71Cu; /* 0202A7C4: 3929B71C */
    r10 = r8 ^ r9; /* 0202A7C8: 7D0A4A78 */
    r0 = r10 ? (uint32_t)__builtin_clz(r10) : 32; /* 0202A7CC: 7D400034 */
    r6 = rotl32(r0, 27) & 0x07FFFFFFu; cr0_rc(cr, xer_so, r6); /* 0202A7D0: 5406D97F */
    if (!cr[2]) { goto l_0202A7A8; } /* 0202A7D4: 4082FFD4 */
    goto l_0202A878; /* 0202A7D8: 480000A0 */
l_0202A7DC: ;
    r10 = g_ld32(r31 + 0x00000004u); /* 0202A7DC: 815F0004 */
    g_st32(sp + 0x000000C4u, r29); /* 0202A7E0: 93A100C4 */
    g_st32(sp + 0x00000050u, r10); /* 0202A7E4: 91410050 */
    r0 = g_ld32(sp + 0x00000134u); /* 0202A7E8: 80010134 */
    g_st32(sp + 0x00000054u, r29); /* 0202A7EC: 93A10054 */
    r3 = sp + 0x00000050u; /* 0202A7F0: 38610050 */
    g_st32(sp + 0x000000C0u, r0); /* 0202A7F4: 900100C0 */
    r3 = decomp::call<u32>(0x0202B314u, r3, r4, r5, r6, r7, r8, r9, r10); /* 0202A7F8: 48000B1D */
    r12 = g_ld32(sp + 0x00000054u); /* 0202A7FC: 81810054 */
    r4 = g_ld32(r12 + 0x00000014u); /* 0202A800: 808C0014 */
    ctr = r4; /* 0202A804: 7C8903A6 */
    r3 = sp + 0x00000050u; /* 0202A808: 38610050 */
    decomp::call<void>(ctr, reinterpret_cast<void*>(static_cast<uintptr_t>(r3))); r3 = decomp::guest_gpr(3); /* 0202A80C: 4E800421 */
    r5 = g_ld32(sp + 0x000000C4u); /* 0202A810: 80A100C4 */
    r6 = g_ld32(r5 + 0x00000014u); /* 0202A814: 80C50014 */
    ctr = r6; /* 0202A818: 7CC903A6 */
    r26 = g_ld32(sp + 0x00000050u); /* 0202A81C: 83410050 */
    r3 = sp + 0x000000C0u; /* 0202A820: 386100C0 */
    decomp::call<void>(ctr, reinterpret_cast<void*>(static_cast<uintptr_t>(r3))); r3 = decomp::guest_gpr(3); /* 0202A824: 4E800421 */
    r7 = g_ld32(sp + 0x000000C0u); /* 0202A828: 80E100C0 */
    cr_set_u(cr, xer_so, 0, r26, r7); /* 0202A82C: 7C1A3840 */
    if (!cr[2]) { goto l_0202A83C; } /* 0202A830: 4082000C */
l_0202A834: ;
    r6 = 0u + 0x00000001u; /* 0202A834: 38C00001 */
    goto l_0202A870; /* 0202A838: 48000038 */
l_0202A83C: ;
    r12 = g_ld32(sp + 0x000000C0u); /* 0202A83C: 818100C0 */
    ctr = r28; /* 0202A840: 7F8903A6 */
    r11 = g_ld32(sp + 0x00000050u); /* 0202A844: 81610050 */
    r12 = r12 + 0xFFFFFFFFu; /* 0202A848: 398CFFFF */
l_0202A84C: ;
    r10 = g_ld8(r11 + 0x00000000u); /* 0202A84C: 894B0000 */
    { uint32_t ea = r12 + 0x00000001u; r9 = g_ld8(ea); r12 = ea; } /* 0202A850: 8D2C0001 */
    cr_set_u(cr, xer_so, 0, r10, r9); /* 0202A854: 7C0A4840 */
    if (!cr[2]) { goto l_0202A86C; } /* 0202A858: 40820014 */
    cr_set_s(cr, xer_so, 0, (int32_t)r10, 0); /* 0202A85C: 2C0A0000 */
    if (cr[2]) { goto l_0202A834; } /* 0202A860: 4182FFD4 */
    r11 = r11 + 0x00000001u; /* 0202A864: 396B0001 */
    ctr--; if (ctr != 0) { goto l_0202A84C; } /* 0202A868: 4200FFE4 */
l_0202A86C: ;
    r6 = 0u + 0x00000000u; /* 0202A86C: 38C00000 */
l_0202A870: ;
    cr_set_s(cr, xer_so, 0, (int32_t)r6, 0); /* 0202A870: 2C060000 */
    if (!cr[2]) { goto l_0202A7A8; } /* 0202A874: 4082FF34 */
l_0202A878: ;
    r10 = 0u + 0x02030000u; /* 0202A878: 3D400203 */
    r0 = g_ld32(r31 + 0x00000000u); /* 0202A87C: 801F0000 */
    r10 = r10 + 0xFFFFB770u; /* 0202A880: 394AB770 */
    g_st32(sp + 0x0000013Cu, r10); /* 0202A884: 9141013C */
    goto l_0202A898; /* 0202A888: 48000010 */
l_0202A88C: ;
    r10 = 0u + 0x02030000u; /* 0202A88C: 3D400203 */
    r10 = r10 + 0xFFFFB770u; /* 0202A890: 394AB770 */
    g_st32(sp + 0x0000013Cu, r10); /* 0202A894: 9141013C */
l_0202A898: ;
    cr_set_s(cr, xer_so, 0, (int32_t)r0, 2); /* 0202A898: 2C000002 */
    if (!cr[2]) { goto l_0202A9C4; } /* 0202A89C: 40820128 */
    cr_set_u(cr, xer_so, 0, r0, 0x0001u); /* 0202A8A0: 28000001 */
    if (cr[0]) { goto l_0202A9C4; } /* 0202A8A4: 41800120 */
    if (cr[2]) { goto l_0202A8C8; } /* 0202A8A8: 41820020 */
    cr_set_u(cr, xer_so, 0, r0, 0x0003u); /* 0202A8AC: 28000003 */
    if (cr[0]) { goto l_0202A8F4; } /* 0202A8B0: 41800044 */
    if (cr[2]) { goto l_0202A914; } /* 0202A8B4: 41820060 */
    r8 = 0u + 0x02030000u; /* 0202A8B8: 3D000203 */
    r8 = r8 + 0xFFFFB7C4u; /* 0202A8BC: 3908B7C4 */
    g_st32(sp + 0x00000144u, r8); /* 0202A8C0: 91010144 */
    goto l_0202A9D0; /* 0202A8C4: 4800010C */
l_0202A8C8: ;
    r12 = g_ld32(r31 + 0x00000004u); /* 0202A8C8: 819F0004 */
    r0 = g_ld32(sp + 0x0000013Cu); /* 0202A8CC: 8001013C */
    r4 = r12 ^ r0; /* 0202A8D0: 7D840278 */
    r5 = r4 ? (uint32_t)__builtin_clz(r4) : 32; /* 0202A8D4: 7C850034 */
    r0 = rotl32(r5, 27) & 0x07FFFFFFu; cr0_rc(cr, xer_so, r0); /* 0202A8D8: 54A0D97F */
    if (cr[2]) { goto l_0202A9B0; } /* 0202A8DC: 418200D4 */
l_0202A8E0: ;
    r3 = g_ld32(r30 + 0x00000000u); /* 0202A8E0: 807E0000 */
    r4 = r31; /* 0202A8E4: 7FE4FB78 */
    r5 = 0u + 0x00000013u; /* 0202A8E8: 38A00013 */
    r3 = decomp::call<u32>(0x02028898u, r3, r4, r5, r6, r7, r8, r9, r10); /* 0202A8EC: 4BFFDFAD */
    goto l_0202AD80; /* 0202A8F0: 48000490 */
l_0202A8F4: ;
    r0 = 0u + 0x02030000u; /* 0202A8F4: 3C000203 */
    r6 = g_ld32(r31 + 0x00000004u); /* 0202A8F8: 80DF0004 */
    { uint64_t t = (uint64_t)r0 + 0xFFFFB770u; r0 = (uint32_t)t; xer_so = (uint8_t)(t >> 32); } /* 0202A8FC: 3000B770 */
    r8 = r6 ^ r0; /* 0202A900: 7CC80278 */
    r9 = r8 ? (uint32_t)__builtin_clz(r8) : 32; /* 0202A904: 7D090034 */
    r0 = rotl32(r9, 27) & 0x07FFFFFFu; cr0_rc(cr, xer_so, r0); /* 0202A908: 5520D97F */
    if (!cr[2]) { goto l_0202A8E0; } /* 0202A90C: 4082FFD4 */
    goto l_0202A9B0; /* 0202A910: 480000A0 */
l_0202A914: ;
    r12 = g_ld32(r31 + 0x00000004u); /* 0202A914: 819F0004 */
    g_st32(sp + 0x000000CCu, r29); /* 0202A918: 93A100CC */
    g_st32(sp + 0x00000058u, r12); /* 0202A91C: 91810058 */
    r0 = g_ld32(sp + 0x0000013Cu); /* 0202A920: 8001013C */
    g_st32(sp + 0x0000005Cu, r29); /* 0202A924: 93A1005C */
    r3 = sp + 0x00000058u; /* 0202A928: 38610058 */
    g_st32(sp + 0x000000C8u, r0); /* 0202A92C: 900100C8 */
    r3 = decomp::call<u32>(0x0202B314u, r3, r4, r5, r6, r7, r8, r9, r10); /* 0202A930: 480009E5 */
    r10 = g_ld32(sp + 0x0000005Cu); /* 0202A934: 8141005C */
    r0 = g_ld32(r10 + 0x00000014u); /* 0202A938: 800A0014 */
    ctr = r0; /* 0202A93C: 7C0903A6 */
    r3 = sp + 0x00000058u; /* 0202A940: 38610058 */
    decomp::call<void>(ctr, reinterpret_cast<void*>(static_cast<uintptr_t>(r3))); r3 = decomp::guest_gpr(3); /* 0202A944: 4E800421 */
    r12 = g_ld32(sp + 0x000000CCu); /* 0202A948: 818100CC */
    r4 = g_ld32(r12 + 0x00000014u); /* 0202A94C: 808C0014 */
    ctr = r4; /* 0202A950: 7C8903A6 */
    r26 = g_ld32(sp + 0x00000058u); /* 0202A954: 83410058 */
    r3 = sp + 0x000000C8u; /* 0202A958: 386100C8 */
    decomp::call<void>(ctr, reinterpret_cast<void*>(static_cast<uintptr_t>(r3))); r3 = decomp::guest_gpr(3); /* 0202A95C: 4E800421 */
    r5 = g_ld32(sp + 0x000000C8u); /* 0202A960: 80A100C8 */
    cr_set_u(cr, xer_so, 0, r26, r5); /* 0202A964: 7C1A2840 */
    if (!cr[2]) { goto l_0202A974; } /* 0202A968: 4082000C */
l_0202A96C: ;
    r0 = 0u + 0x00000001u; /* 0202A96C: 38000001 */
    goto l_0202A9A8; /* 0202A970: 48000038 */
l_0202A974: ;
    r10 = g_ld32(sp + 0x000000C8u); /* 0202A974: 814100C8 */
    ctr = r28; /* 0202A978: 7F8903A6 */
    r9 = g_ld32(sp + 0x00000058u); /* 0202A97C: 81210058 */
    r10 = r10 + 0xFFFFFFFFu; /* 0202A980: 394AFFFF */
l_0202A984: ;
    r11 = g_ld8(r9 + 0x00000000u); /* 0202A984: 89690000 */
    { uint32_t ea = r10 + 0x00000001u; r6 = g_ld8(ea); r10 = ea; } /* 0202A988: 8CCA0001 */
    cr_set_u(cr, xer_so, 0, r11, r6); /* 0202A98C: 7C0B3040 */
    if (!cr[2]) { goto l_0202A9A4; } /* 0202A990: 40820014 */
    cr_set_s(cr, xer_so, 0, (int32_t)r11, 0); /* 0202A994: 2C0B0000 */
    if (cr[2]) { goto l_0202A96C; } /* 0202A998: 4182FFD4 */
    r9 = r9 + 0x00000001u; /* 0202A99C: 39290001 */
    ctr--; if (ctr != 0) { goto l_0202A984; } /* 0202A9A0: 4200FFE4 */
l_0202A9A4: ;
    r0 = 0u + 0x00000000u; /* 0202A9A4: 38000000 */
l_0202A9A8: ;
    cr_set_s(cr, xer_so, 0, (int32_t)r0, 0); /* 0202A9A8: 2C000000 */
    if (!cr[2]) { goto l_0202A8E0; } /* 0202A9AC: 4082FF34 */
l_0202A9B0: ;
    r8 = 0u + 0x02030000u; /* 0202A9B0: 3D000203 */
    r0 = g_ld32(r31 + 0x00000000u); /* 0202A9B4: 801F0000 */
    r8 = r8 + 0xFFFFB7C4u; /* 0202A9B8: 3908B7C4 */
    g_st32(sp + 0x00000144u, r8); /* 0202A9BC: 91010144 */
    goto l_0202A9D0; /* 0202A9C0: 48000010 */
l_0202A9C4: ;
    r8 = 0u + 0x02030000u; /* 0202A9C4: 3D000203 */
    r8 = r8 + 0xFFFFB7C4u; /* 0202A9C8: 3908B7C4 */
    g_st32(sp + 0x00000144u, r8); /* 0202A9CC: 91010144 */
l_0202A9D0: ;
    cr_set_s(cr, xer_so, 0, (int32_t)r0, 2); /* 0202A9D0: 2C000002 */
    if (!cr[2]) { goto l_0202AAFC; } /* 0202A9D4: 40820128 */
    cr_set_u(cr, xer_so, 0, r0, 0x0001u); /* 0202A9D8: 28000001 */
    if (cr[0]) { goto l_0202AAFC; } /* 0202A9DC: 41800120 */
    if (cr[2]) { goto l_0202AA00; } /* 0202A9E0: 41820020 */
    cr_set_u(cr, xer_so, 0, r0, 0x0003u); /* 0202A9E4: 28000003 */
    if (cr[0]) { goto l_0202AA2C; } /* 0202A9E8: 41800044 */
    if (cr[2]) { goto l_0202AA4C; } /* 0202A9EC: 41820060 */
    r5 = 0u + 0x02030000u; /* 0202A9F0: 3CA00203 */
    r5 = r5 + 0xFFFFB818u; /* 0202A9F4: 38A5B818 */
    g_st32(sp + 0x0000014Cu, r5); /* 0202A9F8: 90A1014C */
    goto l_0202AB08; /* 0202A9FC: 4800010C */
l_0202AA00: ;
    r10 = g_ld32(r31 + 0x00000004u); /* 0202AA00: 815F0004 */
    r11 = g_ld32(sp + 0x00000144u); /* 0202AA04: 81610144 */
    r0 = r10 ^ r11; /* 0202AA08: 7D405A78 */
    r0 = r0 ? (uint32_t)__builtin_clz(r0) : 32; /* 0202AA0C: 7C000034 */
    r12 = rotl32(r0, 27) & 0x07FFFFFFu; cr0_rc(cr, xer_so, r12); /* 0202AA10: 540CD97F */
    if (cr[2]) { goto l_0202AAE8; } /* 0202AA14: 418200D4 */
l_0202AA18: ;
    r3 = g_ld32(r30 + 0x00000000u); /* 0202AA18: 807E0000 */
    r4 = r31; /* 0202AA1C: 7FE4FB78 */
    r5 = 0u + 0x0000000Fu; /* 0202AA20: 38A0000F */
    r3 = decomp::call<u32>(0x02028898u, r3, r4, r5, r6, r7, r8, r9, r10); /* 0202AA24: 4BFFDE75 */
    goto l_0202AD80; /* 0202AA28: 48000358 */
l_0202AA2C: ;
    r5 = 0u + 0x02030000u; /* 0202AA2C: 3CA00203 */
    r4 = g_ld32(r31 + 0x00000004u); /* 0202AA30: 809F0004 */
    r5 = r5 + 0xFFFFB7C4u; /* 0202AA34: 38A5B7C4 */
    r6 = r4 ^ r5; /* 0202AA38: 7C862A78 */
    r7 = r6 ? (uint32_t)__builtin_clz(r6) : 32; /* 0202AA3C: 7CC70034 */
    r12 = rotl32(r7, 27) & 0x07FFFFFFu; cr0_rc(cr, xer_so, r12); /* 0202AA40: 54ECD97F */
    if (!cr[2]) { goto l_0202AA18; } /* 0202AA44: 4082FFD4 */
    goto l_0202AAE8; /* 0202AA48: 480000A0 */
l_0202AA4C: ;
    r4 = g_ld32(r31 + 0x00000004u); /* 0202AA4C: 809F0004 */
    g_st32(sp + 0x000000D4u, r29); /* 0202AA50: 93A100D4 */
    g_st32(sp + 0x00000060u, r4); /* 0202AA54: 90810060 */
    r0 = g_ld32(sp + 0x00000144u); /* 0202AA58: 80010144 */
    g_st32(sp + 0x00000064u, r29); /* 0202AA5C: 93A10064 */
    r3 = sp + 0x00000060u; /* 0202AA60: 38610060 */
    g_st32(sp + 0x000000D0u, r0); /* 0202AA64: 900100D0 */
    r3 = decomp::call<u32>(0x0202B314u, r3, r4, r5, r6, r7, r8, r9, r10); /* 0202AA68: 480008AD */
    r8 = g_ld32(sp + 0x00000064u); /* 0202AA6C: 81010064 */
    r9 = g_ld32(r8 + 0x00000014u); /* 0202AA70: 81280014 */
    ctr = r9; /* 0202AA74: 7D2903A6 */
    r3 = sp + 0x00000060u; /* 0202AA78: 38610060 */
    decomp::call<void>(ctr, reinterpret_cast<void*>(static_cast<uintptr_t>(r3))); r3 = decomp::guest_gpr(3); /* 0202AA7C: 4E800421 */
    r10 = g_ld32(sp + 0x000000D4u); /* 0202AA80: 814100D4 */
    r11 = g_ld32(r10 + 0x00000014u); /* 0202AA84: 816A0014 */
    ctr = r11; /* 0202AA88: 7D6903A6 */
    r26 = g_ld32(sp + 0x00000060u); /* 0202AA8C: 83410060 */
    r3 = sp + 0x000000D0u; /* 0202AA90: 386100D0 */
    decomp::call<void>(ctr, reinterpret_cast<void*>(static_cast<uintptr_t>(r3))); r3 = decomp::guest_gpr(3); /* 0202AA94: 4E800421 */
    r12 = g_ld32(sp + 0x000000D0u); /* 0202AA98: 818100D0 */
    cr_set_u(cr, xer_so, 0, r26, r12); /* 0202AA9C: 7C1A6040 */
    if (!cr[2]) { goto l_0202AAAC; } /* 0202AAA0: 4082000C */
l_0202AAA4: ;
    r12 = 0u + 0x00000001u; /* 0202AAA4: 39800001 */
    goto l_0202AAE0; /* 0202AAA8: 48000038 */
l_0202AAAC: ;
    r8 = g_ld32(sp + 0x000000D0u); /* 0202AAAC: 810100D0 */
    ctr = r28; /* 0202AAB0: 7F8903A6 */
    r7 = g_ld32(sp + 0x00000060u); /* 0202AAB4: 80E10060 */
    r8 = r8 + 0xFFFFFFFFu; /* 0202AAB8: 3908FFFF */
l_0202AABC: ;
    r12 = g_ld8(r7 + 0x00000000u); /* 0202AABC: 89870000 */
    { uint32_t ea = r8 + 0x00000001u; r0 = g_ld8(ea); r8 = ea; } /* 0202AAC0: 8C080001 */
    cr_set_u(cr, xer_so, 0, r12, r0); /* 0202AAC4: 7C0C0040 */
    if (!cr[2]) { goto l_0202AADC; } /* 0202AAC8: 40820014 */
    cr_set_s(cr, xer_so, 0, (int32_t)r12, 0); /* 0202AACC: 2C0C0000 */
    if (cr[2]) { goto l_0202AAA4; } /* 0202AAD0: 4182FFD4 */
    r7 = r7 + 0x00000001u; /* 0202AAD4: 38E70001 */
    ctr--; if (ctr != 0) { goto l_0202AABC; } /* 0202AAD8: 4200FFE4 */
l_0202AADC: ;
    r12 = 0u + 0x00000000u; /* 0202AADC: 39800000 */
l_0202AAE0: ;
    cr_set_s(cr, xer_so, 0, (int32_t)r12, 0); /* 0202AAE0: 2C0C0000 */
    if (!cr[2]) { goto l_0202AA18; } /* 0202AAE4: 4082FF34 */
l_0202AAE8: ;
    r5 = 0u + 0x02030000u; /* 0202AAE8: 3CA00203 */
    r0 = g_ld32(r31 + 0x00000000u); /* 0202AAEC: 801F0000 */
    r5 = r5 + 0xFFFFB818u; /* 0202AAF0: 38A5B818 */
    g_st32(sp + 0x0000014Cu, r5); /* 0202AAF4: 90A1014C */
    goto l_0202AB08; /* 0202AAF8: 48000010 */
l_0202AAFC: ;
    r5 = 0u + 0x02030000u; /* 0202AAFC: 3CA00203 */
    r5 = r5 + 0xFFFFB818u; /* 0202AB00: 38A5B818 */
    g_st32(sp + 0x0000014Cu, r5); /* 0202AB04: 90A1014C */
l_0202AB08: ;
    cr_set_s(cr, xer_so, 0, (int32_t)r0, 2); /* 0202AB08: 2C000002 */
    if (!cr[2]) { goto l_0202AC34; } /* 0202AB0C: 40820128 */
    cr_set_u(cr, xer_so, 0, r0, 0x0001u); /* 0202AB10: 28000001 */
    if (cr[0]) { goto l_0202AC34; } /* 0202AB14: 41800120 */
    if (cr[2]) { goto l_0202AB38; } /* 0202AB18: 41820020 */
    cr_set_u(cr, xer_so, 0, r0, 0x0003u); /* 0202AB1C: 28000003 */
    if (cr[0]) { goto l_0202AB64; } /* 0202AB20: 41800044 */
    if (cr[2]) { goto l_0202AB84; } /* 0202AB24: 41820060 */
    r12 = 0u + 0x02030000u; /* 0202AB28: 3D800203 */
    r12 = r12 + 0xFFFFB86Cu; /* 0202AB2C: 398CB86C */
    g_st32(sp + 0x00000154u, r12); /* 0202AB30: 91810154 */
    goto l_0202AC40; /* 0202AB34: 4800010C */
l_0202AB38: ;
    r7 = g_ld32(r31 + 0x00000004u); /* 0202AB38: 80FF0004 */
    r8 = g_ld32(sp + 0x0000014Cu); /* 0202AB3C: 8101014C */
    r0 = r7 ^ r8; /* 0202AB40: 7CE04278 */
    r10 = r0 ? (uint32_t)__builtin_clz(r0) : 32; /* 0202AB44: 7C0A0034 */
    r10 = rotl32(r10, 27) & 0x07FFFFFFu; cr0_rc(cr, xer_so, r10); /* 0202AB48: 554AD97F */
    if (cr[2]) { goto l_0202AC20; } /* 0202AB4C: 418200D4 */
l_0202AB50: ;
    r3 = g_ld32(r30 + 0x00000000u); /* 0202AB50: 807E0000 */
    r4 = r31; /* 0202AB54: 7FE4FB78 */
    r5 = 0u + 0x0000001Cu; /* 0202AB58: 38A0001C */
    r3 = decomp::call<u32>(0x02028898u, r3, r4, r5, r6, r7, r8, r9, r10); /* 0202AB5C: 4BFFDD3D */
    goto l_0202AD80; /* 0202AB60: 48000220 */
l_0202AB64: ;
    r12 = 0u + 0x02030000u; /* 0202AB64: 3D800203 */
    r11 = g_ld32(r31 + 0x00000004u); /* 0202AB68: 817F0004 */
    r12 = r12 + 0xFFFFB818u; /* 0202AB6C: 398CB818 */
    r0 = r11 ^ r12; /* 0202AB70: 7D606278 */
    r4 = r0 ? (uint32_t)__builtin_clz(r0) : 32; /* 0202AB74: 7C040034 */
    r10 = rotl32(r4, 27) & 0x07FFFFFFu; cr0_rc(cr, xer_so, r10); /* 0202AB78: 548AD97F */
    if (!cr[2]) { goto l_0202AB50; } /* 0202AB7C: 4082FFD4 */
    goto l_0202AC20; /* 0202AB80: 480000A0 */
l_0202AB84: ;
    r6 = g_ld32(r31 + 0x00000004u); /* 0202AB84: 80DF0004 */
    g_st32(sp + 0x000000DCu, r29); /* 0202AB88: 93A100DC */
    g_st32(sp + 0x00000068u, r6); /* 0202AB8C: 90C10068 */
    r0 = g_ld32(sp + 0x0000014Cu); /* 0202AB90: 8001014C */
    g_st32(sp + 0x0000006Cu, r29); /* 0202AB94: 93A1006C */
    r3 = sp + 0x00000068u; /* 0202AB98: 38610068 */
    g_st32(sp + 0x000000D8u, r0); /* 0202AB9C: 900100D8 */
    r3 = decomp::call<u32>(0x0202B314u, r3, r4, r5, r6, r7, r8, r9, r10); /* 0202ABA0: 48000775 */
    r5 = g_ld32(sp + 0x0000006Cu); /* 0202ABA4: 80A1006C */
    r6 = g_ld32(r5 + 0x00000014u); /* 0202ABA8: 80C50014 */
    ctr = r6; /* 0202ABAC: 7CC903A6 */
    r3 = sp + 0x00000068u; /* 0202ABB0: 38610068 */
    decomp::call<void>(ctr, reinterpret_cast<void*>(static_cast<uintptr_t>(r3))); r3 = decomp::guest_gpr(3); /* 0202ABB4: 4E800421 */
    r7 = g_ld32(sp + 0x000000DCu); /* 0202ABB8: 80E100DC */
    r8 = g_ld32(r7 + 0x00000014u); /* 0202ABBC: 81070014 */
    ctr = r8; /* 0202ABC0: 7D0903A6 */
    r26 = g_ld32(sp + 0x00000068u); /* 0202ABC4: 83410068 */
    r3 = sp + 0x000000D8u; /* 0202ABC8: 386100D8 */
    decomp::call<void>(ctr, reinterpret_cast<void*>(static_cast<uintptr_t>(r3))); r3 = decomp::guest_gpr(3); /* 0202ABCC: 4E800421 */
    r9 = g_ld32(sp + 0x000000D8u); /* 0202ABD0: 812100D8 */
    cr_set_u(cr, xer_so, 0, r26, r9); /* 0202ABD4: 7C1A4840 */
    if (!cr[2]) { goto l_0202ABE4; } /* 0202ABD8: 4082000C */
l_0202ABDC: ;
    r10 = 0u + 0x00000001u; /* 0202ABDC: 39400001 */
    goto l_0202AC18; /* 0202ABE0: 48000038 */
l_0202ABE4: ;
    r6 = g_ld32(sp + 0x000000D8u); /* 0202ABE4: 80C100D8 */
    ctr = r28; /* 0202ABE8: 7F8903A6 */
    r5 = g_ld32(sp + 0x00000068u); /* 0202ABEC: 80A10068 */
    r6 = r6 + 0xFFFFFFFFu; /* 0202ABF0: 38C6FFFF */
l_0202ABF4: ;
    r0 = g_ld8(r5 + 0x00000000u); /* 0202ABF4: 88050000 */
    { uint32_t ea = r6 + 0x00000001u; r10 = g_ld8(ea); r6 = ea; } /* 0202ABF8: 8D460001 */
    cr_set_u(cr, xer_so, 0, r0, r10); /* 0202ABFC: 7C005040 */
    if (!cr[2]) { goto l_0202AC14; } /* 0202AC00: 40820014 */
    cr_set_s(cr, xer_so, 0, (int32_t)r0, 0); /* 0202AC04: 2C000000 */
    if (cr[2]) { goto l_0202ABDC; } /* 0202AC08: 4182FFD4 */
    r5 = r5 + 0x00000001u; /* 0202AC0C: 38A50001 */
    ctr--; if (ctr != 0) { goto l_0202ABF4; } /* 0202AC10: 4200FFE4 */
l_0202AC14: ;
    r10 = 0u + 0x00000000u; /* 0202AC14: 39400000 */
l_0202AC18: ;
    cr_set_s(cr, xer_so, 0, (int32_t)r10, 0); /* 0202AC18: 2C0A0000 */
    if (!cr[2]) { goto l_0202AB50; } /* 0202AC1C: 4082FF34 */
l_0202AC20: ;
    r12 = 0u + 0x02030000u; /* 0202AC20: 3D800203 */
    r0 = g_ld32(r31 + 0x00000000u); /* 0202AC24: 801F0000 */
    r12 = r12 + 0xFFFFB86Cu; /* 0202AC28: 398CB86C */
    g_st32(sp + 0x00000154u, r12); /* 0202AC2C: 91810154 */
    goto l_0202AC40; /* 0202AC30: 48000010 */
l_0202AC34: ;
    r12 = 0u + 0x02030000u; /* 0202AC34: 3D800203 */
    r12 = r12 + 0xFFFFB86Cu; /* 0202AC38: 398CB86C */
    g_st32(sp + 0x00000154u, r12); /* 0202AC3C: 91810154 */
l_0202AC40: ;
    cr_set_s(cr, xer_so, 0, (int32_t)r0, 2); /* 0202AC40: 2C000002 */
    if (!cr[2]) { goto l_0202AD70; } /* 0202AC44: 4082012C */
    cr_set_u(cr, xer_so, 0, r0, 0x0001u); /* 0202AC48: 28000001 */
    if (cr[0]) { goto l_0202AD70; } /* 0202AC4C: 41800124 */
    if (cr[2]) { goto l_0202AC68; } /* 0202AC50: 41820018 */
    cr_set_u(cr, xer_so, 0, r0, 0x0003u); /* 0202AC54: 28000003 */
    if (cr[0]) { goto l_0202AC84; } /* 0202AC58: 4180002C */
    if (cr[2]) { goto l_0202ACA4; } /* 0202AC5C: 41820048 */
    r5 = 0u + 0x00000004u; /* 0202AC60: 38A00004 */
    goto l_0202AD74; /* 0202AC64: 48000110 */
l_0202AC68: ;
    r4 = g_ld32(r31 + 0x00000004u); /* 0202AC68: 809F0004 */
    r5 = g_ld32(sp + 0x00000154u); /* 0202AC6C: 80A10154 */
    r0 = r4 ^ r5; /* 0202AC70: 7C802A78 */
    r7 = r0 ? (uint32_t)__builtin_clz(r0) : 32; /* 0202AC74: 7C070034 */
    r5 = rotl32(r7, 27) & 0x07FFFFFFu; cr0_rc(cr, xer_so, r5); /* 0202AC78: 54E5D97F */
    if (!cr[2]) { goto l_0202AD40; } /* 0202AC7C: 408200C4 */
    goto l_0202AD70; /* 0202AC80: 480000F0 */
l_0202AC84: ;
    r9 = 0u + 0x02030000u; /* 0202AC84: 3D200203 */
    r8 = g_ld32(r31 + 0x00000004u); /* 0202AC88: 811F0004 */
    r9 = r9 + 0xFFFFB86Cu; /* 0202AC8C: 3929B86C */
    r10 = r8 ^ r9; /* 0202AC90: 7D0A4A78 */
    r11 = r10 ? (uint32_t)__builtin_clz(r10) : 32; /* 0202AC94: 7D4B0034 */
    r5 = rotl32(r11, 27) & 0x07FFFFFFu; cr0_rc(cr, xer_so, r5); /* 0202AC98: 5565D97F */
    if (!cr[2]) { goto l_0202AD40; } /* 0202AC9C: 408200A4 */
    goto l_0202AD70; /* 0202ACA0: 480000D0 */
l_0202ACA4: ;
    r8 = g_ld32(r31 + 0x00000004u); /* 0202ACA4: 811F0004 */
    g_st32(sp + 0x000000E4u, r29); /* 0202ACA8: 93A100E4 */
    g_st32(sp + 0x00000070u, r8); /* 0202ACAC: 91010070 */
    r0 = g_ld32(sp + 0x00000154u); /* 0202ACB0: 80010154 */
    g_st32(sp + 0x00000074u, r29); /* 0202ACB4: 93A10074 */
    r3 = sp + 0x00000070u; /* 0202ACB8: 38610070 */
    g_st32(sp + 0x000000E0u, r0); /* 0202ACBC: 900100E0 */
    r3 = decomp::call<u32>(0x0202B314u, r3, r4, r5, r6, r7, r8, r9, r10); /* 0202ACC0: 48000655 */
    r12 = g_ld32(sp + 0x00000074u); /* 0202ACC4: 81810074 */
    r0 = g_ld32(r12 + 0x00000014u); /* 0202ACC8: 800C0014 */
    ctr = r0; /* 0202ACCC: 7C0903A6 */
    r3 = sp + 0x00000070u; /* 0202ACD0: 38610070 */
    decomp::call<void>(ctr, reinterpret_cast<void*>(static_cast<uintptr_t>(r3))); r3 = decomp::guest_gpr(3); /* 0202ACD4: 4E800421 */
    r4 = g_ld32(sp + 0x000000E4u); /* 0202ACD8: 808100E4 */
    r5 = g_ld32(r4 + 0x00000014u); /* 0202ACDC: 80A40014 */
    ctr = r5; /* 0202ACE0: 7CA903A6 */
    r29 = g_ld32(sp + 0x00000070u); /* 0202ACE4: 83A10070 */
    r3 = sp + 0x000000E0u; /* 0202ACE8: 386100E0 */
    decomp::call<void>(ctr, reinterpret_cast<void*>(static_cast<uintptr_t>(r3))); r3 = decomp::guest_gpr(3); /* 0202ACEC: 4E800421 */
    r6 = g_ld32(sp + 0x000000E0u); /* 0202ACF0: 80C100E0 */
    cr_set_u(cr, xer_so, 0, r29, r6); /* 0202ACF4: 7C1D3040 */
    if (!cr[2]) { goto l_0202AD04; } /* 0202ACF8: 4082000C */
l_0202ACFC: ;
    r5 = 0u + 0x00000001u; /* 0202ACFC: 38A00001 */
    goto l_0202AD38; /* 0202AD00: 48000038 */
l_0202AD04: ;
    r12 = g_ld32(sp + 0x000000E0u); /* 0202AD04: 818100E0 */
    ctr = r28; /* 0202AD08: 7F8903A6 */
    r11 = g_ld32(sp + 0x00000070u); /* 0202AD0C: 81610070 */
    r12 = r12 + 0xFFFFFFFFu; /* 0202AD10: 398CFFFF */
l_0202AD14: ;
    r4 = g_ld8(r11 + 0x00000000u); /* 0202AD14: 888B0000 */
    { uint32_t ea = r12 + 0x00000001u; r7 = g_ld8(ea); r12 = ea; } /* 0202AD18: 8CEC0001 */
    cr_set_u(cr, xer_so, 0, r4, r7); /* 0202AD1C: 7C043840 */
    if (!cr[2]) { goto l_0202AD34; } /* 0202AD20: 40820014 */
    cr_set_s(cr, xer_so, 0, (int32_t)r4, 0); /* 0202AD24: 2C040000 */
    if (cr[2]) { goto l_0202ACFC; } /* 0202AD28: 4182FFD4 */
    r11 = r11 + 0x00000001u; /* 0202AD2C: 396B0001 */
    ctr--; if (ctr != 0) { goto l_0202AD14; } /* 0202AD30: 4200FFE4 */
l_0202AD34: ;
    r5 = 0u + 0x00000000u; /* 0202AD34: 38A00000 */
l_0202AD38: ;
    cr_set_s(cr, xer_so, 0, (int32_t)r5, 0); /* 0202AD38: 2C050000 */
    if (cr[2]) { goto l_0202AD70; } /* 0202AD3C: 41820034 */
l_0202AD40: ;
    r9 = g_ld32(r27 + 0x00007D7Cu); /* 0202AD40: 813B7D7C */
    r0 = g_ld8(r9 + 0x0000019Fu); /* 0202AD44: 8809019F */
    cr_set_u(cr, xer_so, 0, r0, 0x0008u); /* 0202AD48: 28000008 */
    if (!cr[1]) { goto l_0202AD54; } /* 0202AD4C: 40810008 */
    r0 = 0u + 0x00000008u; /* 0202AD50: 38000008 */
l_0202AD54: ;
    r10 = rotl32(r0, 2) & 0xFFFFFFFCu; /* 0202AD54: 540A103A */
    r3 = g_ld32(r30 + 0x00000000u); /* 0202AD58: 807E0000 */
    r12 = r10 + 0x10000000u; /* 0202AD5C: 3D8A1000 */
    r5 = g_ld32(r12 + 0x00004FE4u); /* 0202AD60: 80AC4FE4 */
    r4 = r31; /* 0202AD64: 7FE4FB78 */
    r3 = decomp::call<u32>(0x02028898u, r3, r4, r5, r6, r7, r8, r9, r10); /* 0202AD68: 4BFFDB31 */
    goto l_0202AD80; /* 0202AD6C: 48000014 */
l_0202AD70: ;
    r5 = 0u + 0x00000004u; /* 0202AD70: 38A00004 */
l_0202AD74: ;
    r3 = g_ld32(r30 + 0x00000000u); /* 0202AD74: 807E0000 */
    r4 = r31; /* 0202AD78: 7FE4FB78 */
    r3 = decomp::call<u32>(0x02028898u, r3, r4, r5, r6, r7, r8, r9, r10); /* 0202AD7C: 4BFFDB1D */
l_0202AD80: ;
    { uint32_t ea = sp + 0x00000158u; r26 = g_ld32(ea + 0); r27 = g_ld32(ea + 4); r28 = g_ld32(ea + 8); r29 = g_ld32(ea + 12); r30 = g_ld32(ea + 16); r31 = g_ld32(ea + 20); } /* 0202AD80: BB410158 */
    r0 = g_ld32(sp + 0x00000174u); /* 0202AD84: 80010174 */
    /* mtlr */
    sp = sp + 0x00000170u; /* 0202AD8C: 38210170 */
    return; /* 0202AD90: 4E800020 */
}
