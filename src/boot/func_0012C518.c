/* func_0012C518 -- 1440 bytes.
 *
 * A function of the boot executable at 0x0012C518; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reads the changes of a lossy 8 by 8 block from a bit stream, one bit plane
 * after the other from the highest. In each plane it first grows the
 * coefficients found before, then walks a list of groups that splits into
 * smaller groups and single coefficients, and adds each new coefficient with
 * its sign. Stops after the change with the given number, counted from 0, and
 * stores the stream position back.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EB43E8.c.
 */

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

/* Records a new coefficient, reads its sign and stops after the last change. */
#define NewCoefficient() \
{ \
    places[count++] = index; \
    coefficients[index] = GetBit(word) ? -msb : msb; \
    if (changes++ == last_change) \
        goto done; \
}

/* Keeps a coefficient for the next plane or adds it now. */
#define ReadCoefficient() \
{ \
    if (GetBit(word)) { \
        *--first = (index << 2) + 3; \
    } else { \
        NewCoefficient(); \
    } \
}

void func_0012C518(signed char *coefficients, VarBits *stream, int last_change)
{
    unsigned char list[0x90];
    unsigned char places[64];
    unsigned char *first;
    unsigned char *last;
    unsigned char *entry;
    unsigned char planes;
    unsigned char width;
    signed char msb;
    int changes;
    int count;
    int i;
    unsigned int bits;
    const unsigned int *cur;
    unsigned int bitlen;

    changes = 0;
    bitlen = stream->bitlen;
    cur = stream->cur;
    bits = stream->bits;

    GetBits(planes, unsigned char, 3, 7);
    planes++;

    first = list + 0x44;
    first[0] = 4 << 2;
    first[1] = 24 << 2;
    first[2] = 44 << 2;
    first[3] = 2;
    last = first + 4;
    msb = 1 << (planes - 1);
    count = 0;

    for (width = planes; width; width--, msb >>= 1) {
        for (i = 0; i < count; i++) {
            unsigned int word;

            if (GetBit(word)) {
                signed char *coefficient = &coefficients[places[i]];
                signed char value = *coefficient;
                short grown = value < 0 ? value - msb : value + msb;

                *coefficient = grown;
                if (changes++ == last_change)
                    goto done;
            }
        }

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
                case 3:
                    index >>= 2;
                    NewCoefficient();
                    *entry = 0;
                    break;
                }
            }
            entry++;
        }
    }

done:
    stream->cur = cur;
    stream->bits = bits;
    stream->bitlen = bitlen;
}
