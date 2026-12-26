/* func_00171F20 -- 512 bytes.
 *
 * Sets the play position of a voice, given in samples, bytes or milliseconds.
 * The position is changed to samples, limited to the length of the sound, and
 * kept in the voice. Returns 25 for another unit, the error of the sound when
 * its length is not known, otherwise 0, also without a sound.
 *
 * The formats 9 and 10 are two cases with the same statements.
 * The compiler joins the two bodies after it has given out the registers, so the
 * retail code holds the statements once. The registers show that there were two:
 * the compiler serves the variables in the order of their number of uses, and
 * with one common body the format comes before the two lengths.
 */

extern "C" int func_00152420(int format, int *bits);

/* Turns a number of bytes into a number of samples. */
static inline int SamplesFromBytes(unsigned int bytes, unsigned int *samples, int channels, int format)
{
    int bits = 0;

    if (!channels) return 37;
    func_00152420(format, &bits);
    if (bits) {
        *samples = (unsigned long long)bytes * 8 / bits;
    } else {
        switch (format) {
        case 6:
            *samples = bytes * 14 / 8;
            break;
        case 7:
            *samples = bytes * 64 / 36;
            break;
        case 8:
            *samples = bytes * 28 / 16;
            break;
        case 9:
            *samples = bytes;
            return 0;
        case 10:
            *samples = bytes;
            return 0;
        case 0:
            *samples = 0;
            break;
        default:
            return 25;
        }
    }
    *samples /= channels;
    return 0;
}

class Sound {
public:
    char pad_000[0x14];
    int format;                 /* 0x014 */
    char pad_018[0x28];
    int channels;               /* 0x040 */
    int unk_44;
    float rate;                 /* 0x048 */
    char pad_04C[0xE4];         /* the table of methods follows at 0x130 */

    virtual int v1();
    virtual int v2();
    virtual int v3();
    virtual int v4();
    virtual int v5();
    virtual int v6();
    virtual int v7();
    virtual int v8();
    virtual int v9();
    virtual int v10();
    virtual int v11();
    virtual int v12();
    virtual int v13();
    virtual int v14();
    virtual int v15();
    virtual int v16();
    virtual int v17();
    virtual int v18();
    virtual int v19();
    virtual int v20();
    virtual int v21();
    virtual int v22();
    virtual int v23();
    virtual int getLength(unsigned int *length, unsigned int unit);
};

class Voice {
public:
    int func_00171F20(unsigned int position, unsigned int unit);

    char pad_00[0x14];
    Sound *sound;               /* 0x14 */
    char pad_18[0x10];
    unsigned int position;      /* 0x28 */
};

int Voice::func_00171F20(unsigned int position, unsigned int unit)
{
    unsigned int length;
    unsigned int samples;
    int result;

    if (unit != 1 && unit != 2 && unit != 4) return 25;
    if (sound) {
        samples = 0;
        result = sound->getLength(&length, 2);
        if (result) return result;

        if (unit == 2) {
            samples = position;
        } else if (unit == 4) {
            SamplesFromBytes(position, &samples, sound->channels, sound->format);
        } else if (unit == 1) {
            samples = (unsigned int)((float)position / 1000.0f * sound->rate);
        }
        if (samples >= length) samples = length;
        this->position = samples;
    }
    return 0;
}
