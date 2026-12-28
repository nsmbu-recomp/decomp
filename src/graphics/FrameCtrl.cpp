#include <graphics/FrameCtrl.h>

// Address: 0x024DEE24
FrameCtrl::FrameCtrl()
    : mFrameStart(0.0f)
    , mFrameEnd(1.0f)
    , mFrameMin(0.0f)
    , mFrameMax(1.0f)
    , mFrame(0.0f)
    , mRate(1.0f)
    , mFlag(cFlag_Repeat | cFlag_StartFrame)
{
}

// Address: 0x024DEEAC
void FrameCtrl::reset()
{
    if (mRate >= 0.0f)
        mFrame = mFrameStart;
    else
        mFrame = mFrameEnd;

    mFlag.reset(cFlag_LoopFrame | cFlag_HasLooped | cFlag_EndFrame | cFlag_IsStop);
    mFlag.set(cFlag_StartFrame);
}

// Address: 0x024DEED4
void FrameCtrl::setPlayMode(PlayMode mode)
{
    switch (mode)
    {
    case cMode_NoRepeat:
        mFlag.reset(cFlag_Repeat);
        return;
    case cMode_Repeat:
        mFlag.set(cFlag_Repeat);
        return;
    }
}

// Address: 0x024DEF04
void FrameCtrl::play()
{
    {
        f32 frame = mFrame;
        if (frame < mFrameStart)
            frame = mFrameStart;
        else if (frame > mFrameEnd)
            frame = mFrameEnd;

        mFrame = frame;
    }
    mFlag.reset(cFlag_LoopFrame | cFlag_EndFrame);

    if (mFlag.isOn(cFlag_StartFrame))
    {
        mFlag.reset(cFlag_StartFrame);
        return;
    }

    if (mFlag.isOff(cFlag_Repeat) && mFlag.isOn(cFlag_IsStop))
        return;

    if (mFrameStart == mFrameEnd)
    {
        if (mFlag.isOn(cFlag_Repeat))
            mFlag.set(cFlag_LoopFrame | cFlag_HasLooped);

        else
            mFlag.set(cFlag_EndFrame | cFlag_IsStop);

        return;
    }

    if (mRate == 0.0f)
        return;

    mFrame += mRate;

    if (mFlag.isOn(cFlag_Repeat))
    {
        if (mRate >= 0.0f)
        {
            if (mFrame >= mFrameEnd)
            {
                f32 frame_end = mFrameEnd;
                f32 frame_step = frame_end - mFrameMin;
                mFlag.set(cFlag_LoopFrame | cFlag_HasLooped);

                if (frame_step <= 0.0f)
                    mFrame = frame_end;

                else
                {
                    f32 frame = mFrame;
                    do
                    {
                        frame -= frame_step;
                    } while (frame >= frame_end);
                    mFrame = frame;
                }
            }
        }
        else
        {
            if (mFrame <= mFrameStart)
            {
                f32 frame_start = mFrameStart;
                f32 frame_step = mFrameMax - frame_start;
                mFlag.set(cFlag_LoopFrame | cFlag_HasLooped);

                if (frame_step <= 0.0f)
                    mFrame = frame_start;

                else
                {
                    f32 frame = mFrame;
                    do
                    {
                        frame += frame_step;
                    } while (frame <= frame_start);
                    mFrame = frame;
                }
            }
        }
    }
    else
    {
        if (mFrame >= mFrameEnd)
        {
            mFrame = mFrameEnd;
            mFlag.set(cFlag_EndFrame | cFlag_IsStop);
        }
        else if (mFrame <= mFrameStart)
        {
            mFrame = mFrameStart;
            mFlag.set(cFlag_EndFrame | cFlag_IsStop);
        }
    }
}

// Address: 0x024DF0B8
bool FrameCtrl::checkFrame(f32 frame) const
{
    if (mFrameStart == mFrameEnd)
        return frame < mFrameStart;

    if (mFlag.isOn(cFlag_StartFrame))
        return false;

    f32 test_frame = frame;
    if (test_frame < mFrameStart)
        test_frame = mFrameStart;
    else if (test_frame > mFrameEnd)
        test_frame = mFrameEnd;

    f32 prev_frame;
    f32 next_frame;

    if (mFrame < mFrameStart)
    {
        prev_frame = mFrameStart;
        next_frame = mFrameStart + mRate;
    }
    else
    {
        f32 current = mFrame;
        if (current > mFrameEnd)
            current = mFrameEnd;

        prev_frame = current;
        next_frame = prev_frame + mRate;
    }

    if (mFlag.isOn(cFlag_Repeat))
    {
        if (mRate >= 0.0f)
        {
            if (prev_frame <= test_frame && test_frame < next_frame)
                return true;

            if (next_frame < mFrameEnd)
                return false;

            f32 wrap_limit = next_frame - (mFrameEnd - mFrameMin);
            return test_frame < wrap_limit;
        }

        if (next_frame < test_frame && test_frame <= prev_frame)
            return true;

        if (next_frame > mFrameStart)
            return false;

        f32 wrap_bound = next_frame + (mFrameMax - mFrameStart);
        return wrap_bound < test_frame;
    }

    f32 compare_next = next_frame;
    if (compare_next < mFrameStart)
        compare_next = mFrameStart;
    else if (compare_next > mFrameEnd)
        compare_next = mFrameEnd;

    if (mRate >= 0.0f)
        return prev_frame <= test_frame && test_frame < compare_next;

    return prev_frame >= test_frame && test_frame > compare_next;
}
