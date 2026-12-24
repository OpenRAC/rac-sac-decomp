/* func_0012B9A0 -- 2936 bytes.
 *
 * A function of the boot executable at 0x0012B9A0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reads the coefficients of a lossless residual block from a bit stream, one
 * bit plane after the other. A list of groups and single coefficients tells
 * which positions still wait: a set bit splits a group, or reads the low bits
 * and the sign of a coefficient that starts in this plane, and coefficients
 * that start later are put in front of the list. The last plane adds values of
 * 1 or -1. The stream position is stored back, and the values are copied to the
 * output in block order, except for the first one, which is left alone.
 *
 * With no bit planes the first plane value is computed from a negative shift
 * count, as in the retail code, and is not used.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/ReadBPLossless.c.
 */

typedef unsigned int Quad __attribute__((mode(TI)));

typedef struct {
    unsigned int bits;
    const unsigned int *cur;
    unsigned int bitlen;
} VarBits;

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

/* Keeps a coefficient for the next plane, or reads its low bits and its sign. */
#define ReadCoefficient() \
{ \
    if (GetBit(word)) { \
        *--first = (index << 2) + 3; \
    } else { \
        short value; \
        GetBits(value, short, width, 0xFFFFFFFF >> (32 - width)); \
        value |= msb; \
        ((unsigned short *)block.quads)[index] = GetBit(word) ? -value : value; \
    } \
}

/* The same for the last plane, where every new coefficient is 1 or -1. */
#define ReadUnit() \
    if (GetBit(word)) \
        *--first = (index << 2) + 3; \
    else \
        ((unsigned short *)block.quads)[index] = GetBit(word) ? -1 : 1;

void func_0012B9A0(unsigned int *out, VarBits *stream)
{
    unsigned char list[0x90];
    union {
        Quad quads[8];
        unsigned int words[32];
        unsigned short values[64];
    } block;
    unsigned char *first;
    unsigned char *last;
    unsigned char *entry;
    unsigned char planes;
    unsigned char width;
    short msb;
    unsigned int bits;
    const unsigned int *cur;
    unsigned int bitlen;

    block.quads[0] = 0;
    block.quads[1] = 0;
    block.quads[2] = 0;
    block.quads[3] = 0;
    block.quads[4] = 0;
    block.quads[5] = 0;
    block.quads[6] = 0;
    block.quads[7] = 0;

    bitlen = stream->bitlen;
    cur = stream->cur;
    bits = stream->bits;

    GetBits(planes, unsigned char, 4, 15);

    first = list + 0x44;
    first[0] = 4 << 2;
    first[1] = 24 << 2;
    first[2] = 44 << 2;
    first[3] = (1 << 2) + 3;
    first[4] = (2 << 2) + 3;
    first[5] = (3 << 2) + 3;
    last = first + 6;
    msb = 1 << (planes - 1);

    for (width = planes; width > 1; msb >>= 1) {
        width--;
        entry = first;
        while (entry < last) {
            unsigned char index = *entry;
            unsigned int word;

            if (index && GetBit(word)) {
                switch (index & 3) {
                case 0:
                    index >>= 2;
                    *entry = ((index + 4) << 2) + 1;
                    goto four;
                case 1:
                    index >>= 2;
                    *entry = (index << 2) + 2;
                    *last++ = ((index + 4) << 2) + 2;
                    *last++ = ((index + 8) << 2) + 2;
                    *last++ = ((index + 12) << 2) + 2;
                    continue;
                case 2:
                    index >>= 2;
                    *entry++ = 0;
                four:
                    ReadCoefficient();
                    index++;
                    ReadCoefficient();
                    index++;
                    ReadCoefficient();
                    index++;
                    ReadCoefficient();
                    continue;
                case 3: {
                    short value;

                    index >>= 2;
                    GetBits(value, short, width, 0xFFFFFFFF >> (32 - width));
                    value |= msb;
                    ((unsigned short *)block.quads)[index] = GetBit(word) ? -value : value;
                    *entry = 0;
                    break;
                }
                }
            }
            entry++;
        }
    }

    if (planes) {
        entry = first;
        while (entry < last) {
            unsigned char index = *entry;
            unsigned int word;

            if (index && GetBit(word)) {
                switch (index & 3) {
                case 0:
                    index >>= 2;
                    *entry = ((index + 4) << 2) + 1;
                    goto four_units;
                case 1:
                    index >>= 2;
                    *entry = (index << 2) + 2;
                    *last++ = ((index + 4) << 2) + 2;
                    *last++ = ((index + 8) << 2) + 2;
                    *last++ = ((index + 12) << 2) + 2;
                    continue;
                case 2:
                    index >>= 2;
                    *entry++ = 0;
                four_units:
                    ReadUnit();
                    index++;
                    ReadUnit();
                    index++;
                    ReadUnit();
                    index++;
                    ReadUnit();
                    continue;
                case 3:
                    index >>= 2;
                    ((unsigned short *)block.quads)[index] = GetBit(word) ? -1 : 1;
                    *entry = 0;
                    break;
                }
            }
            entry++;
        }
    }

    stream->bitlen = bitlen;
    stream->bits = bits;
    stream->cur = cur;

    ((unsigned short *)out)[1] = ((unsigned short *)block.quads)[1];
    out[1] = block.words[2];
    out[2] = block.words[4];
    out[3] = block.words[6];
    out[4] = block.words[1];
    out[5] = block.words[3];
    out[6] = block.words[5];
    out[7] = block.words[7];
    out[8] = block.words[12];
    out[9] = block.words[22];
    out[10] = block.words[8];
    out[11] = block.words[10];
    out[12] = block.words[13];
    out[13] = block.words[23];
    out[14] = block.words[9];
    out[15] = block.words[11];
    out[16] = block.words[14];
    out[17] = block.words[16];
    out[18] = block.words[24];
    out[19] = block.words[26];
    out[20] = block.words[15];
    out[21] = block.words[17];
    out[22] = block.words[25];
    out[23] = block.words[27];
    out[24] = block.words[18];
    out[25] = block.words[20];
    out[26] = block.words[28];
    out[27] = block.words[30];
    out[28] = block.words[19];
    out[29] = block.words[21];
    out[30] = block.words[29];
    out[31] = block.words[31];
}
