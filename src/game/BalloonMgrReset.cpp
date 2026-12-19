#include <game/BalloonMgr.h>

// Address: 0x024B8EE4
void BalloonMgr::sub_024B8EE4()
{
    _1c = 0;
    mIsActive = true;
    _18 = 0;
    _14 = 0;
    _20 = 0;
    _10 = 0;
    _1d = 0;
    _24 = 0;
    mIsShadowkunCaught = false;

    for (s32 i = 0; i < 5; i++)
        mBalloonItemID[i].invalidate();
}
