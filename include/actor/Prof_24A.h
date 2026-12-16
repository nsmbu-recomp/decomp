#pragma once

#include <actor/ActorBase.h>

/// Map event / scroll trigger zone (profile 586, MapActor sprite 487).
/// Map sprite property byte @c 0x21 is the course location / event id (area 3 finale uses @c 9).
/// At create, decodes spawn AABB from @c ActorCreateParam and appends a @c CourseDataFile::Location
/// block, then registers it on @c CourseData (@c 0x101E7C54) so entering the box raises that event
/// (paired with @c FinalKoopaDemo / other actors spawned with the same event id).
class Prof_24A : public ActorBase
{
public:
    // Address: 0x029DC604 — compact ctor; calls CourseData::registerLocation stub @ 0x029A65F8.
    Prof_24A(const ActorCreateParam& param);

    // Address: 0x029DC7E4 — primary map-placed factory (0x50-byte ActorBase zone).
    /// Builds location record via @c 0x029A7558, registers on course file via @c 0x029A65E8, sets @c mIsActive @ +0x0f.
    static Prof_24A* create(const ActorCreateParam& param);

    /// Profile progress hook: @c 1 = first visit (@c MainGame save byte @c 0x21DFA == 0), @c 2 = already set.
    /// Reads @c *(MainGame @c 0x101E7D7C + 0x20000 + 0x1DFA). Address: 0x029DCF3C
    s32 getCourseProgressGate_() const;
};

static_assert(sizeof(Prof_24A) == 0x50);