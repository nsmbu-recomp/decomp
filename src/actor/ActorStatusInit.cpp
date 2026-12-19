#include <actor/ActorStatus.h>

namespace {

constexpr u32 kSpawnXOff = 0x10u;
constexpr u32 kEnterGateByteOff = 0x14u;
constexpr u32 kWord18Off = 0x18u;
constexpr u32 kWord1COff = 0x1Cu;
constexpr u32 kWord20Off = 0x20u;
constexpr u32 kSlotTableAOff = 0x24u;
constexpr u32 kSlotTableBOff = 0x44u;
constexpr u32 kPairTableAOff = 0x64u;
constexpr u32 kPairTableBOff = 0x84u;
constexpr u32 kWordA4Off = 0xA4u;
constexpr u32 kWordA8Off = 0xA8u;
constexpr u32 kKuriboNumOff = 0xACu;
constexpr u32 kKakiboNumOff = 0xB0u;
constexpr u32 kByteTableB4Off = 0xB4u;
constexpr u32 kWordC0Off = 0xC0u;
constexpr u32 kWordC4Off = 0xC4u;
constexpr u32 kWordC8Off = 0xC8u;
constexpr u32 kWordCCOff = 0xCCu;
constexpr u32 kWordTableD0Off = 0xD0u;
constexpr u32 kWordE0Off = 0xE0u;
constexpr u32 kHalfE4Off = 0xE4u;
constexpr u32 kWordE8Off = 0xE8u;
constexpr u32 kWordECOff = 0xECu;
constexpr u32 kQuakeComboCountOff = 0xF0u;
constexpr u32 kWordF4Off = 0xF4u;
constexpr u32 kFloatF8Off = 0xF8u;
constexpr u32 kFloatFCOff = 0xFCu;
constexpr u32 kFloat100Off = 0x100u;
constexpr u32 kHalf104Off = 0x104u;
constexpr u32 kByte106Off = 0x106u;
constexpr u32 kByteTable107Off = 0x107u;
constexpr u32 kWord114Off = 0x114u;
constexpr u32 kWord118Off = 0x118u;
constexpr u32 kRecordTableOff = 0x11Cu;
constexpr u32 kFloat39COff = 0x39Cu;
constexpr u32 kByte3A0Off = 0x3A0u;
constexpr u32 kWord3A4Off = 0x3A4u;
constexpr u32 kByte3A8Off = 0x3A8u;
constexpr u32 kFloat3ACOff = 0x3ACu;
constexpr u32 kFloat3B0Off = 0x3B0u;
constexpr u32 kWord3B4Off = 0x3B4u;
constexpr u32 kWord3B8Off = 0x3B8u;
constexpr u32 kWord3BCOff = 0x3BCu;
constexpr u32 kWord3C0Off = 0x3C0u;
constexpr u32 kWord3C4Off = 0x3C4u;
constexpr u32 kListOff = 0x3C8u;
constexpr u32 kListFirstOff = 0x3CCu;
constexpr u32 kListCountOff = 0x3D0u;
constexpr u32 kListFreeHeadOff = 0x3D4u;
constexpr u32 kListNodePrevOff = 0x0u;
constexpr u32 kListNodeNextOff = 0x4u;
constexpr u32 kListNodeOwnerBack = 0x4u;
constexpr u32 kByteTable9E0Off = 0x9E0u;
constexpr u32 kByte9F0Off = 0x9F0u;

constexpr u32 kSlotCount = 8u;
constexpr u32 kPairCount = 4u;
constexpr u32 kByteTableCount = 10u;
constexpr u32 kRecordCount = 32u;
constexpr u32 kRecordBytes = 0x14u;
constexpr u32 kRecordWord0CValue = 0x100u;
constexpr u32 kByteTable9E0Count = 16u;

constexpr f32 kZeroFloat = 0.0f;
constexpr f32 kSpawnXReset = -8000.0f;
constexpr f32 kTimerReset = 10000.0f;

constexpr u32 kSub_0200B7E8 = 0x0200B7E8u;
constexpr u32 kListUnlink = 0x029F1A70u;
constexpr u32 kSub_0200BA58 = 0x0200BA58u;

u32 selfEa(const ActorStatus* self)
{
    return static_cast<u32>(reinterpret_cast<uintptr_t>(self));
}

void guestByte(u32 ea, u8 value)
{
    *reinterpret_cast<u8*>(static_cast<uintptr_t>(ea)) = value;
}

void* guestPtr(u32 ea)
{
    return reinterpret_cast<void*>(static_cast<uintptr_t>(ea));
}

}  // namespace

// Address: 0x0200BC34
void ActorStatus::initialize()
{
    const u32 self_ea = selfEa(this);

    decomp::be32(self_ea + kWord1COff) = 0u;
    decomp::bef32(self_ea + kFloat39COff) = kTimerReset;
    decomp::bef32(self_ea + kFloat3B0Off) = kZeroFloat;
    guestByte(self_ea + kEnterGateByteOff, 0u);
    guestByte(self_ea + kByte3A0Off, 0u);
    decomp::be32(self_ea + kWord3A4Off) = 0u;
    guestByte(self_ea + kByte3A8Off, 0xFFu);
    decomp::bef32(self_ea + kSpawnXOff) = kSpawnXReset;
    decomp::bef32(self_ea + kFloat3ACOff) = kZeroFloat;
    decomp::be32(self_ea + kWord18Off) = 0u;
    decomp::be32(self_ea + kWord20Off) = 0u;
    decomp::be32(self_ea + kWord3C4Off) = 0u;

    for (u32 i = 0; i < kSlotCount; ++i)
        decomp::be32(self_ea + kSlotTableAOff + i * 4u) = 0u;

    for (u32 i = 0; i < kSlotCount; ++i)
        decomp::be32(self_ea + kSlotTableBOff + i * 4u) = 0u;

    for (u32 i = 0; i < kPairCount; ++i)
    {
        decomp::be32(self_ea + kPairTableAOff + i * 8u) = 0u;
        decomp::be32(self_ea + kPairTableAOff + i * 8u + 4u) = 0u;
        decomp::be32(self_ea + kPairTableBOff + i * 8u) = 0u;
        decomp::be32(self_ea + kPairTableBOff + i * 8u + 4u) = 0u;
        decomp::be32(self_ea + kWordTableD0Off + i * 4u) = 0u;
    }

    decomp::be32(self_ea + kKuriboNumOff) = 0u;
    decomp::be32(self_ea + kWordA8Off) = 0u;
    decomp::be32(self_ea + kKakiboNumOff) = 0u;
    decomp::be32(self_ea + kWordC0Off) = 0u;
    decomp::be32(self_ea + kWordC4Off) = 0u;
    decomp::be32(self_ea + kWordA4Off) = 0u;

    decomp::call<void>(kSub_0200B7E8, this);

    decomp::be16(self_ea + kHalf104Off) = 0u;
    decomp::be32(self_ea + kWordE0Off) = 0u;
    decomp::be32(self_ea + kQuakeComboCountOff) = 0u;
    decomp::be32(self_ea + kWord114Off) = 0u;
    decomp::bef32(self_ea + kFloatFCOff) = kZeroFloat;
    decomp::be32(self_ea + kWordECOff) = 0u;
    decomp::be32(self_ea + kWordF4Off) = 0u;
    decomp::be32(self_ea + kWordE8Off) = 0u;
    decomp::bef32(self_ea + kFloat100Off) = kZeroFloat;
    decomp::be16(self_ea + kHalfE4Off) = 0u;
    decomp::bef32(self_ea + kFloatF8Off) = kZeroFloat;
    guestByte(self_ea + kByte106Off, 0u);

    for (u32 i = 0; i < kByteTableCount; ++i)
        guestByte(self_ea + kByteTable107Off + i, 0u);

    decomp::be32(self_ea + kWord118Off) = 0u;

    for (u32 i = 0; i < kByteTableCount; ++i)
        guestByte(self_ea + kByteTableB4Off + i, 0u);

    for (u32 i = 0; i < kRecordCount; ++i)
    {
        const u32 rec_ea = self_ea + kRecordTableOff + i * kRecordBytes;
        decomp::bef32(rec_ea) = kZeroFloat;
        decomp::bef32(rec_ea + 4u) = kZeroFloat;
        decomp::be32(rec_ea + 8u) = 0u;
        decomp::be32(rec_ea + 0xCu) = kRecordWord0CValue;
        guestByte(rec_ea + 0x10u, 0u);
        guestByte(rec_ea + 0x11u, 0u);
    }

    decomp::be32(self_ea + kWord3B4Off) = 0u;
    decomp::be32(self_ea + kWord3BCOff) = 0u;
    decomp::be32(self_ea + kWord3C0Off) = 0u;
    decomp::be32(self_ea + kWord3B8Off) = 0u;

    const u32 list_ea = self_ea + kListOff;
    u32 node_ea = decomp::be32(self_ea + kListFirstOff);
    while (node_ea != list_ea)
    {
        const u32 next_ea = decomp::be32(node_ea + kListNodeNextOff);
        decomp::call<void>(kListUnlink, guestPtr(node_ea));

        const u32 owner_ea = node_ea - kListNodeOwnerBack;
        decomp::be32(self_ea + kListCountOff) = decomp::be32(self_ea + kListCountOff) - 1u;
        decomp::be32(owner_ea) = decomp::be32(self_ea + kListFreeHeadOff);
        decomp::be32(self_ea + kListFreeHeadOff) = owner_ea;
        node_ea = next_ea;
    }

    decomp::call<void>(kSub_0200BA58, this);
    guestByte(self_ea + kByte9F0Off, 0u);
}

// Address: 0x0200BA58
void ActorStatus::sub_0200BA58()
{
    const u32 self_ea = selfEa(this);
    for (u32 i = 0; i < kByteTable9E0Count; ++i)
        guestByte(self_ea + kByteTable9E0Off + i, 0u);
}

// Address: 0x0200B7E8
void ActorStatus::sub_0200B7E8()
{
    const u32 self_ea = selfEa(this);
    decomp::be32(self_ea + kWordC8Off) = 0u;
    decomp::be32(self_ea + kWordCCOff) = 0u;
}

// Address: 0x029F1A70
void sub_029F1A70(void* node)
{
    const u32 node_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(node));

    const u32 prev_ea = decomp::be32(node_ea + kListNodePrevOff);
    if (prev_ea != 0u)
        decomp::be32(prev_ea + kListNodeNextOff) = decomp::be32(node_ea + kListNodeNextOff);

    const u32 next_ea = decomp::be32(node_ea + kListNodeNextOff);
    if (next_ea != 0u)
        decomp::be32(next_ea + kListNodePrevOff) = decomp::be32(node_ea + kListNodePrevOff);

    decomp::be32(node_ea + kListNodeNextOff) = 0u;
    decomp::be32(node_ea + kListNodePrevOff) = 0u;
}
