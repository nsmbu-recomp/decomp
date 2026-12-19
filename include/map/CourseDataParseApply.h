#pragma once

#include <map/CourseData.h>

// Remaps one MapActorLoadRes type halfword for Boost Mode.
// MapActor type 0x1A7 (MiniGameMgr) becomes 0x29E (MiniGameMgrRDash);
// type 0x22D (StaffRollMgr) becomes 0x2B1 (StaffRollMgrRDash).
// CourseDataFile* this is unused. Called once per 4-byte entry from
// CourseDataFile::sub_02699660.
// Address: 0x02699634
void sub_02699634(CourseDataFile* file, void* entry);

// Walks AreaData entries, builds each world box with getAreaBox_, and
// returns true when point lies inside the first matching box, writing
// that area's id through out_area_id.
// Address: 0x02699E80
bool sub_02699E80(
    const CourseDataFile* file, u8* out_area_id, const sead::Vector2f* point, f32 delta);

// Returns the CourseData singleton, constructing it on first use from heap.
// Live guest slots from the listing: sInstance 0x101DB048 and
// SingletonDisposer_::sStaticDisposer 0x101DB04C. A null slot allocates
// 0xEF0 bytes, constructs the disposer (vtable 0x100E6048), then runs
// CourseData::CourseData at 0x0269A144. Docs name this entry
// CourseData::instance; the listing is createInstance.
// Address: 0x0269A1B0
// CourseData::createInstance is declared by SEAD_SINGLETON_DISPOSER.
