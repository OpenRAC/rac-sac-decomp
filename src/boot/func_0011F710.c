/* func_0011F710 -- 568 bytes.
 *
 * A function of the boot executable at 0x0011F710; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Unpacks the next row of four-bit values of a movie frame when the last row
 * is used up, one value per byte. It reads the number of values from the bit
 * stream, then one code table symbol per value. A flag bit asks for one value
 * that fills the whole row. A count of zero closes the row.
 *
 * The retail code masks the four-bit fill value to a byte once more before it
 * fills the row.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EA8D20.c.
 */

typedef struct {
    unsigned int bits;
    const unsigned int *next;
    unsigned int count;
} BitReader;

typedef struct {
    unsigned char *cursor;
    unsigned char *end;
    unsigned int reserved08[2];
    unsigned char symbols[16];
    unsigned int code_bits;
    const unsigned char *codes;
    unsigned int length_bits;
    unsigned char *start;
} Bundle;

#define LOW_BITS(n) (0xFFFFFFFF >> (32 - (n)))

/* Takes the next n bits of the stream; bits, next and count hold the reader. */
#define GET_BITS(value, n)                                      \
{ \
    if (count >= (n)) {                                         \
        value = bits & LOW_BITS(n);                             \
        bits >>= (n);                                           \
        count -= (n);                                           \
    } else {                                                    \
        unsigned int word = *next;                              \
        value = (bits | (word << count)) & LOW_BITS(n);         \
        bits = word >> ((n) - count);                           \
        count = count + 32 - (n);                               \
        next++;                                                 \
    } \
}

/* Decodes one symbol: an entry of codes is a symbol index and a code length. */
#define GET_SYMBOL(value, table, symbols, n)                    \
    {                                                           \
        unsigned int entry;                                     \
                                                                \
        if (count >= (n)) {                                     \
            entry = (table)[bits & LOW_BITS(n)];                \
            value = (symbols)[entry & 15];                      \
            entry >>= 4;                                        \
            bits >>= entry;                                     \
            count -= entry;                                     \
        } else {                                                \
            unsigned int word = *next;                          \
                                                                \
            entry = (table)[(bits | (word << count)) & LOW_BITS(n)];\
            value = (symbols)[entry & 15];                      \
            entry >>= 4;                                        \
            if (count >= entry) {                               \
                bits >>= entry;                                 \
                count -= entry;                                 \
            } else {                                            \
                bits = word >> (entry - count);                 \
                count = count + 32 - entry;                     \
                next++;                                         \
            }                                                   \
        }                                                       \
    }

/* Takes one bit of the stream; word is a scratch variable. */
#define GET_BIT(word)                                           \
    (count ? (word = bits & 1, --count, bits >>= 1, word)       \
           : (word = *next, count = 31, next++, bits = word >> 1, word & 1))

extern void func_001278F8(void *, int, unsigned int);

void func_0011F710(Bundle *bundle, BitReader *reader)
{
    if (bundle->cursor == bundle->end) {
        unsigned int count = reader->count;
        const unsigned int *next = reader->next;
        unsigned int bits = reader->bits;
        unsigned int length;

        GET_BITS(length, bundle->length_bits)
        if (length) {
            unsigned int word;
            unsigned int value; /* the width of a code, or the value that fills the row */

            bundle->cursor = bundle->start;
            bundle->end = bundle->start + length;
            if (!GET_BIT(word)) {
                unsigned char *out;
                const unsigned char *codes;

                out = bundle->start;
                codes = bundle->codes;
                value = bundle->code_bits;
                do {
                    --length;
                    GET_SYMBOL(*out++, codes, bundle->symbols, value)
                } while (length);
            } else {
                GET_BITS(value, 4)
                func_001278F8(bundle->start, (unsigned char)value, length);
            }
        } else {
            bundle->end = bundle->start;
            bundle->cursor = bundle->start + 4;
        }
        reader->next = next;
        reader->bits = bits;
        reader->count = count;
    }
}
