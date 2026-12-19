#pragma once

#include <basis/seadTypes.h>

// Area-enter initializer for the MapActor 0x1E6 hook stored at AreaTask+0xBD8.
// Creates the layout object on the embedded AnimLayoutBase, reads the Game
// archive, and builds DarknessFrame.bflyt. AreaTask::prepare setup_area_hooks
// calls this on the pointer at AreaTask+0xBD8 after
// createMapActorAreaHookLayout stores that hook.
// Address: 0x025C09E0
void sub_025C09E0(void* hook);
