#include <actor/ActorCreateMgrInit.h>

#include <basis/seadTypes.h>

// Address: 0x02004880
void ActorCreateMgr::resetAreaEnterPartitionTable_()
{
    u8* table = reinterpret_cast<u8*>(this) + 0x1360;
    for (u32 byte_index = 0; byte_index < 0x100u; ++byte_index)
        table[byte_index] = 0xFFu;

    *reinterpret_cast<u32*>(reinterpret_cast<u8*>(this) + 0x2Cu) = 0u;
}