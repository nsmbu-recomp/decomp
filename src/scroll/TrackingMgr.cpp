#include <input/InputMgr.h>
#include <scroll/BgScrollMgr.h>

namespace {

constexpr u32 kZoomFromScrollBound = 0x029AD920u;
constexpr u32 kCanTrack = 0x029AEA40u;
constexpr u32 kTrackingMemberCalc = 0x029AF8F4u;
constexpr u32 kTrackConfigApplyWord = 0x18u;

}  // namespace

// Address: 0x029AEC60
void TrackingMgr::calc(
    const sead::BoundBox2f* scroll_bound,
    s32 countdown_init,
    u8 zoom_target_flag,
    u32 suppress_camera_frame_tick,
    u8 scroll_info_flag)
{
    const u32 extra_flags = suppress_camera_frame_tick | scroll_info_flag;

    if (extra_flags == 0u)
    {
        InputMgr* const input = InputMgr::instance();
        if (input->isInputEnabled())
            mCameraFrameCount += 1;
    }

    mZoom = decomp::call<f32>(kZoomFromScrollBound, scroll_bound);

    bool keep_countdown_hold = false;
    if (countdown_init >= 0)
    {
        mFlag1E = zoom_target_flag;
        keep_countdown_hold = true;
        mTrackCountdownHold = static_cast<u32>(countdown_init) + 1u;
    }

    if (decomp::call<u32>(kCanTrack, this) != 0u)
    {
        keep_countdown_hold = true;
        mFlag1E = 0;
        mTrackCountdownHold = kTrackConfigApplyWord;
        if (extra_flags == 0u)
            decomp::call<void>(kTrackingMemberCalc, mMember, &mTrackCountdownHold);
    }
    else if (extra_flags == 0u)
    {
        if (mTrackCountdown > 0u)
            mTrackCountdown -= 1u;
        decomp::call<void>(kTrackingMemberCalc, mMember, &mTrackCountdownHold);
    }

    if (!keep_countdown_hold && mMember->mCalcState == 0u)
    {
        mFlag1E = 0;
        mTrackCountdownHold = 0u;
    }
}