/* func_0012B060 -- 1264 bytes.
 *
 * Decodes one block of compressed audio: reads the scales of the bands and
 * the quantized values from the bit stream, applies the inverse transform and
 * writes 16-bit samples, interleaved for two channels. Values outside the
 * 16-bit range are clamped. Returns the number of bytes read, worked out from
 * the place in the stream in bits: the retail code keeps the shift to bits and
 * the shift back. It also clears the bit count of the stream at the end, a store
 * that no instruction reads.
 *
 * Ported from OpenRAC/rac5-sm-decomp, src/boot/func_01EB2F30.c.
 */

typedef unsigned int u128 __attribute__((mode(TI)));
typedef u128 Quad;

typedef struct {
    unsigned int bits;
    const unsigned int *cur;
    unsigned int bitlen;
    const unsigned int *start;
} VarBits;

extern const float D_001B79F0[256];         /* scale of a band */
extern const float D_001B7DF0[32];          /* powers of two */
extern void func_0012AD00(float *values, unsigned int count, VarBits *stream, const float *scales,
                          const unsigned int *bands);
extern void func_0012DD20(int count, int direction, float *data, int *work, float *weights);
extern void func_00131850(int count, int direction, float *data, int *work, float *weights);

/* Puts the words a and b side by side into the low half of a quadword, b in the lowest place. */
static __inline__ u128 EePextlw(int a, int b)
{
    u128 r;

    __asm__("pextlw %0,%1,%2" : "=r"(r) : "r"(a), "r"(b));
    return r;
}

/* Packs the low halfwords of the four words of a into the low half of a quadword; the high half is zero. */
static __inline__ u128 EePpach(u128 a)
{
    u128 r;

    __asm__("ppach %0,$0,%1" : "=r"(r) : "r"(a));
    return r;
}

/* Reads len bits of the stream; mask has the low len bits set. */
#define GetBits(value, type, stream, len, mask) \
{ \
    if ((stream).bitlen >= (len)) { \
        value = (type)((stream).bits & (mask)); \
        (stream).bits >>= (len); \
        (stream).bitlen -= (len); \
    } else { \
        unsigned int next = *(stream).cur; \
        value = (type)(((stream).bits | (next << (stream).bitlen)) & (mask)); \
        (stream).bits = next >> ((len) - (stream).bitlen); \
        (stream).bitlen = (stream).bitlen + 32 - (len); \
        (stream).cur++; \
    } \
}

/* Reads a float with a 5-bit exponent, a 23-bit mantissa and a sign. */
#define GetFloat(result, stream) \
{ \
    float number; \
    GetBits(i, unsigned int, stream, 29, 0x1FFFFFFF); \
    number = (float)(int)((i & ~0x10000000) >> 5) * D_001B7DF0[i & 31]; \
    if (i & 0x10000000) \
        number = -number; \
    result = number; \
}

unsigned int func_0012B060(unsigned int count, float scale, unsigned int channels, unsigned int flags,
                           void *work, void *weights, short *samples, const unsigned char *input,
                           unsigned int band_count, unsigned int *bands)
{
    float scales[25];
    VarBits stream;
    float values[4096];
    float *data;
    unsigned int channel;
    unsigned int i;                         /* packed number, then band */

    stream.start = (const unsigned int *)input;
    stream.cur = (const unsigned int *)input;
    stream.bitlen = 0;
    stream.bits = 0;
    if (flags & 1) {
        unsigned int skipped;

        GetBits(skipped, unsigned int, stream, 2, 3);
    }

    data = values;
    for (channel = 0; channel < channels; channel++) {
        GetFloat(data[0], stream);
        GetFloat(data[1], stream);
        for (i = 0; i < band_count; i++) {
            unsigned int index;

            GetBits(index, unsigned int, stream, 8, 255);
            scales[i] = D_001B79F0[index];
        }
        func_0012AD00(data, count, &stream, scales, bands);
        if (flags & 1)
            func_0012DD20(count, 1, data, work, weights);
        else
            func_00131850(count, -1, data, work, weights);
        data += count;
    }

    if (channels == 1) {
        const float *from = values;
        long *out = (long *)samples;
        Quad low = 0xFFFF8000FFFF8000FFFF8000FFFF8000;
        Quad high = 0x00007FFF00007FFF00007FFF00007FFF;

        unsigned int left;

        for (left = count; left; left -= 4) {
            int sample1 = from[1] * scale;
            int sample0 = from[0] * scale;
            int sample3 = from[3] * scale;
            int sample2 = from[2] * scale;
            Quad all;

            all = __builtin_pcpyld(EePextlw(sample3, sample2), EePextlw(sample1, sample0));
            all = __builtin_pminw(all, high);
            all = __builtin_pmaxw(all, low);
            *out++ = EePpach(all);
            from += 4;
        }
    } else {
        const float *from = values;
        long *out = (long *)samples;
        Quad low = 0xFFFF8000FFFF8000FFFF8000FFFF8000;
        Quad high = 0x00007FFF00007FFF00007FFF00007FFF;

        unsigned int left;

        for (left = count; left; left -= 2) {
            int left1 = from[1] * scale;
            int left0 = from[0] * scale;
            int right1 = from[count + 1] * scale;
            int right0 = from[count] * scale;
            Quad all;

            all = __builtin_pextlw(EePextlw(right1, right0), EePextlw(left1, left0));
            all = __builtin_pminw(all, high);
            all = __builtin_pmaxw(all, low);
            *out++ = EePpach(all);
            from += 2;
        }
    }

    stream.bitlen = 0;
    return (((const unsigned char *)stream.cur - (const unsigned char *)stream.start) * 8 - stream.bitlen) / 8;
}
