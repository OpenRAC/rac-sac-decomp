/* func_001620A8 -- 836 bytes.
 *
 * Gives the position of a stream in the unit asked for: 1 for milliseconds,
 * 2 for samples or 4 for bytes. Three more units ask for the same three inside
 * the current part of the sound, and two give the number of that part in the
 * list of parts and the number of its sound. For these five the parts are
 * counted off, each with the length of its sound, or with the length that the
 * codec gives for it when a field of the sound asks for that. Any other unit is
 * passed on to the sound. Returns 37 without a place for the result, without a
 * sound or without a list of parts when one is needed, the error of the codec,
 * or 0. An unknown sample format is not reported.
 *
 * Reconstructed form, a start value given twice: the counter of the loop is set
 * to 0 at its declaration and again in the loop, and nothing reads the first
 * value. The compiler keeps one of the two. The registers show it: the retail
 * code copies the start value from the number of the part, which is 0 too. With
 * one start value the counter is cleared directly, and the number of the part
 * and the stream have each other's saved register.
 *
 * Reconstructed form, two equal cases: the formats 9 and 10 are two cases with
 * the same statements. The compiler joins the two bodies after it has given out
 * the registers, so the retail code holds the statements once. The registers
 * show that there were two: the compiler serves the variables in the order of
 * their number of uses, and with one common body the place for the result comes
 * behind the first sound pointer and the counter of the loop.
 */

struct Description {
    char mName[0x100];          /* 0x000 */
    int mFormat;                /* 0x100 */
    int mChannels;              /* 0x104 */
    int mFrequency;             /* 0x108 */
    unsigned int mLengthBytes;  /* 0x10C */
    unsigned int mLength;       /* 0x110 */
    unsigned int mBlockAlign;   /* 0x114 */
    int mLoopStart;             /* 0x118 */
    int mLoopEnd;               /* 0x11C */
    unsigned int mMode;         /* 0x120 */
    unsigned int mSpeakers;     /* 0x124 */
};

struct Plugin {
    char pad_00[0x1C];
};

struct CodecState {
    char pad_00[0x58];
};

class Codec : public Plugin, public CodecState {
public:
    int (*mDescribe)(CodecState *state, int index, Description *description);  /* 0x74 */
};

struct Part {
    int mIndex;                 /* 0x0 */
    int unk_4;
};

class SoundI {
public:
    char pad_00[0x14];
    int mFormat;                /* 0x14 */
    char pad_18[0xC];
    unsigned int mLength;       /* 0x24 */
    char pad_28[0x14];
    Codec *mCodec;              /* 0x3C */
    int mChannels;              /* 0x40 */
    int unk_44;
    float mRate;                /* 0x48 */
    char pad_4C[0x34];
    SoundI **mSounds;           /* 0x80 */
    SoundI *unk_84;             /* 0x84 */
    char pad_88[0x10];
    Part *mParts;               /* 0x98 */
    int mPartCount;             /* 0x9C */
};

extern "C" {
extern int func_00152420(int format, int *bits);
extern int func_00170298(SoundI *sound, unsigned int *position, int unit);
}

/* Converts a number of samples to a number of bytes for all channels. */
static inline int SamplesToBytes(unsigned int samples, unsigned int *bytes, int channels, int format)
{
    int bits = 0;

    func_00152420(format, &bits);
    if (bits) {
        *bytes = (unsigned long long)samples * bits / 8;
    } else {
        switch (format) {
        case 6:
            *bytes = (samples + 13) / 14 * 8;
            break;
        case 7:
            *bytes = (samples + 63) / 64 * 36;
            break;
        case 8:
            *bytes = (samples + 27) / 28 * 16;
            break;
        case 9:
            *bytes = samples;
            return 0;
        case 10:
            *bytes = samples;
            return 0;
        case 0:
            *bytes = 0;
            break;
        default:
            return 25;
        }
    }
    *bytes *= channels;
    return 0;
}

class ChannelStream {
public:
    char pad_00[0x14];
    SoundI *mSound;             /* 0x14 */
    char pad_18[0x10];
    unsigned int mPosition;     /* 0x28 */
};

extern "C" int func_001620A8(ChannelStream *self, unsigned int *position, unsigned int unit)
{
    int inPart = 0;
    SoundI *sound;

    if (!position) return 37;
    sound = self->mSound;
    if (!sound) return 37;

    if (unit == 0x10000) {
        unit = 1;
        inPart = 1;
    } else if (unit == 0x20000) {
        unit = 2;
        inPart = 1;
    } else if (unit == 0x40000) {
        unit = 4;
        inPart = 1;
    } else if (unit == 0x80000 || unit == 0x100000) {
        inPart = 1;
    }
    if (inPart && !self->mSound->mParts) return 37;

    if (unit == 1 || unit == 2 || unit == 4 || unit == 0x80000 || unit == 0x100000) {
        int part = 0;
        int i = 0;
        unsigned int samples = self->mPosition;

        if (inPart) {
            for (i = 0; i < self->mSound->mPartCount; i++) {
                SoundI *current = self->mSound->mSounds[self->mSound->mParts[i].mIndex];
                unsigned int length = 0;

                if (current) {
                    if (self->mSound->unk_84) {
                        Description description;
                        int result = sound->mCodec->mDescribe(sound->mCodec, sound->mParts[i].mIndex, &description);

                        if (result != 0) return result;
                        length = description.mLength;
                    } else {
                        length = current->mLength;
                    }
                }
                if (samples < length) break;
                samples -= length;
                part++;
            }
        }
        if (unit == 0x80000) {
            *position = part;
        } else if (unit == 0x100000) {
            *position = self->mSound->mParts[part].mIndex;
        } else if (unit == 2) {
            *position = samples;
        } else if (unit == 4) {
            SamplesToBytes(samples, position, self->mSound->mChannels, self->mSound->mFormat);
        } else if (unit == 1) {
            *position = (unsigned int)((float)samples / self->mSound->mRate * 1000.0f);
        }
    } else {
        return func_00170298(sound, position, unit);
    }
    return 0;
}
