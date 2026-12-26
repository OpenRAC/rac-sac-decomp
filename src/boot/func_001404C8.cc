/* func_001404C8 -- 836 bytes.
 *
 * Brings the current marker of a playing channel up to date with the play
 * position. After a jump it only looks for the marker that comes next.
 * Otherwise it passes over every marker between the last position and the
 * present one, forwards or backwards by the sign of the frequency, and reports
 * each one that belongs to the current part of the sound to the callback of the
 * channel. When the sound has looped it starts again at the other end of the
 * list. Always returns 0.
 *
 * The retail code also sets the flag of the backward case before its test and
 * sets it again in the test, tests the frequency and the place of the marker a
 * second time inside the loop after a jump, and stores the position even when it
 * could not be read and is still unset.
 */

struct Marker {
    Marker *mNext;              /* 0x00 */
    Marker *mPrevious;          /* 0x04 */
    char pad_08[0xC];
    unsigned int mOffset;       /* 0x14 */
    int mPart;                  /* 0x18 */
    int mIndex;                 /* 0x1C */
};

class SoundI {
public:
    char pad_00[0x84];
    int mPartCount;             /* 0x84 */
    char pad_88[0xC];
    int mCurrentPart;           /* 0x94 */
    char pad_98[0x8];
    SoundI *mData;              /* 0xA0 */
    char pad_A4[0x58];
    int mMarkerCount;           /* 0xFC */
    Marker *mFirst;             /* 0x100 */
    Marker *mLast;              /* 0x104 */
};

struct ChannelReal {
    char pad_00[0x14];
    SoundI *mSound;             /* 0x14 */
};

class ChannelI {
public:
    int func_001404C8(bool jumped);
    int func_00145190(unsigned int *position, unsigned int unit);
    char pad_00[0x34];
    ChannelReal *mRealChannel;  /* 0x34 */
    char pad_38[0x3C];
    int mHandle;                /* 0x74 */
    char pad_78[0x10];
    Marker *mMarker;            /* 0x88 */
    unsigned int mLastPosition; /* 0x8C */
    char pad_90[0x40];
    float mFrequency;           /* 0xD0 */
    char pad_D4[0xE0];
    int (*mCallback)(int handle, int type, int first, int second); /* 0x1B4 */
};

int ChannelI::func_001404C8(bool jumped)
{
    unsigned int position;
    SoundI *sound = mRealChannel->mSound;

    if (sound) {
        if (sound->mData) sound = sound->mData;
        if (sound->mFirst && sound->mMarkerCount && !mMarker) mMarker = sound->mFirst->mNext;
        if (mMarker) {
            if (func_00145190(&position, 2) == 0) {
                if (jumped) {
                    if (mFrequency > 0.0f) mMarker = sound->mFirst->mNext;
                    else mMarker = sound->mLast->mPrevious;
                    while ((mFrequency > 0.0f && mMarker->mOffset < position) ||
                           (mFrequency < 0.0f && mMarker->mOffset > position)) {
                        if (mFrequency > 0.0f) {
                            if (mMarker->mOffset >= position) break;
                            mMarker = mMarker->mNext;
                            if (mMarker == sound->mLast) break;
                        } else {
                            if (mMarker->mOffset <= position) break;
                            mMarker = mMarker->mPrevious;
                            if (mMarker == sound->mFirst) break;
                        }
                    }
                } else {
                    bool looped = false;

                    if ((mFrequency > 0.0f && position < mLastPosition) ||
                        (mFrequency < 0.0f && position > mLastPosition)) looped = true;
                    while ((mFrequency > 0.0f && mMarker->mOffset < position) ||
                           (mFrequency < 0.0f && mMarker->mOffset > position) || looped) {
                        if (mFrequency > 0.0f) {
                            if (mMarker != sound->mLast) {
                                Marker *next = mMarker->mNext;
                                bool report = true;

                                if (sound->mPartCount && mMarker->mPart != sound->mCurrentPart) report = false;
                                if (report) {
                                    if (mCallback) mCallback(mHandle, 2, mMarker->mIndex, 0);
                                }
                                mMarker = next;
                            }
                            if (looped && mMarker == sound->mLast) {
                                looped = false;
                                mMarker = sound->mFirst->mNext;
                            }
                        } else {
                            if (mMarker != sound->mFirst) {
                                Marker *previous = mMarker->mPrevious;
                                bool report = true;

                                if (!sound->mPartCount || mMarker->mPart == sound->mCurrentPart) report = true;
                                else report = false;
                                if (report) {
                                    if (mCallback) mCallback(mHandle, 2, mMarker->mIndex, 0);
                                }
                                mMarker = previous;
                            }
                            if (looped && mMarker == sound->mFirst) {
                                looped = false;
                                mMarker = sound->mLast->mPrevious;
                            }
                        }
                    }
                }
            }
            mLastPosition = position;
        }
    }
    return 0;
}
