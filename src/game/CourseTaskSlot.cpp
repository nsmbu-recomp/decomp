#include <game/CourseTask.h>

// Address: 0x024BC2DC
void* sub_024BC2DC(void* holder, u32 index)
{
    u8* slot = static_cast<u8*>(holder) + 0x10;
    if (index < 10u)
        slot += index * 0x984u;
    return slot;
}
