#include <game/AreaTask.h>

AreaTask* AreaTask::sInstance = nullptr;

// Address: 0x024B814C
void AreaTask::setCourseOut()
{
    *reinterpret_cast<u8*>(reinterpret_cast<u8*>(this) + 0x74D) = 1;
}
