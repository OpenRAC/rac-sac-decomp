/* func_0011EE38 -- 732 bytes.
 *
 * Unpacks the next row of block types of a movie frame when the last row is
 * used up. It reads the number of values from the bit stream, then one code
 * per value. Symbols below 12 are block types; symbols 12 to 15 repeat the
 * last type 4, 8, 12 or 32 times, by words when the output is aligned. A flag
 * bit asks for one value that fills the whole row. A count of zero closes the
 * row.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EA8448.c.
 */

typedef struct {
    unsigned int bits;
    const unsigned int *next;
    unsigned int left;
} BitReader;

typedef struct {
    unsigned char *read;
    unsigned char *end;
    unsigned char fields08[8];
    unsigned char symbols[16];
    unsigned char code_bits;
    unsigned char fields21[3];
    const unsigned char *codes;
    unsigned int count_bits;
    unsigned char *start;
} Bundle;

extern const unsigned char D_001FC228[4]; /* lengths of the four kinds of runs */
extern void func_001278F8(void *destination, int value, unsigned int count);

#define GET_BITS(value, count)                                              \
{ \
    if (left >= (count)) {                                                  \
        value = bits & (0xFFFFFFFF >> (32 - (count)));                      \
        bits >>= (count);                                                   \
        left -= (count);                                                    \
    } else {                                                                \
        unsigned int word = *next;                                          \
        value = (bits | word << left) & (0xFFFFFFFF >> (32 - (count)));     \
        bits = word >> ((count) - left);                                    \
        left = left + 32 - (count);                                         \
        next++;                                                             \
    } \
}

#define GET_BIT(word)                                                       \
    (left ? (word = bits & 1, left--, bits >>= 1, word)                     \
          : (word = *next++, bits = word >> 1, left = 31, word & 1))

#define GET_CODE(value, code, codes, code_bits, symbols)                    \
{ \
    if (left >= (code_bits)) {                                              \
        code = (codes)[bits & (0xFFFFFFFF >> (32 - (code_bits)))];          \
        value = (symbols)[code & 15];                                       \
        code >>= 4;                                                         \
        bits >>= code;                                                      \
        left -= code;                                                       \
    } else {                                                                \
        unsigned int word = *next;                                          \
        code = (codes)[(bits | word << left)                                \
                       & (0xFFFFFFFF >> (32 - (code_bits)))];               \
        value = (symbols)[code & 15];                                       \
        code >>= 4;                                                         \
        if (left >= code) {                                                 \
            bits >>= code;                                                  \
            left -= code;                                                   \
        } else {                                                            \
            bits = word >> (code - left);                                   \
            left = left + 32 - code;                                        \
            next++;                                                         \
        }                                                                   \
    } \
}

void func_0011EE38(Bundle *bundle, BitReader *reader)
{
    unsigned int left;
    const unsigned int *next;
    unsigned int bits;
    unsigned int count;
    unsigned int flag;
    unsigned int code_bits;

    if (bundle->read != bundle->end)
        return;
    left = reader->left;
    next = reader->next;
    bits = reader->bits;
    GET_BITS(count, bundle->count_bits)
    if (count) {
        bundle->read = bundle->start;
        bundle->end = bundle->start + count;
        if (!GET_BIT(flag)) {
            const unsigned char *symbols;
            const unsigned char *codes;
            unsigned char *out;
            unsigned int last;

            code_bits = bundle->code_bits;
            out = bundle->start;
            codes = bundle->codes;
            last = 0;
            symbols = bundle->symbols;
            while (count) {
                unsigned char value;
                unsigned int code;

                GET_CODE(value, code, codes, code_bits, symbols)
                if (value >= 12) {
                    unsigned int fill = last | last << 8;

                    value = D_001FC228[value - 12];
                    fill |= fill << 16;
                    count -= value;
                    if ((unsigned int)out & 3) {
                        int more;

                        do {
                            *out = fill;
                            out++;
                            value--;
                            more = value != 0;
                        } while (more);
                        /* The game program has this loop, although the loop above stops at zero. */
                        while (value) {
                            *out = fill;
                            out++;
                            value--;
                        }
                    } else {
                        do {
                            *(unsigned int *)out = fill;
                            out += 4;
                            value -= 4;
                        } while (value);
                    }
                } else {
                    *out = value;
                    last = value;
                    out++;
                    count--;
                }
            }
        } else {
            GET_BITS(code_bits, 4)
            func_001278F8(bundle->start, code_bits, count);
        }
    } else {
        bundle->end = bundle->start;
        bundle->read = bundle->start + 4;
    }
    reader->next = next;
    reader->bits = bits;
    reader->left = left;
}
