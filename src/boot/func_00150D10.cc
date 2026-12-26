/* func_00150D10 -- 480 bytes.
 *
 * Gives the name and the position of a mark of a sound. The name is copied into
 * a buffer when there is one, and a mark without a name gives an empty text.
 * The position comes in the unit asked for: 1 for milliseconds, 2 for samples
 * or 4 for bytes. Returns 37 without a mark or without anything to fill,
 * otherwise 0.
 *
 * The formats 9 and 10 are two cases with the same statements.
 * The compiler joins the two bodies after it has given out the registers, so the
 * retail code holds the statements once. The registers show that there were two:
 * the compiler serves the variables in the order of their number of uses, and
 * with one common body the format comes before the two lengths.
 */

struct SyncPoint {
    char pad_00[0x10];
    const char *name;           /* 0x10 */
    unsigned int offset;        /* 0x14 */
};

extern "C" {
extern const char D_002011B0[];         /* "" */
extern int func_00152420(int format, int *bits);
extern char *func_00153328(char *to, const char *from, int count);
}

/* Turns a number of samples into a number of bytes for all channels. */
static inline int BytesFromSamples(unsigned int samples, unsigned int *bytes, int channels, int format)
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

class Sound {
public:
    int func_00150D10(SyncPoint *point, char *name, int size, unsigned int *offset, int unit);
    int getBytes(unsigned int samples, unsigned int *bytes)
    {
        return BytesFromSamples(samples, bytes, channels, format);
    }

    char pad_00[0x14];
    int format;                 /* 0x14 */
    char pad_18[0xC];
    unsigned int length;        /* 0x24 */
    char pad_28[0x4];
    unsigned int loopStart;     /* 0x2C */
    unsigned int loopLength;    /* 0x30 */
    char pad_34[0xC];
    int channels;               /* 0x40 */
    char pad_44[0x4];
    float rate;                 /* 0x48 */
};

int Sound::func_00150D10(SyncPoint *point, char *name, int size, unsigned int *offset, int unit)
{
    if (!point || (!name && !offset)) return 37;

    if (name) {
        if (point->name) {
            func_00153328(name, point->name, size);
        } else {
            func_00153328(name, D_002011B0, size);
        }
    }
    if (offset) {
        if (unit == 2) {
            *offset = point->offset;
        } else if (unit == 4) {
            getBytes(point->offset, offset);
        } else if (unit == 1) {
            *offset = (unsigned int)((float)point->offset * 1000.0f / rate);
        }
    }
    return 0;
}
