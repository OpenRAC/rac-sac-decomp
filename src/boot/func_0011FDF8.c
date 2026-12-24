/* func_0011FDF8 -- 968 bytes.
 *
 * A function of the boot executable at 0x0011FDF8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Unpacks the next row of 16-bit values of a movie frame when the last row is
 * used up. The first value is stored with a fixed number of bits, with a
 * separate sign bit when the bundle is signed. The other values follow in
 * groups of up to eight: four bits give the size of the differences in the
 * group, and each difference has its own sign bit. A size of zero repeats the
 * last value for the whole group. A count of zero closes the row.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EA9408.c.
 */
typedef struct {
    unsigned int bits;
    const unsigned int *next;
    unsigned int count;
} BitReader;

typedef struct {
    unsigned char *cursor;
    unsigned char *end;
    unsigned int value_bits;
    unsigned int is_signed;
    unsigned int reserved10[6];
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

/* Takes one bit of the stream; word is a scratch variable. */
#define GET_BIT(word)                                           \
    (count ? (word = bits & 1, --count, bits >>= 1, word)       \
           : (word = *next, count = 31, next++, bits = word >> 1, word & 1))

extern void func_00127B28(void *, int, unsigned int);

void func_0011FDF8(Bundle *bundle, BitReader *reader)
{
    if (bundle->cursor == bundle->end) {
        unsigned int count = reader->count;
        const unsigned int *next = reader->next;
        unsigned int bits = reader->bits;
        unsigned int length;

        GET_BITS(length, bundle->length_bits)
        if (length) {
            unsigned short *out = (unsigned short *)bundle->start;
            unsigned short value;
            short delta;

            if (bundle->is_signed) {
                GET_BITS(value, bundle->value_bits - 1)
                if (value) {
                    unsigned int word;

                    if (GET_BIT(word))
                        value = -value;
                }
            } else {
                GET_BITS(value, bundle->value_bits)
            }
            *out++ = value;
            bundle->cursor = bundle->start;
            bundle->end = bundle->start + length * 2;
            --length;
            while (length) {
                int group = length > 8 ? 8 : length;
                unsigned int delta_bits;

                GET_BITS(delta_bits, 4)
                if (delta_bits) {
                    int i;

                    for (i = group - 1; i != -1; --i) {
                        GET_BITS(delta, delta_bits)
                        if (delta) {
                            unsigned int word;

                            if (GET_BIT(word))
                                delta = -delta;
                        }
                        value += delta;
                        *out++ = value;
                    }
                } else {
                    func_00127B28(out, value, group * 2);
                    out += group;
                }
                length -= group;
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
