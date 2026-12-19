#include <collision/ActorBgCollisionMgr.h>

#include <collision/BgCollision.h>

namespace {

constexpr u32 kActiveListOff = 0x10u;
constexpr u32 kActiveListNodeOff = 0x10u;
constexpr u32 kSolidListOff = 0x1Cu;
constexpr u32 kSolidListNodeOff = 0x1Cu;
constexpr u32 kNonSolidListOff = 0x28u;
constexpr u32 kNonSolidListNodeOff = 0x28u;
constexpr u32 kCoinListOff = 0x34u;
constexpr u32 kCoinListNodeOff = 0x40u;
constexpr u32 kTouchDrcCheckNoDamageListOff = 0x4Cu;
constexpr u32 kTouchDrcCheckNoDamageNodeOff = 0x58u;
constexpr u32 kLineNodeNextOff = 0x4u;
constexpr u32 kLineNodePrevOff = 0x8u;
constexpr u32 kLineNodeMgrVptrOff = 0x8u;
constexpr u32 kLineNodeMgrEraseSlotOff = 0x14u;
constexpr u32 kLineNodeMgrPushFrontSlotOff = 0x1Cu;
constexpr u32 kBgCollisionFlagOff = 0x130u;
constexpr u32 kBgCollisionSolidFlagMask = 0xFu;
constexpr u32 kBgCollisionBgCheckDataLoOff = 0x134u;
constexpr u32 kBgCollisionUnitTypeMask = 0xFFFFu;
constexpr u32 kBgUnitTypeWakuCoin = 2u;
constexpr u32 kBgUnitTypeClearCoin = 4u;

constexpr u32 kGuestIsInActiveList = 0x021924E0u;
constexpr u32 kGuestIsInSolidList = 0x0219251Cu;
constexpr u32 kGuestIsInCoinList = 0x0219259Cu;
constexpr u32 kGuestIsInNonSolidList = 0x0219261Cu;
constexpr u32 kGuestIsInTouchDrcCheckNoDamageList = 0x02192B24u;
constexpr u32 kGuestReleaseSolid = 0x02192760u;
constexpr u32 kGuestReleaseCoin = 0x021927A4u;
constexpr u32 kGuestReleaseNonSolid = 0x021927E8u;
constexpr u32 kGuestEntrySolid = 0x02192558u;
constexpr u32 kGuestEntryCoin = 0x021925D8u;
constexpr u32 kGuestEntryNonSolid = 0x02192658u;

}  // namespace

// Address: 0x02192B24
bool ActorBgCollisionMgr::isInTouchDrcCheckNoDamageList(const BgCollision& bg_collision) const
{
    const u32 collision_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(&bg_collision));
    const u32 node_ea = collision_ea + kTouchDrcCheckNoDamageNodeOff;
    if (node_ea == 0u)
        return false;

    if (decomp::be32(node_ea + kLineNodeNextOff) != 0u)
        return true;
    if (decomp::be32(node_ea + kLineNodePrevOff) != 0u)
        return true;

    const u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(this));
    return node_ea == decomp::be32(self_ea + kTouchDrcCheckNoDamageListOff);
}

// Address: 0x02192BF4
void ActorBgCollisionMgr::releaseTouchDrcCheckNoDamage(const BgCollision& bg_collision)
{
    BgCollision* const collision = const_cast<BgCollision*>(&bg_collision);
    if (decomp::call<u32>(kGuestIsInTouchDrcCheckNoDamageList, this, collision) == 0u)
        return;

    const u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(this));
    const u32 collision_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(collision));
    const u32 list_ea = self_ea + kTouchDrcCheckNoDamageListOff;
    const u32 node_ea = collision_ea + kTouchDrcCheckNoDamageNodeOff;
    const u32 vtable_ea = decomp::be32(list_ea + kLineNodeMgrVptrOff);
    const u32 erase_ea = decomp::be32(vtable_ea + kLineNodeMgrEraseSlotOff);
    decomp::call<void>(
        erase_ea,
        reinterpret_cast<void*>(static_cast<uintptr_t>(list_ea)),
        reinterpret_cast<void*>(static_cast<uintptr_t>(node_ea)));

    const u32 flag = decomp::be32(collision_ea + kBgCollisionFlagOff);
    if ((flag & kBgCollisionSolidFlagMask) != 0u)
        decomp::call<void>(kGuestReleaseSolid, this, collision);
    else
        decomp::call<void>(kGuestReleaseNonSolid, this, collision);
}

// Address: 0x02192760
void ActorBgCollisionMgr::sub_02192760(const BgCollision& bg_collision)
{
    BgCollision* const collision = const_cast<BgCollision*>(&bg_collision);
    if (decomp::call<u32>(kGuestIsInSolidList, this, collision) == 0u)
        return;

    const u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(this));
    const u32 collision_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(collision));
    const u32 list_ea = self_ea + kSolidListOff;
    const u32 node_ea = collision_ea + kSolidListNodeOff;
    const u32 vtable_ea = decomp::be32(list_ea + kLineNodeMgrVptrOff);
    const u32 erase_ea = decomp::be32(vtable_ea + kLineNodeMgrEraseSlotOff);
    decomp::call<void>(
        erase_ea,
        reinterpret_cast<void*>(static_cast<uintptr_t>(list_ea)),
        reinterpret_cast<void*>(static_cast<uintptr_t>(node_ea)));
}

// Address: 0x021927E8
void ActorBgCollisionMgr::sub_021927E8(const BgCollision& bg_collision)
{
    BgCollision* const collision = const_cast<BgCollision*>(&bg_collision);
    if (decomp::call<u32>(kGuestIsInNonSolidList, this, collision) == 0u)
        return;

    const u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(this));
    const u32 collision_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(collision));
    const u32 list_ea = self_ea + kNonSolidListOff;
    const u32 node_ea = collision_ea + kNonSolidListNodeOff;
    const u32 vtable_ea = decomp::be32(list_ea + kLineNodeMgrVptrOff);
    const u32 erase_ea = decomp::be32(vtable_ea + kLineNodeMgrEraseSlotOff);
    decomp::call<void>(
        erase_ea,
        reinterpret_cast<void*>(static_cast<uintptr_t>(list_ea)),
        reinterpret_cast<void*>(static_cast<uintptr_t>(node_ea)));
}

// Address: 0x0219251C
bool ActorBgCollisionMgr::isInSolidList(const BgCollision& bg_collision) const
{
    const u32 collision_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(&bg_collision));
    const u32 node_ea = collision_ea + kSolidListNodeOff;
    if (node_ea == 0u)
        return false;

    if (decomp::be32(node_ea + kLineNodeNextOff) != 0u)
        return true;
    if (decomp::be32(node_ea + kLineNodePrevOff) != 0u)
        return true;

    const u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(this));
    return node_ea == decomp::be32(self_ea + kSolidListOff);
}

// Address: 0x02192558
void ActorBgCollisionMgr::sub_02192558(const BgCollision& bg_collision)
{
    BgCollision* const collision = const_cast<BgCollision*>(&bg_collision);
    if (decomp::call<u32>(kGuestIsInSolidList, this, collision) != 0u)
        return;

    const u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(this));
    const u32 collision_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(collision));
    const u32 list_ea = self_ea + kSolidListOff;
    const u32 node_ea = collision_ea + kSolidListNodeOff;
    const u32 vtable_ea = decomp::be32(list_ea + kLineNodeMgrVptrOff);
    const u32 push_front_ea = decomp::be32(vtable_ea + kLineNodeMgrPushFrontSlotOff);
    decomp::call<void>(
        push_front_ea,
        reinterpret_cast<void*>(static_cast<uintptr_t>(list_ea)),
        reinterpret_cast<void*>(static_cast<uintptr_t>(node_ea)));
}

// Address: 0x0219261C
bool ActorBgCollisionMgr::isInNonSolidList(const BgCollision& bg_collision) const
{
    const u32 collision_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(&bg_collision));
    const u32 node_ea = collision_ea + kNonSolidListNodeOff;
    if (node_ea == 0u)
        return false;

    if (decomp::be32(node_ea + kLineNodeNextOff) != 0u)
        return true;
    if (decomp::be32(node_ea + kLineNodePrevOff) != 0u)
        return true;

    const u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(this));
    return node_ea == decomp::be32(self_ea + kNonSolidListOff);
}

// Address: 0x0219282C
void ActorBgCollisionMgr::release(const BgCollision& bg_collision)
{
    BgCollision* const collision = const_cast<BgCollision*>(&bg_collision);
    if (decomp::call<u32>(kGuestIsInActiveList, this, collision) == 0u)
        return;

    const u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(this));
    const u32 collision_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(collision));
    const u32 list_ea = self_ea + kActiveListOff;
    const u32 node_ea = collision_ea + kActiveListNodeOff;
    const u32 vtable_ea = decomp::be32(list_ea + kLineNodeMgrVptrOff);
    const u32 erase_ea = decomp::be32(vtable_ea + kLineNodeMgrEraseSlotOff);
    decomp::call<void>(
        erase_ea,
        reinterpret_cast<void*>(static_cast<uintptr_t>(list_ea)),
        reinterpret_cast<void*>(static_cast<uintptr_t>(node_ea)));

    const u32 flag = decomp::be32(collision_ea + kBgCollisionFlagOff);
    if ((flag & kBgCollisionSolidFlagMask) != 0u)
    {
        decomp::call<void>(kGuestReleaseSolid, this, collision);
        return;
    }

    const u32 unit_type =
        decomp::be32(collision_ea + kBgCollisionBgCheckDataLoOff) & kBgCollisionUnitTypeMask;
    if (unit_type >= kBgUnitTypeWakuCoin && unit_type <= kBgUnitTypeClearCoin)
        decomp::call<void>(kGuestReleaseCoin, this, collision);
    else
        decomp::call<void>(kGuestReleaseNonSolid, this, collision);
}

// Address: 0x0219269C
void ActorBgCollisionMgr::entry(const BgCollision& bg_collision)
{
    BgCollision* const collision = const_cast<BgCollision*>(&bg_collision);
    if (decomp::call<u32>(kGuestIsInActiveList, this, collision) != 0u)
        return;

    const u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(this));
    const u32 collision_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(collision));
    const u32 list_ea = self_ea + kActiveListOff;
    const u32 node_ea = collision_ea + kActiveListNodeOff;
    const u32 vtable_ea = decomp::be32(list_ea + kLineNodeMgrVptrOff);
    const u32 push_front_ea = decomp::be32(vtable_ea + kLineNodeMgrPushFrontSlotOff);
    decomp::call<void>(
        push_front_ea,
        reinterpret_cast<void*>(static_cast<uintptr_t>(list_ea)),
        reinterpret_cast<void*>(static_cast<uintptr_t>(node_ea)));

    const u32 flag = decomp::be32(collision_ea + kBgCollisionFlagOff);
    if ((flag & kBgCollisionSolidFlagMask) != 0u)
    {
        decomp::call<void>(kGuestEntrySolid, this, collision);
        return;
    }

    const u32 unit_type =
        decomp::be32(collision_ea + kBgCollisionBgCheckDataLoOff) & kBgCollisionUnitTypeMask;
    if (unit_type >= kBgUnitTypeWakuCoin && unit_type <= kBgUnitTypeClearCoin)
        decomp::call<void>(kGuestEntryCoin, this, collision);
    else
        decomp::call<void>(kGuestEntryNonSolid, this, collision);
}

// Address: 0x021924E0
bool ActorBgCollisionMgr::isInActiveList(const BgCollision& bg_collision) const
{
    const u32 collision_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(&bg_collision));
    const u32 node_ea = collision_ea + kActiveListNodeOff;
    if (node_ea == 0u)
        return false;

    if (decomp::be32(node_ea + kLineNodeNextOff) != 0u)
        return true;
    if (decomp::be32(node_ea + kLineNodePrevOff) != 0u)
        return true;

    const u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(this));
    return node_ea == decomp::be32(self_ea + kActiveListOff);
}

// Address: 0x021925D8
void ActorBgCollisionMgr::sub_021925D8(const BgCollision& bg_collision)
{
    BgCollision* const collision = const_cast<BgCollision*>(&bg_collision);
    if (decomp::call<u32>(kGuestIsInCoinList, this, collision) != 0u)
        return;

    const u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(this));
    const u32 collision_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(collision));
    const u32 list_ea = self_ea + kCoinListOff;
    const u32 node_ea = collision_ea + kCoinListNodeOff;
    const u32 vtable_ea = decomp::be32(list_ea + kLineNodeMgrVptrOff);
    const u32 push_front_ea = decomp::be32(vtable_ea + kLineNodeMgrPushFrontSlotOff);
    decomp::call<void>(
        push_front_ea,
        reinterpret_cast<void*>(static_cast<uintptr_t>(list_ea)),
        reinterpret_cast<void*>(static_cast<uintptr_t>(node_ea)));
}

// Address: 0x0219259C
bool ActorBgCollisionMgr::isInCoinList(const BgCollision& bg_collision) const
{
    const u32 collision_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(&bg_collision));
    const u32 node_ea = collision_ea + kCoinListNodeOff;
    if (node_ea == 0u)
        return false;

    if (decomp::be32(node_ea + kLineNodeNextOff) != 0u)
        return true;
    if (decomp::be32(node_ea + kLineNodePrevOff) != 0u)
        return true;

    const u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(this));
    return node_ea == decomp::be32(self_ea + kCoinListOff);
}

// Address: 0x021927A4
void ActorBgCollisionMgr::sub_021927A4(const BgCollision& bg_collision)
{
    BgCollision* const collision = const_cast<BgCollision*>(&bg_collision);
    if (decomp::call<u32>(kGuestIsInCoinList, this, collision) == 0u)
        return;

    const u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(this));
    const u32 collision_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(collision));
    const u32 list_ea = self_ea + kCoinListOff;
    const u32 node_ea = collision_ea + kCoinListNodeOff;
    const u32 vtable_ea = decomp::be32(list_ea + kLineNodeMgrVptrOff);
    const u32 erase_ea = decomp::be32(vtable_ea + kLineNodeMgrEraseSlotOff);
    decomp::call<void>(
        erase_ea,
        reinterpret_cast<void*>(static_cast<uintptr_t>(list_ea)),
        reinterpret_cast<void*>(static_cast<uintptr_t>(node_ea)));
}

// Address: 0x02192658
void ActorBgCollisionMgr::sub_02192658(const BgCollision& bg_collision)
{
    BgCollision* const collision = const_cast<BgCollision*>(&bg_collision);
    if (decomp::call<u32>(kGuestIsInNonSolidList, this, collision) != 0u)
        return;

    const u32 self_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(this));
    const u32 collision_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(collision));
    const u32 list_ea = self_ea + kNonSolidListOff;
    const u32 node_ea = collision_ea + kNonSolidListNodeOff;
    const u32 vtable_ea = decomp::be32(list_ea + kLineNodeMgrVptrOff);
    const u32 push_front_ea = decomp::be32(vtable_ea + kLineNodeMgrPushFrontSlotOff);
    decomp::call<void>(
        push_front_ea,
        reinterpret_cast<void*>(static_cast<uintptr_t>(list_ea)),
        reinterpret_cast<void*>(static_cast<uintptr_t>(node_ea)));
}
