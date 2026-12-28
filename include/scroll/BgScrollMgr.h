#pragma once

#include <utility/Direction.h>

#include <heap/seadDisposer.h>
#include <math/seadBoundBox.h>

class BgScrollMgr;

// This is actually in a different file
class ScrollEffectMgr
{
public:
    // Constructs the 0x54-byte scroll effect manager. A null this allocates
    // that block from operator new at 0x029F1594 and returns null when the
    // allocation fails. Seeds the float and flag fields, then constructs the
    // 0x18-byte member at +0x3C through 0x029A8090 with a zero second
    // argument. The parent scroll manager pointer is unused. BgScrollMgr
    // constructs mScrollEffectMgr with this.
    // Address: 0x029A873C
    ScrollEffectMgr(BgScrollMgr* scroll_mgr);

public:
    u32 _0[0x3c / sizeof(u32)];
    struct // This should be a separate class
    {
        u32 _0;
        f32 _4;
        f32 _8;
        u32 _c;
        f32 _10;
        f32 _14;
    } _3c;
};
static_assert(sizeof(ScrollEffectMgr) == 0x54);

enum ZoomType
{
    cZoomType_Normal = 0,
    cZoomType_TrackY,
    cZoomType_ExpandY,
    cZoomType_Static,
    cZoomType_Static_TrackY,
    cZoomType_5,
    cZoomType_TrackX,
    cZoomType_ExpandX
};
static_assert(sizeof(ZoomType) == 4, "ZoomType size mismatch");

class ZoomHioData
{
public:
    // Address: 0x029B0EBC
    f32 getZoomTargetMin_Common(bool) const;
    // Address: 0x029B0FF8
    f32 getZoomTargetMid_Common(bool) const;
    // Address: 0x029B113C
    f32 getZoomTargetMax_Common(bool) const;

    // Address: 0x029B1288
    f32 getZoomSpreadLine(bool) const;
    // Address: 0x029B13D8
    f32 getZoomSpreadLine2(bool) const;
    // Address: 0x029B1528
    f32 getZoomShrinkLine2(bool) const;
    // Address: 0x029B1678
    f32 getZoomShrinkLine(bool) const;

private:
    ZoomType    mZoomType;
    u8          mZoomID;
};
static_assert(sizeof(ZoomHioData) == 8);

class ZoomHio
{
public:
    // Address: 0x029B00D4
    ZoomHioData* getZoomHioData() const;

private:
    u8          mDisposer[0xC];
    u32         _vtbl;
    ZoomHioData mZoomHioData;
    u32         mScrollBoundEa;
};
static_assert(sizeof(ZoomHio) == 0x1C, "ZoomHio size mismatch");

class TrackingMgr : public ZoomHio
{
public:
    struct Member
    {
        u32 _00[4];
        u32 mCalcState;
    };

    // Per-frame scroll tracking: zoom from the bound, optional camera-frame tick,
    // and countdown hold state. suppress_camera_frame_tick and scroll_info_flag
    // gate the InputMgr tick and the non-tracking member update path.
    // Address: 0x029AEC60
    void calc(
        const sead::BoundBox2f* scroll_bound,
        s32 countdown_init,
        u8 zoom_target_flag,
        u32 suppress_camera_frame_tick,
        u8 scroll_info_flag);

    // Address: 0x029AEB28
    f32 adjustZoomTarget(f32 zoom) const;

    f32 getZoomTargetMin(bool param_1 = false) const
    {
        return adjustZoomTarget(getZoomHioData()->getZoomTargetMin_Common(param_1));
    }

    f32 getZoomTargetMid(bool param_1 = false) const
    {
        return adjustZoomTarget(getZoomHioData()->getZoomTargetMid_Common(param_1));
    }

    f32 getZoomTargetMax(bool param_1 = false) const
    {
        return adjustZoomTarget(getZoomHioData()->getZoomTargetMax_Common(param_1));
    }

    f32 getZoomSpreadLine(bool param_1 = false) const
    {
        return getZoomHioData()->getZoomSpreadLine(param_1);
    }

    f32 getZoomSpreadLine2(bool param_1 = false) const
    {
        return getZoomHioData()->getZoomSpreadLine2(param_1);
    }

    f32 getZoomShrinkLine2(bool param_1 = false) const
    {
        return getZoomHioData()->getZoomShrinkLine2(param_1);
    }

    f32 getZoomShrinkLine(bool param_1 = false) const
    {
        return getZoomHioData()->getZoomShrinkLine(param_1);
    }

private:
    u8       mDirFlag;
    u8       mAreaFlag;
    u8       mFlag1E;
    u8       mFlag1F;
    u8       mFlag20;
    u8       _pad[3];
    f32      mZoom;
    u32      mCameraFrameCount;
    u32      mTrackCountdown;
    u32      mTrackCountdownHold;
    Member*  mMember;
};
static_assert(sizeof(TrackingMgr) == 0x38, "TrackingMgr size mismatch");

class BgScrollMgr
{
    // Returns the BgScrollMgr singleton, constructing it on first use from heap.
    // Live guest slots: sInstance 0x101E7C54 and
    // SingletonDisposer_::sStaticDisposer 0x101E7C58. A null slot allocates
    // 0x14C bytes, constructs the disposer (vtable 0x1018B6B0), then runs
    // BgScrollMgr::BgScrollMgr at 0x029A5EA8. AreaTask::prepare calls this.
    // createInstance()                             Address: 0x029A60E4
    // sInstance                                    Address: 0x101E7C54
    // SingletonDisposer_::sStaticDisposer          Address: 0x101E7C58
    // SingletonDisposer_::vtbl                     Address: 0x1018B6B0
    SEAD_SINGLETON_DISPOSER(BgScrollMgr)

public:
    // Constructs the scroll manager. A null this allocates 0x14C bytes.
    // Seeds zoom, the default screen boxes and edges, clears the child
    // manager pointers, then constructs the scroll-limit info and
    // ScrollEffectMgr. createInstance calls this after the disposer.
    // Address: 0x029A5EA8
    BgScrollMgr();

    // Returns the tracking zoom stored on mTrackingMgr at +0x24.
    // mTrackingMgr must already be live. sub_029A6170 calls this and
    // uses the returned zoom.
    // Address: 0x029A6164
    f32 sub_029A6164() const;

    // Rebuilds the derived screen edges from mScreen, then writes the
    // zoom rect, the default rect clamped to the area bound, and the
    // Y-inverted background rect. Reads TrackingMgr zoom through
    // 0x029A6164. AreaTask must already be live. sub_029A63C0 calls this.
    // Address: 0x029A6170
    void sub_029A6170();

    // Writes zoom and the screen rect from the config manager, then
    // rebuilds the derived screen edges and background rects.
    // initialize calls this after the scroll managers exist.
    // Address: 0x029A63C0
    void sub_029A63C0();

    // Loads the course file, fills the scroll bound from the area, and
    // constructs the scroll managers for file_no, next_goto, and area_id.
    // CourseData must already be live. AreaTask::prepare calls this after
    // createInstance.
    // Address: 0x029A641C
    void initialize(u8 file_no, u8 next_goto, u8 area_id);

    f32 getZoom() const { return mZoom; }

    const sead::BoundBox2f& getScrollBound() const { return mScroll; }
    const sead::BoundBox2f& getScreenRect() const { return mScreen; }
    const sead::BoundBox2f& getScreenRectPrev() const { return mScreenPrev; }
    const sead::BoundBox2f& getScreenRectDefault() const { return mScreenDefault; }

    f32 getScreenWidth() const { return mScreenWidth; }
    f32 getScreenHeight() const { return mScreenHeight; }
    f32 getScreenLeft() const { return mScreenLeft; }
    f32 getScreenCenterX() const { return mScreenCenterX; }
    f32 getScreenRight() const { return mScreenRight; }
    f32 getScreenTop() const { return mScreenTop; }
    f32 getScreenCenterY() const { return mScreenCenterY; }
    f32 getScreenBottom() const { return mScreenBottom; }

    ScrollEffectMgr& getScrollEffectMgr() { return mScrollEffectMgr; }
    const ScrollEffectMgr& getScrollEffectMgr() const { return mScrollEffectMgr; }

    // Address: 0x029A6400
    DirType getAreaScrollDir() const;

    // Address: 0x029A6D40
    f32 getBgCenterYPos() const;

    // Address: 0x029A6DC4
    bool isScrollMeterEnable() const;

    // Address: 0x029A6DE0
    ZoomType getZoomType() const;

    // Address: 0x029A6E24
    DirType getAreaScrollDirSub() const;

    // Address: 0x029A6E40
    void postDemoIn();

private:
    f32                 mZoom;
    f32                 mZoomPrev;
    sead::BoundBox2f    mScroll;
    sead::BoundBox2f    mScreen;
    sead::BoundBox2f    mScreenPrev;
    sead::BoundBox2f    mScreenZoom;        // Same center as mScreen, but size is determined by mZoom
    sead::BoundBox2f    mScreenDefault;     // Same center as mScreen, but size is (796.44, 448)
    f32                 mScreenWidth;       // In world space
    f32                 mScreenHeight;      // ^^^
    f32                 mScreenLeft;        // ^^^
    f32                 mScreenCenterX;     // ^^^
    f32                 mScreenRight;       // ^^^
    f32                 mScreenTop;         // ^^^
    f32                 mScreenCenterY;     // ^^^
    f32                 mScreenBottom;      // ^^^
    sead::BoundBox2f    mScreenBg;          // Same as mScreen, but Y is inverted
    sead::BoundBox2f    mScreenBgPrev;
    void*               mScrollInfo;
    void*               mMaxStopMgr;
    void*               mZoomAreaMgr;
    void*               mKyokaiVelMgr;
    TrackingMgr*        mTrackingMgr;
    void*               _bc;
    void*               _c0;
    void*               mAutoScrollMgr;
    void*               mConfigMgr;
    u32                 mScrollLimitInfo[0x2c / sizeof(u32)]; ///< @c +0xD0 is read as @c f32 by @c FinalKoopaDemo::initialize (finale walk-in line).
    ScrollEffectMgr     mScrollEffectMgr;
};
static_assert(sizeof(BgScrollMgr) == 0x14C);

// Clamps *center_x so the span center_x ± half_w stays inside bound min X
// and max X. Writes the adjusted center and returns the signed shift. A
// left overflow shifts right and returns without testing the right edge.
// sub_029A6170 calls this on the AreaTask bound.
// Address: 0x029AD970
f32 sub_029AD970(void* center_x, const void* bound, f32 half_w);

// Clamps *center_y so the span center_y ± half_h stays inside bound min Y
// and max Y. Writes the adjusted center and returns the signed shift. A
// bottom overflow shifts up and returns without testing the top edge.
// sub_029A6170 calls this on the AreaTask bound.
// Address: 0x029AD9C0
f32 sub_029AD9C0(void* center_y, const void* bound, f32 half_h);

// Constructs the 0x2C-byte scroll-limit info. A null this allocates that
// block from operator new at 0x029F1594 and returns null when the
// allocation fails. Clears the three flag bytes, seeds the bound at +0x04
// to the empty inverted box, constructs the two 8-byte slots at +0x14 and
// +0x1C with zeros through 0x029B0E68, and clears the words at +0x24 and
// +0x28. The parent scroll manager pointer is unused. BgScrollMgr
// constructs mScrollLimitInfo with this.
// Address: 0x029A98A0
void* sub_029A98A0(void* self, void* scroll_mgr);

// Constructs one 8-byte scroll-limit slot. A null this allocates 8 bytes
// from operator new at 0x029F1594 and returns null when that allocation
// fails. Stores word at +0x00 and flag at +0x04, then returns the slot.
// sub_029A98A0 constructs the slots at +0x14 and +0x1C with zeros.
// Address: 0x029B0E68
void* sub_029B0E68(void* self, u32 word, u8 flag);

// Constructs the 0x18-byte member at ScrollEffectMgr+0x3C. A null this
// allocates 0x18 bytes from operator new at 0x029F1594 and returns null
// when that allocation fails. Clears the word at +0x00, writes 0.0f to
// +0x04, +0x08, and +0x14, stores the second argument at +0x0C, and
// writes 1.0f to +0x10. ScrollEffectMgr::ScrollEffectMgr calls this with
// that member and a zero second argument.
// Address: 0x029A8090
void* sub_029A8090(void* self, u32 arg);

// Constructs the 0x24-byte scroll info. A null this allocates that block
// from operator new at 0x029F1594 and returns null when the allocation
// fails. Runs the IDisposer constructor at 0x02A0A2FC, stores vtable
// 0x1017B7C4, copies scroll, zoom, direction, and flag bytes from the
// area, looks up the matching ScrollData on the course file through
// 0x02699B78, and maps the area direction through two 9-entry tables
// into the primary and secondary scroll directions. The parent scroll
// manager pointer is unused. BgScrollMgr::initialize stores the result
// at mScrollInfo.
// Address: 0x029A8318
void* sub_029A8318(void* self, void* file, const void* area, void* scroll_mgr);

// Constructs the 0x63C-byte max-stop manager. A null this allocates that
// block from operator new at 0x029F1594 and returns null when the
// allocation fails. Runs the IDisposer constructor at 0x02A0A2FC, stores
// vtable 0x1018B78C at +0xC, copies the four-word scroll bound to +0x10,
// constructs the 0x614-byte member at +0x20, stores the scroll-limit
// pointer at +0x634, and clears the flag bytes at +0x638 and +0x639.
// The member zeros its buffer words, links 31 slots of 0x2C bytes so
// each first word points at the matching object 0x2C bytes later, then
// binds a 0x20-entry buffer at +0x594 through 0x029F1E88. The parent
// scroll manager pointer is unused. BgScrollMgr::initialize stores the
// result at mMaxStopMgr.
// Address: 0x029A7BDC
void* sub_029A7BDC(void* self, const void* scroll, void* scroll_limit, void* scroll_mgr);

// Constructs the 0x18-byte kyokai velocity manager. A null this allocates
// that block from operator new at 0x029F1594 and returns null when the
// allocation fails. Runs the IDisposer constructor at 0x02A0A2FC, stores
// the second argument at +0x10, writes vtable 0x1018B6C4 at +0xC, and
// clears the bytes at +0x14 through +0x17. The parent scroll manager
// pointer is unused. BgScrollMgr::initialize stores the result at
// mKyokaiVelMgr.
// Address: 0x029A6FA4
void* sub_029A6FA4(void* self, u32 arg, void* scroll_mgr);

// Constructs the 0x38-byte tracking manager. A null this allocates that
// block from operator new at 0x029F1594 and returns null when the
// allocation fails. Runs the ZoomHio constructor at 0x029B0130 with the
// scroll-info zoom type and zoom id, stores vtable 0x1017BD90 at +0xC,
// copies the area flag, seeds zoom from the scroll bound through
// 0x029AD920, constructs the 0x24-byte member at +0x34 through
// 0x029AF880, then if 0x029AEA40 succeeds writes the min zoom-target
// state from ZoomHio. The scroll bound, scroll info, and parent scroll
// manager must already be live. BgScrollMgr::initialize stores the
// result at mTrackingMgr.
// Address: 0x029AEB3C
void* sub_029AEB3C(
    void* self,
    const void* scroll,
    const void* scroll_info,
    u8 area_flag,
    void* scroll_limit,
    void* scroll_mgr);

// Constructs the 0x1B0-byte zoom-area manager. A null this allocates that
// block from operator new at 0x029F1594 and returns null when the
// allocation fails. Runs the IDisposer constructor at 0x02A0A2FC, stores
// vtable 0x1017C0C0 at +0xC, then constructs the 0x1A0-byte ring member
// at +0x10. If that member pointer is null it allocates 0x1A0 bytes and
// skips the member when that allocation fails. The member zeros its four
// header words, array-constructs 0x14 elements of 0x14 bytes at +0x10
// through 0x02AFA350 with element constructor 0x029AF380, then binds the
// inline buffer at +0x00 with capacity 0x14 and zeros at +0x08 and +0x0C.
// The parent scroll manager pointer is unused. BgScrollMgr::initialize
// stores the result at mZoomAreaMgr.
// Address: 0x029B17C8
void* sub_029B17C8(void* self, void* scroll_mgr);

// Constructs the 0x9C-byte Bc manager. A null this allocates that block
// from operator new at 0x029F1594 and returns null when the allocation
// fails. Runs the base constructor at 0x029A9FB8, stores vtable
// 0x1017BA70 at +0xC, then constructs the two 0x30-byte ring members at
// +0x3C and +0x6C. Each member binds an inline buffer at +0x10 with
// capacity 8 and zeros at +0x08 and +0x0C. Finishes with 0x029AB164.
// The parent scroll manager pointer is unused. BgScrollMgr::initialize
// stores the result at the Bc slot.
// Address: 0x029AB578
void* sub_029AB578(void* self, void* scroll_mgr);

// Constructs the 0x3C-byte Bc base. A null this allocates that block from
// operator new at 0x029F1594 and returns null when the allocation fails.
// Runs the IDisposer constructor at 0x02A0A2FC, stores vtable 0x1017B960
// at +0xC, constructs the 2-byte member at +0x10 as a zero halfword,
// writes flag bytes at +0x12 through +0x17, constructs the 12-byte vector
// at +0x18 from the 0.0f constant at 0x1017B970, then zeros the words at
// +0x24 and +0x28 and writes that same float to +0x2C through +0x38.
// sub_029AB578 calls this after allocating the 0x9C-byte Bc object.
// Address: 0x029A9FB8
void* sub_029A9FB8(void* self);

// Finishes a constructed Bc object. Saves the bound floats at +0x2C
// through +0x38, then resets the halfword at +0x10, flag bytes at +0x12
// through +0x17, the vector at +0x18, the counters at +0x24 and +0x28,
// and those bound floats from the 0.0f, FLT_MAX, and -FLT_MAX constants
// at 0x1017BA90, 0x1017BA94, and 0x1017BA98. Walks four player slots
// through 0x029ADD04. A live player sets a bit in +0x10 and increments
// +0x24. When that player carries a LineSpinLift actor (profiles at
// 0x10004034, 0x10004038, and 0x1000403C) that passes Actor RTTI at
// 0x101E9CBC / 0x101E9CC0, copies the actor position and may set +0x16.
// Status bits on the player can increment +0x28. Each live player then
// updates the X and Y bounds through 0x029AB0A8 and 0x029AB124. A zero
// live-player count restores the saved bound floats. Otherwise the ring
// members at +0x3C and +0x6C feed their floats into those same bound
// helpers, and a matching carry set copies the saved position into +0x18
// and sets +0x17. Always sorts the bounds through 0x029AA18C. CourseTask
// at 0x101D15F0, PlayerMgr at 0x101E6994, and ActorMgr at 0x101C30C8
// must already be live. sub_029AB578 calls this after constructing the
// two ring members.
// Address: 0x029AB164
void sub_029AB164(void* self);

// Constructs the 0xB8-byte C0 scroll manager. A null this allocates that
// block from operator new at 0x029F1594 and returns null when the
// allocation fails. Copies the Bc manager through 0x029AA0AC, stores
// vtable 0x1017B974 at +0xC, constructs the four 0x10-byte members at
// +0x3C, +0x4C, +0x5C, and +0x6C through 0x029AAC3C with ids 1, 0, 3,
// and 2, clears the flag at +0x7C, seeds the 8-byte pairs at +0x80 and
// +0x88 with the 0.0f constant at 0x1017B984, writes 0.0f to +0x90
// through +0x9C, stores the bound midpoint pair at +0xA0 from the 0.5f
// constant at 0x1017B988, and copies the bound floats to +0xA8 through
// +0xB4. When this+0x80, this+0x88, or this+0xA0 is wrapping-null it
// allocates 8 bytes through 0x029F1594 and writes two floats when that
// allocation succeeds. The parent scroll manager pointer is unused.
// BgScrollMgr::initialize stores the result at the C0 slot.
// Address: 0x029AA214
void* sub_029AA214(void* self, void* bc, void* scroll_mgr);

// Constructs the 0x3C-byte C0 base from a Bc manager. A null this
// allocates that block from operator new at 0x029F1594 and returns null
// when the allocation fails. Runs the IDisposer constructor at
// 0x02A0A2FC, stores vtable 0x1017B960 at +0xC, then copies the halfword
// at +0x10, the flag bytes at +0x12 through +0x17, the vector words at
// +0x18 through +0x20, the counters at +0x24 and +0x28, and the bound
// floats at +0x2C through +0x38 from the Bc manager. sub_029AA214 calls
// this with the C0 object and the Bc manager.
// Address: 0x029AA0AC
void* sub_029AA0AC(void* self, void* bc);

// Constructs one 0x10-byte C0 scroll member. A null this allocates 0x10
// bytes from operator new at 0x029F1594 and returns null when that
// allocation fails. Stores the id at +0x00, clears the byte at +0x04 and
// the word at +0x08, and writes the float at 0x1017B9AC to +0x0C.
// sub_029AA214 constructs the members at +0x3C, +0x4C, +0x5C, and +0x6C
// with ids 1, 0, 3, and 2.
// Address: 0x029AAC3C
void* sub_029AAC3C(void* self, u32 id);

// Constructs the 0x2C-byte config manager. A null this allocates that
// block from operator new at 0x029F1594 and returns null when the
// allocation fails. Runs the IDisposer constructor at 0x02A0A2FC, stores
// vtable 0x1017BB78, the course file at +0x10, and the next-goto record
// at +0x14, then constructs the 0x18-byte member at +0x18 from that
// next-goto record through 0x029A9BB4. Clears the nested pointers at
// +0x1C through +0x24 and the flag at +0x28, writes a stack pair from
// the member floats, and constructs a 0x2C-byte stack object through
// 0x029AD1E8. When CourseTask player mode at +0x280 is 3, constructs the
// nested object at +0x1C through 0x029ABD18; otherwise constructs +0x20
// through 0x029AC674 and, when the mode is 2 and 0x029ADA48 succeeds,
// constructs +0x24 through 0x029AD4A0. Finishes with 0x029AC0EC and
// destroys the stack object through 0x029ABA0C. CourseTask at 0x101D15F0
// must already be live. BgScrollMgr::initialize stores the result at
// mConfigMgr.
// Address: 0x029AC114
void* sub_029AC114(void* self, void* pack, void* file, void* next_goto, void* scroll_mgr);
