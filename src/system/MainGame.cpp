#include <system/MainGame.h>

#include <initializer_list>
#include <utility>

namespace {

constexpr uintptr_t kMainGameInstanceEa = 0x101E7D7Cu;
constexpr uintptr_t kMainGameStatePtrEa = 0x101E7D58u;
constexpr uintptr_t kFieldGameInstanceEa = 0x101D1604u;
constexpr uintptr_t kFieldGameCallbackEa = 0x101D1874u;
constexpr uintptr_t kDefaultMainGameSpawnFloatsEa = 0x105F4DA0u;

u8 guest_load8(uintptr_t ea)
{
    return *reinterpret_cast<const u8*>(ea);
}

u8 ppc_nonzero_byte_to_bool(u8 value)
{
    return value == 0 ? 0 : 1;
}

void sync_reset_main_game_ppc_regs(uintptr_t game, std::initializer_list<std::pair<int, u32>> extra = {})
{
    Cpu* cpu = vm_cpu();
    if (cpu == nullptr)
        return;
    cpu->r[29] = 0;
    cpu->r[31] = static_cast<u32>(game);
    for (const auto& [index, value] : extra)
        cpu->r[static_cast<size_t>(index)] = value;
}

}  // namespace

// Address: 0x029CF2D0
void resetMainGameRunState()
{
    uintptr_t game = static_cast<uintptr_t>(decomp::be32(kMainGameInstanceEa));
    // Match the 0x40-byte stack frame at 0x029CF2D0 for stack-backed Mii argument blocks.
    uintptr_t sp = decomp::guest_gpr(1) - 0x40u;
    uintptr_t personal = game + 0x21DF8u;
    const u32 zero = 0;
    const u32 minus_one = 0xFFFFFFFFu;

    decomp::be32(game + 0x19Cu) = zero;
    decomp::be32(game + 0x1A0u) = zero;
    decomp::be32(game + 0x1A4u) = minus_one;
    decomp::be32(game + 0x1BCu) = zero;

    decomp::be32(sp + 8u) = minus_one;
    decomp::be32(sp + 0x10u) = minus_one;
    decomp::be32(sp + 0xCu) = minus_one;
    sync_reset_main_game_ppc_regs(game, {{10, minus_one}});
    decomp::call<void>(0x021F54D0u, reinterpret_cast<void*>(game + 0x1D4u),
                       reinterpret_cast<void*>(sp + 8u));

    const u8 new_game_flag_byte = guest_load8(game + 0x78u);
    if (new_game_flag_byte == 0)
        *reinterpret_cast<u8*>(game + 0x78u) = 1;
    sync_reset_main_game_ppc_regs(game, {{10, new_game_flag_byte}});

    decomp::call<void>(0x024BBBD4u, reinterpret_cast<void*>(game + 0x31Cu));
    decomp::call<void>(0x024CD7ECu, reinterpret_cast<void*>(game + 0x34u));

    for (u32 i = 0; i < 12u; ++i)
        *reinterpret_cast<u8*>(game + 0x858u + i) =
            guest_load8(kDefaultMainGameSpawnFloatsEa + i);

    uintptr_t challenge_bytes = game + 0x180B8u;
    for (u32 idx = 0; idx < 10u; ++idx)
        decomp::be32(challenge_bytes + idx * 4u) = 0x0Eu;

    decomp::be16(game + 0x208u) = static_cast<u16>(zero);
    *reinterpret_cast<u8*>(game + 0x20Au) = static_cast<u8>(zero);

  // OSBlockSet import; verify records imp_coreinit_OSBlockSet (0xF0D46869), not the PLT site (0x2B07418).
    sync_reset_main_game_ppc_regs(
        game, {{5, 0x10u}, {6, 10u}, {8, static_cast<u32>(challenge_bytes + 0x24u)}, {9, 0u}});
    decomp::call<void>(0xF0D46869u, reinterpret_cast<void*>(game + 0x64u), reinterpret_cast<void*>(zero),
                       static_cast<u32>(0x10u));

    decomp::call<void>(0x021D6540u, reinterpret_cast<void*>(game + 0x3D8u));

    *reinterpret_cast<u8*>(game + 0x21DFCu) = static_cast<u8>(zero);
    decomp::call<void>(0x029CDD8Cu, reinterpret_cast<void*>(game), zero);

    *reinterpret_cast<u8*>(game + 0x82Du) = static_cast<u8>(zero);
    *reinterpret_cast<u8*>(game + 0x82Cu) = static_cast<u8>(zero);

    decomp::be32(sp + 0x10u) = minus_one;
    decomp::be32(sp + 8u) = minus_one;
    decomp::be32(sp + 0xCu) = minus_one;
    decomp::call<void>(0x021F54D0u, reinterpret_cast<void*>(game + 0x1C8u),
                       reinterpret_cast<void*>(sp + 8u));

    *reinterpret_cast<u8*>(personal + 8u) = static_cast<u8>(zero);
    *reinterpret_cast<u8*>(personal + 9u) = static_cast<u8>(zero);
    *reinterpret_cast<u8*>(personal + 6u) = static_cast<u8>(minus_one);
    *reinterpret_cast<u8*>(personal + 7u) = static_cast<u8>(minus_one);
    for (u32 idx = 0; idx < 7u; ++idx)
        *reinterpret_cast<u8*>(personal + 0x0Bu + idx) = static_cast<u8>(zero);

    sync_reset_main_game_ppc_regs(
        game, {{6, 7u}, {7, 0u}, {8, static_cast<u32>(personal + 6u)}, {9, 0u}});
    decomp::call<void>(0x029CDEE4u, reinterpret_cast<void*>(game), static_cast<u8>(zero),
                       static_cast<u8>(zero));

    decomp::be32(game + 0x218u) = zero;
    *reinterpret_cast<u8*>(personal + 0x16u) = static_cast<u8>(zero);
    *reinterpret_cast<u8*>(personal + 0x17u) = static_cast<u8>(zero);

    uintptr_t state_obj = static_cast<uintptr_t>(decomp::be32(kMainGameStatePtrEa));
    decomp::call<void>(0x029C8134u, reinterpret_cast<void*>(state_obj), zero);
    decomp::call<void>(0x029C816Cu, reinterpret_cast<void*>(state_obj), zero);

    *reinterpret_cast<u8*>(state_obj + 0xD0u) = static_cast<u8>(zero);
    sync_reset_main_game_ppc_regs(game, {{7, static_cast<u32>(state_obj)}});
    decomp::call<void>(0x029CD1E8u, reinterpret_cast<void*>(game));

    uintptr_t field_game = static_cast<uintptr_t>(decomp::be32(kFieldGameInstanceEa));
    decomp::call<void>(0x024C41A8u, reinterpret_cast<void*>(field_game + 0x1B8u));

    decomp::call<void>(0x029CDF24u, reinterpret_cast<void*>(game));
    decomp::call<void>(0x029CDF30u, reinterpret_cast<void*>(game));
    *reinterpret_cast<u8*>(game + 0x180E0u) = static_cast<u8>(zero);
    decomp::call<void>(0x029CD290u, reinterpret_cast<void*>(game));

    *reinterpret_cast<u8*>(game + 0x214u) = static_cast<u8>(zero);
    *reinterpret_cast<u8*>(game + 0x1F9u) = static_cast<u8>(zero);
    *reinterpret_cast<u8*>(personal + 0x1Cu) = static_cast<u8>(zero);
    decomp::be16(personal + 0x18u) = static_cast<u16>(zero);
    decomp::be32(game + 0x24u) = zero;
    decomp::be32(game + 0x20u) = 1u;
    decomp::be32(game + 0x1C0u) = zero;
    decomp::be32(game + 0x218u) = zero;
    sync_reset_main_game_ppc_regs(game, {{9, 1u}});
    decomp::call<void>(0x029CDD64u, reinterpret_cast<void*>(game), zero);

    decomp::be32(game + 0x1A8u) = minus_one;
    decomp::be32(game + 0x1F0u) = 6u;
    decomp::be32(game + 0x1ACu) = minus_one;
    *reinterpret_cast<u8*>(game + 0x1FFu) = static_cast<u8>(zero);
    *reinterpret_cast<u8*>(game + 0x1FEu) = static_cast<u8>(zero);
    decomp::be32(game + 0x1B4u) = minus_one;
    *reinterpret_cast<u8*>(game + 0x1FBu) = static_cast<u8>(zero);
    decomp::be32(game + 0x1B0u) = minus_one;
    *reinterpret_cast<u8*>(game + 0x1FCu) = static_cast<u8>(zero);
    *reinterpret_cast<u8*>(game + 0x1F8u) = static_cast<u8>(zero);
    decomp::be32(game + 0x1B8u) = minus_one;
    *reinterpret_cast<u8*>(game + 0x82Fu) = static_cast<u8>(zero);
    *reinterpret_cast<u8*>(game + 0x200u) = static_cast<u8>(zero);
    *reinterpret_cast<u8*>(game + 0x830u) = static_cast<u8>(zero);
    *reinterpret_cast<u8*>(game + 0x1FDu) = static_cast<u8>(zero);

    decomp::be32(sp + 0x20u) = minus_one;
    decomp::be32(sp + 0x24u) = minus_one;
    decomp::be32(sp + 0x28u) = minus_one;
    sync_reset_main_game_ppc_regs(game, {{6, 7u},
                                         {7, static_cast<u32>(state_obj)},
                                         {8, static_cast<u32>(personal + 6u)},
                                         {9, 1u},
                                         {10, 6u}});
    decomp::call<void>(0x021F54D0u, reinterpret_cast<void*>(game + 0x1E0u),
                       reinterpret_cast<void*>(sp + 0x20u));

    decomp::be32(game + 0x1ECu) = 6u;
    *reinterpret_cast<u8*>(personal + 5u) = static_cast<u8>(zero);
    decomp::call<void>(0x029CD22Cu, reinterpret_cast<void*>(game));

    *reinterpret_cast<u8*>(personal + 0x0Au) = static_cast<u8>(zero);
    decomp::be32(state_obj + 0xECu) = zero;
    decomp::be32(state_obj + 0xE8u) = zero;
    *reinterpret_cast<u8*>(personal + 2u) = static_cast<u8>(zero);
    *reinterpret_cast<u8*>(personal + 3u) = static_cast<u8>(zero);
    *reinterpret_cast<u8*>(game + 0x82Fu) = static_cast<u8>(zero);
    decomp::be32(game + 0x7Cu) = zero;
    *reinterpret_cast<u8*>(game + 0x82Eu) = static_cast<u8>(zero);
    decomp::be32(game + 0x18u) = zero;

    void* callback = reinterpret_cast<void*>(static_cast<uintptr_t>(decomp::be32(kFieldGameCallbackEa)));
    decomp::call<void>(0x024CD904u, callback);
}

// Address: 0x029CF590
void copySaveRecordIntoMainGame(u8* record_param)
{
    uintptr_t rec = reinterpret_cast<uintptr_t>(record_param);
    uintptr_t game = static_cast<uintptr_t>(decomp::be32(kMainGameInstanceEa));
    uintptr_t sp = decomp::guest_gpr(1);
    uintptr_t personal = game + 0x21DF8u;
    const u32 zero = 0;

    decomp::be32(game + 0x19Cu) = guest_load8(rec + 4u);
    decomp::be32(game + 0x1A0u) = guest_load8(rec + 5u);
    decomp::be32(game + 0x1A4u) = static_cast<u32>(decomp::call<s32>(0x029CF580u, guest_load8(rec + 6u)));
    decomp::be32(game + 0x1BCu) = guest_load8(rec + 4u);

    const u8 record_mii_b = guest_load8(rec + 7u);
    if (record_mii_b == 0xFFu)
    {
        decomp::be32(sp + 0x20u) = 0xFFFFFFFFu;
        decomp::be32(sp + 0x1Cu) = 0xFFFFFFFFu;
        decomp::be32(sp + 0x18u) = 0xFFFFFFFFu;
        decomp::call<void>(0x021F54D0u, reinterpret_cast<void*>(game + 0x1D4u),
                           reinterpret_cast<void*>(sp + 0x18u));
    }
    else
    {
        const s32 mapped_hi = decomp::call<s32>(0x029CF580u, guest_load8(rec + 9u));
        decomp::be32(sp + 0x20u) = static_cast<u32>(mapped_hi);
        decomp::be32(sp + 0x18u) = record_mii_b;
        decomp::be32(sp + 0x1Cu) = static_cast<u32>(decomp::call<s32>(0x029CF580u, guest_load8(rec + 8u)));
        decomp::call<void>(0x021F54D0u, reinterpret_cast<void*>(game + 0x1D4u),
                           reinterpret_cast<void*>(sp + 0x18u));
    }

    const u8 record_bit0 = static_cast<u8>(guest_load8(rec + 3u) & 1u);
    const u8 current_bit0 = guest_load8(game + 0x78u);
    if (current_bit0 != record_bit0)
        *reinterpret_cast<u8*>(game + 0x78u) = static_cast<u8>(current_bit0 ^ 1u);

    decomp::call<void>(0x024BBC48u, reinterpret_cast<void*>(game + 0x31Cu),
                       reinterpret_cast<void*>(rec + 0x6Bu));
    decomp::call<void>(0x024CD834u, reinterpret_cast<void*>(game + 0x34u),
                       reinterpret_cast<void*>(rec + 0x124u));

    decomp::bef32(game + 0x858u) = decomp::bef32(rec + 0x20u);
    decomp::bef32(game + 0x85Cu) = decomp::bef32(rec + 0x24u);
    decomp::bef32(game + 0x860u) = decomp::bef32(rec + 0x28u);

    uintptr_t challenge_bytes = game + 0x180B8u;
    for (u32 idx = 0; idx < 10u; ++idx)
        decomp::be32(challenge_bytes + idx * 4u) = guest_load8(rec + 0x14Du + idx);

    decomp::be16(game + 0x208u) = decomp::be16(rec + 0x1Cu);
    *reinterpret_cast<u8*>(game + 0x20Au) = ppc_nonzero_byte_to_bool(guest_load8(rec + 0x58u));

    decomp::call<void>(0x029CDD48u, reinterpret_cast<void*>(game), reinterpret_cast<void*>(rec + 0x34u));
    decomp::call<void>(0x021D6778u, reinterpret_cast<void*>(game + 0x3D8u), reinterpret_cast<void*>(rec + 0x157u));

    *reinterpret_cast<u8*>(game + 0x21DFCu) = guest_load8(rec + 0x1FCu);
    decomp::call<void>(0x029CDD8Cu, reinterpret_cast<void*>(game),
                       static_cast<u32>(decomp::be32(rec + 0x2Cu)));

    *reinterpret_cast<u8*>(game + 0x82Cu) = guest_load8(rec + 0x1Eu);
    *reinterpret_cast<u8*>(game + 0x82Du) = guest_load8(rec + 0x1Fu);

    const u8 player_mii_tag = guest_load8(rec + 0x46u);
    if (player_mii_tag == 0xFFu)
    {
        decomp::be32(sp + 0x20u) = 0xFFFFFFFFu;
        decomp::be32(sp + 0x1Cu) = 0xFFFFFFFFu;
        decomp::be32(sp + 0x18u) = 0xFFFFFFFFu;
        decomp::call<void>(0x021F54D0u, reinterpret_cast<void*>(game + 0x1C8u),
                           reinterpret_cast<void*>(sp + 0x18u));
    }
    else
    {
        const s32 mapped_a = decomp::call<s32>(0x029CF580u, guest_load8(rec + 0x48u));
        decomp::be32(sp + 0x20u) = static_cast<u32>(mapped_a);
        decomp::be32(sp + 0x18u) = player_mii_tag;
        decomp::be32(sp + 0x1Cu) = static_cast<u32>(decomp::call<s32>(0x029CF580u, guest_load8(rec + 0x47u)));
        decomp::call<void>(0x021F54D0u, reinterpret_cast<void*>(game + 0x1C8u),
                           reinterpret_cast<void*>(sp + 0x18u));
    }

    *reinterpret_cast<u8*>(personal + 6u) = guest_load8(rec + 0x49u);
    *reinterpret_cast<u8*>(personal + 7u) = guest_load8(rec + 0x4Au);
    *reinterpret_cast<u8*>(personal + 8u) = guest_load8(rec + 0x4Bu);
    *reinterpret_cast<u8*>(personal + 9u) = guest_load8(rec + 0x4Cu);
    for (u32 idx = 0; idx < 7u; ++idx)
        *reinterpret_cast<u8*>(personal + 0x0Bu + idx) = guest_load8(rec + 0x64u + idx);

    decomp::call<void>(0x029CDEE4u, reinterpret_cast<void*>(game), guest_load8(rec + 0x0Au),
                       guest_load8(rec + 0x0Bu));

    decomp::be32(game + 0x218u) = guest_load8(rec + 0x4Du);
    const u8 record_4f = guest_load8(rec + 0x4Fu);
    *reinterpret_cast<u8*>(personal + 0x16u) = static_cast<u8>(record_4f & 1u);
    *reinterpret_cast<u8*>(personal + 0x17u) = static_cast<u8>((record_4f >> 7) & 1u);

    const u8 record_50 = guest_load8(rec + 0x50u);
    uintptr_t state_obj = static_cast<uintptr_t>(decomp::be32(kMainGameStatePtrEa));
    decomp::call<void>(0x029C8134u, reinterpret_cast<void*>(state_obj),
                       static_cast<u32>(record_50 & 0x7Fu));
    decomp::call<void>(0x029C816Cu, reinterpret_cast<void*>(state_obj),
                       static_cast<u32>((record_50 >> 7) & 1u));

    *reinterpret_cast<u8*>(state_obj + 0xD0u) = ppc_nonzero_byte_to_bool(guest_load8(rec + 0x51u));
    *reinterpret_cast<u8*>(game + 0x20Bu) = guest_load8(rec + 0x52u);
    *reinterpret_cast<u8*>(game + 0x20Cu) = guest_load8(rec + 0x53u);
    *reinterpret_cast<u8*>(game + 0x180E0u) = ppc_nonzero_byte_to_bool(guest_load8(rec + 0x54u));
    *reinterpret_cast<u8*>(game + 0x20Du) = guest_load8(rec + 0x55u);
    decomp::be32(game + 0x210u) = guest_load8(rec + 0x56u);
    *reinterpret_cast<u8*>(game + 0x20Eu) = guest_load8(rec + 0x5Au);
    *reinterpret_cast<u8*>(game + 0x20Fu) = guest_load8(rec + 0x5Bu);
    *reinterpret_cast<u8*>(game + 0x214u) = ppc_nonzero_byte_to_bool(guest_load8(rec + 0x59u));
    *reinterpret_cast<u8*>(game + 0x1F9u) = ppc_nonzero_byte_to_bool(guest_load8(rec + 0x57u));

    for (u32 idx = 0; idx < 4u; ++idx)
    {
        *reinterpret_cast<u8*>(game + 0x824u + idx) = guest_load8(rec + 0x5Cu + idx);
        *reinterpret_cast<u8*>(game + 0x828u + idx) = guest_load8(rec + 0x60u + idx);
    }

    uintptr_t field_game =
        static_cast<uintptr_t>(decomp::be32(kFieldGameInstanceEa));
    decomp::call<void>(0x024C4658u, reinterpret_cast<void*>(field_game + 0x1B8u),
                       reinterpret_cast<void*>(rec + 0x1C4u));

    decomp::be16(personal + 0x18u) = decomp::be16(rec + 0x44u);
    decomp::be32(game + 0x20u) = 1u;
    decomp::be32(game + 0x1C0u) = zero;
    decomp::be32(game + 0x24u) = zero;
    decomp::call<void>(0x029CDD64u, reinterpret_cast<void*>(game), zero);

    const u32 minus_one = 0xFFFFFFFFu;
    *reinterpret_cast<u8*>(game + 0x1FFu) = static_cast<u8>(zero);
    decomp::be32(game + 0x1B8u) = minus_one;
    decomp::be32(game + 0x1F0u) = 6u;
    *reinterpret_cast<u8*>(game + 0x1FEu) = static_cast<u8>(zero);
    decomp::be32(game + 0x1B4u) = minus_one;
    *reinterpret_cast<u8*>(game + 0x1FCu) = static_cast<u8>(zero);
    *reinterpret_cast<u8*>(game + 0x1FDu) = static_cast<u8>(zero);
    *reinterpret_cast<u8*>(game + 0x830u) = static_cast<u8>(zero);
    decomp::be32(game + 0x1B0u) = minus_one;
    *reinterpret_cast<u8*>(game + 0x200u) = static_cast<u8>(zero);
    *reinterpret_cast<u8*>(game + 0x82Fu) = static_cast<u8>(zero);
    decomp::be32(game + 0x1A8u) = minus_one;
    *reinterpret_cast<u8*>(game + 0x82Eu) = static_cast<u8>(zero);
    *reinterpret_cast<u8*>(game + 0x1FBu) = static_cast<u8>(zero);
    *reinterpret_cast<u8*>(game + 0x1F8u) = static_cast<u8>(zero);
    decomp::be32(game + 0x1ACu) = minus_one;

    decomp::be32(sp + 0x1Cu) = static_cast<u32>(decomp::be32(game + 0x1A0u));
    decomp::be32(sp + 0x20u) = static_cast<u32>(decomp::be32(game + 0x1A4u));
    decomp::be32(sp + 0x18u) = static_cast<u32>(decomp::be32(game + 0x19Cu));
    decomp::call<void>(0x021F54D0u, reinterpret_cast<void*>(game + 0x1E0u),
                       reinterpret_cast<void*>(sp + 0x18u));

    decomp::be32(game + 0x1ECu) = 6u;
    *reinterpret_cast<u8*>(personal + 5u) = guest_load8(rec + 0x1FCu);
    decomp::call<void>(0x029CD22Cu, reinterpret_cast<void*>(game));

    *reinterpret_cast<u8*>(personal + 0x0Au) = static_cast<u8>(zero);
    *reinterpret_cast<u8*>(personal + 3u) = static_cast<u8>(zero);
    *reinterpret_cast<u8*>(personal + 2u) = static_cast<u8>(zero);
    *reinterpret_cast<u8*>(game + 0x82Eu) = static_cast<u8>(zero);
    *reinterpret_cast<u8*>(game + 0x82Fu) = static_cast<u8>(zero);

    void* callback = reinterpret_cast<void*>(static_cast<uintptr_t>(decomp::be32(kFieldGameCallbackEa)));
    decomp::call<void>(0x024CD904u, callback);
}