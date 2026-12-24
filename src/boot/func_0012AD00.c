/* func_0012AD00 -- 864 bytes.
 *
 * A function of the boot executable at 0x0012AD00; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Decodes the frequency values of one audio block from a bit stream. The
 * values come in runs; each run has a bit width of 0 to 15, and a width of 0
 * leaves zeros. The other values are read with that width and a sign bit and
 * multiplied by the scale of their band. Stores the stream position back at
 * the end.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EB2BD0.c.
 */

typedef struct {
    unsigned int bits;
    const unsigned int *cur;
    unsigned int bitlen;
} VarBits;

extern const unsigned char D_001B7978[16];  /* run lengths in groups of eight values */
extern void func_001278F8(void *target, int value, unsigned int bytes);

/* Reads the next bit of the stream held in bits, cur and bitlen. */
#define GetBit(word) \
    ((bitlen != 0) ? (word = bits & 1, bitlen--, bits >>= 1, word) : (word = *cur++, bitlen = 31, bits = word >> 1, word & 1))

/* Reads len bits of the stream; mask has the low len bits set. */
#define GetBits(value, type, len, mask) \
{ \
    if (bitlen >= (len)) { \
        value = (type)(bits & (mask)); \
        bits >>= (len); \
        bitlen -= (len); \
    } else { \
        unsigned int next = *cur++; \
        value = (type)((bits | (next << bitlen)) & (mask)); \
        bits = next >> ((len) - bitlen); \
        bitlen = bitlen + 32 - (len); \
    } \
}

/* Takes the scale of the next band. */
#define NextBand() \
{ \
    scale = scales[band]; \
    negative_scale = -scale; \
    band++; \
}

void func_0012AD00(float *values, unsigned int count, VarBits *stream, const float *scales,
                   const unsigned int *bands)
{
    float *out;
    float scale = 0.0f;
    float negative_scale = 0.0f;
    unsigned int band = 0;
    unsigned int position;
    unsigned int end;
    unsigned int width;
    unsigned int value;
    unsigned int word;
    unsigned int bits;
    const unsigned int *cur;
    unsigned int bitlen;

    cur = stream->cur;
    bits = stream->bits;
    bitlen = stream->bitlen;

    while (bands[band] * 2 < 2)
        NextBand();
    out = values + 2;
    position = 2;
    while (position < count) {
        if (GetBit(word)) {
            GetBits(end, unsigned int, 4, 15);
            end = position + D_001B7978[end] * 8;
        } else {
            end = position + 8;
        }
        if (end > count)
            end = count;
        GetBits(width, unsigned int, 4, 15);
        if (width == 0) {
            word = end - position;          /* number of words that stay zero */
            func_001278F8(out, 0, word * 4);
            out += word;
            position = end;
            while (bands[band] * 2 < position)
                NextBand();
        } else {
            while (position < end) {
                if (position == bands[band] * 2)
                    NextBand();
                GetBits(value, unsigned int, width, 0xFFFFFFFF >> (32 - width));
                if (value) {
                    float sample = (int)value;

                    *out++ = GetBit(word) ? sample * negative_scale : sample * scale;
                } else {
                    *out++ = 0.0f;
                }
                position++;
            }
        }
    }

    stream->cur = cur;
    stream->bits = bits;
    stream->bitlen = bitlen;
}
