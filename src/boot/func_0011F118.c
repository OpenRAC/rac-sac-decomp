/* func_0011F118 -- 780 bytes.
 *
 * A function of the boot executable at 0x0011F118; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Unpacks the next row of bytes of a movie frame when the last row is
 * used up. It reads the number of values from the bit stream, then two code
 * tables per value: the high four bits use a table chosen by the last high
 * value, the low four bits one fixed table. Each byte is converted from sign
 * and size to an offset of 128. A flag bit asks for one value that fills the
 * whole row. A count of zero closes the row.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EA8728.c.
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
    unsigned int code_bits;
    const unsigned char *codes;
    unsigned int count_bits;
    unsigned char *start;
} Bundle;

typedef struct {
    unsigned char symbols[16][16];
    unsigned int code_bits[16];
    const unsigned char *codes[16];
    unsigned int last;
} HighBits;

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
        left = left + 32 - (count);                                 \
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
        code = (codes)[(bits | word << left) & (0xFFFFFFFF >> (32 - (code_bits)))]; \
        value = (symbols)[code & 15];                                       \
        code >>= 4;                                                         \
        if (left >= code) {                                                 \
            bits >>= code;                                                  \
            left -= code;                                                   \
        } else {                                                            \
            bits = word >> (code - left);                                   \
            left = left + 32 - (code);                                  \
            next++;                                                         \
        }                                                                   \
    } \
}

void func_0011F118(Bundle *bundle, BitReader *reader, HighBits *high)
{
    unsigned int left;
    const unsigned int *next;
    unsigned int bits;
    int count;
    unsigned int flag;

    if (bundle->read != bundle->end)
        return;
    left = reader->left;
    next = reader->next;
    bits = reader->bits;
    GET_BITS(count, bundle->count_bits)
    if (count) {
        const unsigned char *symbols;
        const unsigned char *codes;
        unsigned char *out;
        unsigned int code_bits;
        unsigned int last;

        symbols = bundle->symbols;
        code_bits = bundle->code_bits;
        bundle->end = bundle->start + count;
        bundle->read = bundle->start;
        out = bundle->start;
        codes = bundle->codes;
        last = high->last;
        if (GET_BIT(flag))
            count = -count - 20;
        do {
            unsigned int code;
            unsigned char low;
            unsigned char value;

            count--;
            GET_CODE(value, code, high->codes[last], high->code_bits[last], high->symbols[last])
            last = value;
            GET_CODE(low, code, codes, code_bits, symbols)
            value = low | value << 4;
            *out++ = value & 0x80 ? -(value & 0x7F) - 128 : value | 0x80;
        } while (count > 0);
        if (count < -22)
            func_001278F8(bundle->start, *bundle->start, -(count + 21));
        high->last = last;
    } else {
        bundle->end = bundle->start;
        bundle->read = bundle->start + 4;
    }
    reader->next = next;
    reader->bits = bits;
    reader->left = left;
}
