/* func_00120250 -- 6116 bytes.
 *
 * Decodes one plane of a movie frame. It opens the bundles of the plane from
 * the bit stream, refills their rows as they run out, and then fills every 8
 * by 8 block by its type: copy from the reference plane, run length pattern,
 * transform, single color, two colors, raw bytes or a block of double size.
 *
 * SYSTEM BLOCK: the two halves of every unaligned load are statements of their
 * own. The compiler keeps the halves of its own unaligned load together, where the
 * retail code has other instructions between them; docs/system-blocks.md has the
 * evidence and the plain form.
 *
 * The test for a missing row in the loop of doubled pixels is reconstructed:
 * the compiler removes it, because the first pixel overwrites its result. Its
 * trace is that the source and the second row stand in $a2 and $a3, in front of
 * the first row in $t0; without the test these three registers change places.
 * The variable run counts the pixels of a run and then holds the doubled pixel,
 * as in the source that this file derives from.
 *
 * Ported from OpenRAC/rac5-sm-decomp, src/boot/func_01EA9860.c.
 */

typedef struct {
    unsigned int bits;
    const unsigned int *next;
    unsigned int count;
    const unsigned int *start;
} BitReader;

typedef struct {
    void *cursor;
    void *end;
    unsigned int value_bits;
    unsigned int is_signed;
    unsigned char symbols[16];
    unsigned int code_bits;
    const unsigned char *codes;
    unsigned int length_bits;
    unsigned char *start;
} Bundle;

typedef struct {
    unsigned char symbols[16][16];
    unsigned int code_bits[16];
    const unsigned char *codes[16];
    unsigned int previous;
} HighTables;

/* An unaligned load of eight bytes in its two halves. */
static __inline__ unsigned long EeLoadLongLeft(const void *from)
{
    unsigned long value;

    __asm__("ldl %0,%1" : "=r"(value) : "m"(*(const unsigned long *)((const char *)from + 7)));
    return value;
}

static __inline__ unsigned long EeLoadLongRight(const void *from, unsigned long low)
{
    unsigned long value;

    __asm__("ldr %0,%1" : "=r"(value) : "m"(*(const unsigned long *)from), "0"(low));
    return value;
}

static __inline__ unsigned long load_unaligned(const void *from)
{
    unsigned long value = EeLoadLongLeft(from);

    value = EeLoadLongRight(from, value);
    return value;
}

extern const unsigned char D_001FE000[16][64];
extern const unsigned int D_001FC230[16];
extern const unsigned int D_001FC270[16];
extern const unsigned int D_001FC2B0[4];
extern const unsigned int D_001FC2C0[4];

extern void func_0011DE80(BitReader *reader, const unsigned char **codes, unsigned int *code_bits,
                          unsigned char *symbols);
extern void func_0011EE38(Bundle *bundle, BitReader *reader);
extern void func_0011F118(Bundle *bundle, BitReader *reader, HighTables *tables);
extern void func_0011F428(Bundle *bundle, BitReader *reader, HighTables *tables);
extern void func_0011F710(Bundle *bundle, BitReader *reader);
extern void func_0011F948(Bundle *bundle, BitReader *reader);
extern void func_0011FB40(Bundle *bundle, BitReader *reader);
extern void func_0011FDF8(Bundle *bundle, BitReader *reader);
extern void func_0012B9A0(short *out, BitReader *reader);
extern void func_0012CAB8(unsigned char *dest, int pitch, BitReader *reader, int last_change,
                                  const unsigned char *motion);
extern void func_0012DCA8(unsigned char *output, int pitch, const void *input, int quality);
extern void func_0012DCD0(unsigned char *output, int pitch, const void *input, int quality);
extern void func_0012D870(unsigned char *output, int pitch, const short *input, int quality,
                                   const unsigned char *prediction);

#define LOW_BITS(n) (0xFFFFFFFF >> (32 - (n)))

static __inline__ unsigned int EePlzcw(unsigned int value)
{
    unsigned int r;

    __asm__("plzcw %0,%1" : "=r"(r) : "r"(value));
    return r;
}

static __inline__ unsigned int bit_length(unsigned int value)
{
    value &= 0xFFFF;
    value = EePlzcw(value);
    return 31 - (unsigned char)value;
}
static inline void open_bundle(Bundle *bundle, unsigned int size, unsigned int bits, unsigned int sign,
                               unsigned char *buffer)
{
    bundle->length_bits = bit_length(size + 511);
    bundle->value_bits = bits;
    bundle->cursor = 0;
    bundle->end = 0;
    bundle->is_signed = sign;
    bundle->start = buffer;
}

static inline void read_codes(BitReader *reader, Bundle *bundle)
{
    func_0011DE80(reader, &bundle->codes, &bundle->code_bits, bundle->symbols);
}

static inline void read_table(BitReader *reader, HighTables *tables, unsigned int i)
{
    func_0011DE80(reader, &tables->codes[i], &tables->code_bits[i], tables->symbols[i]);
}

/* Takes the next n bits of the stream; bits, next and count hold the reader. */
#define GET_BITS(value, n)                                             \
{                                                                      \
    if (count >= (n)) {                                                \
        value = bits & LOW_BITS(n);                                    \
        bits >>= (n);                                                  \
        count -= (n);                                                  \
    } else {                                                           \
        unsigned int word = *next;                                     \
        value = (bits | (word << count)) & LOW_BITS(n);                \
        bits = word >> ((n) - count);                                  \
        count = count + 32 - (n);                                      \
        next++;                                                        \
    }                                                                  \
}

/* The same for the reader itself. */
#define READ_BITS(value, n)                                            \
{                                                                      \
    if (reader.count >= (n)) {                                         \
        value = reader.bits & LOW_BITS(n);                             \
        reader.bits >>= (n);                                           \
        reader.count -= (n);                                           \
    } else {                                                           \
        unsigned int word = *reader.next;                              \
        value = (reader.bits | (word << reader.count)) & LOW_BITS(n);  \
        reader.bits = word >> ((n) - reader.count);                    \
        reader.count = reader.count + 32 - (n);                        \
        reader.next++;                                                 \
    }                                                                  \
}

/* Takes one bit of the stream; word is a scratch variable. */
#define GET_BIT(word)                                                  \
    (count ? (word = bits & 1, --count, bits >>= 1, word)              \
           : (word = *next, count = 31, next++, bits = word >> 1, word & 1))

#define NEXT_BYTE(bundle) (*((unsigned char *)bundle.cursor)++)
#define NEXT_VALUE(bundle) (*((signed char *)bundle.cursor)++)
#define NEXT_SHORT(bundle) (*((unsigned short *)bundle.cursor)++)

/* Local copies of the reader for a longer run of reads. */
#define LOAD_READER()                                                  \
    unsigned int count = reader.count;                                 \
    const unsigned int *next = reader.next;                            \
    unsigned int bits = reader.bits;

#define SAVE_READER()                                                  \
    reader.next = next;                                                \
    reader.bits = bits;                                                \
    reader.count = count;

/* Fills pixels in the order of a pattern with runs of one color or of single colors. */
#define READ_RUNS(pattern)                                             \
    {                                                                  \
        i = 0;                                                         \
                                                                       \
        do {                                                           \
            if (GET_BIT(value)) {                                      \
                unsigned char color = NEXT_BYTE(colors);               \
                unsigned char length = NEXT_BYTE(runs);                \
                                                                       \
                run = length;                                          \
                while (run != -1) {                                    \
                    pixels[(pattern)[i++]] = color;                    \
                    --run;                                             \
                }                                                      \
            } else {                                                   \
                unsigned char length = NEXT_BYTE(runs);                \
                                                                       \
                run = length;                                          \
                while (run != -1) {                                    \
                    pixels[(pattern)[i++]] = NEXT_BYTE(colors);        \
                    --run;                                             \
                }                                                      \
            }                                                          \
        } while (i < 63);                                              \
        if (i == 63)                                                   \
            pixels[(pattern)[63]] = NEXT_BYTE(colors);                 \
    }

/* Row k of the pixels. */
#define PIXEL_ROW(k) (((unsigned long *)pixels)[k])

/* Row k of a block that is stored without a pitch. */
#define ROW(k) (from + (k) * 8)

/* Two pixels, each written twice. */
#define DOUBLE_PIXELS(pair) (((pair) << 8) | ((pair) & 0xFF) | (((pair) << 16) & 0xFF000000))

const unsigned char *func_00120250(unsigned char *dest, const unsigned char *reference, unsigned int width,
                                   unsigned int height, int pitch, const unsigned char *input,
                                   unsigned int key_frame, unsigned char *scratch, unsigned int scratch_offset,
                                   int step, unsigned char **buffers, unsigned int flags,
                                   unsigned int *output_count)
{
    Bundle types;
    Bundle double_types;
    Bundle colors;
    Bundle masks;
    Bundle x_moves;
    Bundle y_moves;
    Bundle intra_dc;
    Bundle inter_dc;
    Bundle runs;
    HighTables tables;
    short coefficients[64];
    unsigned char pixels[64] __attribute__((aligned(16)));
    BitReader reader;
    void (*read_colors)(Bundle *bundle, BitReader *reader, HighTables *tables);
    unsigned int x, y;
    int row_advance;
    unsigned int offset;
    unsigned int skipped;
    unsigned char *out;
    const unsigned char *ref;
    unsigned char *dirty;
    unsigned int i;

    out = dest;
    ref = reference;
    dirty = scratch;
    reader.start = (const unsigned int *)input;
    reader.next = (const unsigned int *)input;
    reader.count = 0;
    reader.bits = 0;
    row_advance = pitch * 8 - width;
    offset = 0;
    skipped = 0;
    if (flags & 0x8000)
        read_colors = func_0011F118;
    else
        read_colors = func_0011F428;

    open_bundle(&types, width >> 3, 4, 0, buffers[0]);
    open_bundle(&double_types, width >> 4, 4, 0, buffers[1]);
    open_bundle(&colors, (width >> 3) * 64, 8, 0, buffers[2]);
    open_bundle(&masks, (width >> 3) * 8, 8, 0, buffers[3]);
    open_bundle(&x_moves, width >> 3, 5, 16, buffers[4]);
    open_bundle(&y_moves, width >> 3, 5, 16, buffers[5]);
    open_bundle(&intra_dc, width >> 3, 11, 0, buffers[6]);
    open_bundle(&inter_dc, width >> 3, 11, 1024, buffers[7]);
    open_bundle(&runs, (width >> 3) * 48, 4, 0, buffers[8]);

    read_codes(&reader, &types);
    read_codes(&reader, &double_types);
    for (i = 0; i < 16; ++i)
        read_table(&reader, &tables, i);
    read_codes(&reader, &colors);
    tables.previous = 0;
    read_codes(&reader, &masks);
    read_codes(&reader, &x_moves);
    read_codes(&reader, &y_moves);
    read_codes(&reader, &runs);

    for (y = 0; y < height; y += 8) {
        func_0011EE38(&types, &reader);
        func_0011EE38(&double_types, &reader);
        read_colors(&colors, &reader, &tables);
        func_0011F948(&masks, &reader);
        func_0011FB40(&x_moves, &reader);
        func_0011FB40(&y_moves, &reader);
        func_0011FDF8(&intra_dc, &reader);
        func_0011FDF8(&inter_dc, &reader);
        func_0011F710(&runs, &reader);

        for (x = width; x != 0; x -= 8) {
            int type = NEXT_VALUE(types);

            if (type < 3) {
            switch (type) {
            case 0:
                {
                    const unsigned char *from_a, *from_b;
                    unsigned char *to_a, *to_b;

                    *(unsigned long *)out = *(const unsigned long *)ref;
                    to_a = out + pitch;
                    from_a = ref + pitch;
                    *(unsigned long *)to_a = *(const unsigned long *)from_a;
                    to_b = to_a + pitch;
                    from_b = from_a + pitch;
                    *(unsigned long *)to_b = *(const unsigned long *)from_b;
                    to_a = to_b + pitch;
                    from_a = from_b + pitch;
                    *(unsigned long *)to_a = *(const unsigned long *)from_a;
                    to_b = to_a + pitch;
                    from_b = from_a + pitch;
                    *(unsigned long *)to_b = *(const unsigned long *)from_b;
                    to_a = to_b + pitch;
                    from_a = from_b + pitch;
                    *(unsigned long *)to_a = *(const unsigned long *)from_a;
                    to_b = to_a + pitch;
                    from_b = from_a + pitch;
                    *(unsigned long *)to_b = *(const unsigned long *)from_b;
                    to_a = to_b + pitch;
                    from_a = from_b + pitch;
                    *(unsigned long *)to_a = *(const unsigned long *)from_a;
                    if (!dirty[offset >> 1])
                        ++skipped;
                }
                break;
            case 1:
                if (!((y >> 3) & 1)) {
                    int double_type = NEXT_VALUE(double_types);

                    if (double_type < 6) {
                    switch (double_type) {
                    case 3:
                        {
                            LOAD_READER()
                            int i;
                            int run;
                            const unsigned char *pattern;
                            unsigned int value;

                            GET_BITS(value, 4)
                            pattern = D_001FE000[value];
                            READ_RUNS(pattern)
                            {
                                unsigned int *to = (unsigned int *)out;
                                unsigned int *below = (unsigned int *)(out + pitch);
                                const unsigned short *from = (const unsigned short *)pixels;
                                for (i = 0; i < 8; ++i) {
                                    /* No pixel where a row is missing. Overwritten below, so the compiler removes the test. */
                                    if (from == 0 || below == 0)
                                        run = 0;
                                    run = from[0];
                                    run = DOUBLE_PIXELS(run);
                                    to[0] = run;
                                    below[0] = run;
                                    run = from[1];
                                    run = DOUBLE_PIXELS(run);
                                    to[1] = run;
                                    below[1] = run;
                                    run = from[2];
                                    run = DOUBLE_PIXELS(run);
                                    to[2] = run;
                                    below[2] = run;
                                    run = from[3];
                                    run = DOUBLE_PIXELS(run);
                                    to[3] = run;
                                    below[3] = run;
                                    from += 4;
                                    to = (unsigned int *)((unsigned char *)below + pitch);
                                    below = (unsigned int *)((unsigned char *)to + pitch);
                                }
                            }
                            SAVE_READER()
                        }
                        break;
                    case 5:
                        {
                            unsigned int quality;

                            coefficients[0] = NEXT_SHORT(intra_dc);
                            func_0012B9A0(coefficients, &reader);
                            READ_BITS(quality, 4)
                            func_0012DCD0(out, pitch, coefficients, quality);
                        }
                        break;
                    }
                    } else {
                    switch (double_type) {
                    case 6:
                        {
                            unsigned int color = NEXT_BYTE(colors);
                            unsigned int *to = (unsigned int *)out;
                            unsigned int row;

                            color |= color << 8;
                            color |= color << 16;
                            to[0] = color; to[1] = color; to[2] = color; to[3] = color;
                            to = (unsigned int *)((unsigned char *)to + pitch);
                            for (row = 0; row < 7; ++row) {
                                unsigned int *below;

                                below = (unsigned int *)((unsigned char *)to + pitch);
                                to[0] = color;
                                to[1] = color;
                                to[2] = color;
                                to[3] = color;
                                to = (unsigned int *)((unsigned char *)below + pitch);
                                below[0] = color;
                                below[1] = color;
                                below[2] = color;
                                below[3] = color;
                            }
                            to[0] = color; to[1] = color; to[2] = color; to[3] = color;
                        }
                        break;
                    case 8:
                        {
                            unsigned int first, second_color;
                            unsigned int *to = (unsigned int *)out;
                            unsigned int *below = (unsigned int *)(out + pitch);
                            unsigned int row;

                            first = NEXT_BYTE(colors);
                            first |= first << 8;
                            first |= first << 16;
                            second_color = NEXT_BYTE(colors);
                            second_color |= second_color << 8;
                            second_color |= second_color << 16;
                            for (row = 0; row < 8; ++row) {
                                unsigned int mask = NEXT_BYTE(masks);
                                unsigned int four;

                                four = (first & D_001FC2C0[mask & 3]) | (second_color & D_001FC2B0[mask & 3]);
                                to[0] = four;
                                below[0] = four;
                                four = (first & D_001FC2C0[(mask >> 2) & 3]) | (second_color & D_001FC2B0[(mask >> 2) & 3]);
                                to[1] = four;
                                below[1] = four;
                                four = (first & D_001FC2C0[(mask >> 4) & 3]) | (second_color & D_001FC2B0[(mask >> 4) & 3]);
                                to[2] = four;
                                below[2] = four;
                                four = (first & D_001FC2C0[mask >> 6]) | (second_color & D_001FC2B0[mask >> 6]);
                                to[3] = four;
                                below[3] = four;
                                to = (unsigned int *)((unsigned char *)below + pitch);
                                below = (unsigned int *)((unsigned char *)to + pitch);
                            }
                        }
                        break;
                    case 9:
                        {
                            unsigned int *to = (unsigned int *)out;
                            unsigned int *below = (unsigned int *)(out + pitch);
                            unsigned int row;
                            unsigned int four;
                            int two_rows = pitch * 2;

                            if ((unsigned int)colors.cursor & 3) {
/* The two bytes at a, each written twice. */
#define FOUR_BYTES(a)                                                  \
    four = from[a];                                                    \
    second = from[a + 1];                                              \
    four |= (second << 24) | (second << 16) | (four << 8);
                                unsigned int second;

                                for (row = 0; row < 8; ++row) {
                                    const unsigned char *from = colors.cursor;

                                    FOUR_BYTES(0)
                                    to[0] = four;
                                    below[0] = four;
                                    FOUR_BYTES(2)
                                    to[1] = four;
                                    below[1] = four;
                                    FOUR_BYTES(4)
                                    to[2] = four;
                                    below[2] = four;
                                    FOUR_BYTES(6)
                                    to[3] = four;
                                    below[3] = four;
                                    colors.cursor = (unsigned char *)from + 8;
                                    to = (unsigned int *)((unsigned char *)to + two_rows);
                                    below = (unsigned int *)((unsigned char *)below + two_rows);
                                }
                            } else {
                                const unsigned short *from = colors.cursor;

                                for (row = 0; row < 8; ++row) {
                                    four = from[0];
                                    four = DOUBLE_PIXELS(four);
                                    to[0] = four;
                                    below[0] = four;
                                    four = from[1];
                                    four = DOUBLE_PIXELS(four);
                                    to[1] = four;
                                    below[1] = four;
                                    four = from[2];
                                    four = DOUBLE_PIXELS(four);
                                    to[2] = four;
                                    below[2] = four;
                                    four = from[3];
                                    four = DOUBLE_PIXELS(four);
                                    to[3] = four;
                                    below[3] = four;
                                    from += 4;
                                    to = (unsigned int *)((unsigned char *)to + two_rows);
                                    below = (unsigned int *)((unsigned char *)below + two_rows);
                                }
                                colors.cursor = (void *)from;
                            }
                        }
                        break;
                    }
                    }
                }
                dirty[offset >> 1] = 1;
                offset += step;
                dirty[offset >> 1] = 1;
                out += 8;
                ref += 8;
                x -= 8;
                break;
            case 2:
                dirty[offset >> 1] = 1;
                {
                    const unsigned char *from, *below_from;
                    unsigned char *to_a, *to_b;

                    from = ref + pitch * NEXT_VALUE(y_moves) + NEXT_VALUE(x_moves);
                    *(unsigned long *)out = load_unaligned(from);
                    to_a = out + pitch;
                    below_from = from + pitch;
                    *(unsigned long *)to_a = load_unaligned(below_from);
                    to_b = to_a + pitch;
                    from = below_from + pitch;
                    *(unsigned long *)to_b = load_unaligned(from);
                    to_a = to_b + pitch;
                    below_from = from + pitch;
                    *(unsigned long *)to_a = load_unaligned(below_from);
                    to_b = to_a + pitch;
                    from = below_from + pitch;
                    *(unsigned long *)to_b = load_unaligned(from);
                    to_a = to_b + pitch;
                    below_from = from + pitch;
                    *(unsigned long *)to_a = load_unaligned(below_from);
                    to_b = to_a + pitch;
                    from = below_from + pitch;
                    *(unsigned long *)to_b = load_unaligned(from);
                    to_a = to_b + pitch;
                    below_from = from + pitch;
                    *(unsigned long *)to_a = load_unaligned(below_from);
                }
                break;
            }
            } else if (type < 6) {
            switch (type) {
            case 3:
                {
                    LOAD_READER()
                    int i;
                    int run;
                    const unsigned char *pattern;
                    unsigned int value;

                    GET_BITS(value, 4)
                    pattern = D_001FE000[value];
                    dirty[offset >> 1] = 1;
                    READ_RUNS(pattern)
                    {
                        unsigned char *to_a, *to_b;

                        reader.next = next;
                        reader.bits = bits;
                        reader.count = count;
                        *(unsigned long *)out = PIXEL_ROW(0);
                        to_a = out + pitch;
                        *(unsigned long *)to_a = PIXEL_ROW(1);
                        to_b = to_a + pitch;
                        *(unsigned long *)to_b = PIXEL_ROW(2);
                        to_a = to_b + pitch;
                        *(unsigned long *)to_a = PIXEL_ROW(3);
                        to_b = to_a + pitch;
                        *(unsigned long *)to_b = PIXEL_ROW(4);
                        to_a = to_b + pitch;
                        *(unsigned long *)to_a = PIXEL_ROW(5);
                        to_b = to_a + pitch;
                        *(unsigned long *)to_b = PIXEL_ROW(6);
                        to_a = to_b + pitch;
                        *(unsigned long *)to_a = PIXEL_ROW(7);
                    }
                }
                break;
#define COPY_MOVED()                                                   \
    {                                                                  \
        const unsigned char *from, *below_from;                        \
                                                                       \
        from = ref + pitch * NEXT_VALUE(y_moves) + NEXT_VALUE(x_moves);\
        PIXEL_ROW(0) = load_unaligned(from);                         \
        below_from = from + pitch;                                     \
        PIXEL_ROW(1) = load_unaligned(below_from);                   \
        from = below_from + pitch;                                     \
        PIXEL_ROW(2) = load_unaligned(from);                         \
        below_from = from + pitch;                                     \
        PIXEL_ROW(3) = load_unaligned(below_from);                   \
        from = below_from + pitch;                                     \
        PIXEL_ROW(4) = load_unaligned(from);                         \
        below_from = from + pitch;                                     \
        PIXEL_ROW(5) = load_unaligned(below_from);                   \
        from = below_from + pitch;                                     \
        PIXEL_ROW(6) = load_unaligned(from);                         \
        below_from = from + pitch;                                     \
        PIXEL_ROW(7) = load_unaligned(below_from);                   \
    }
            case 4:
                dirty[offset >> 1] = 1;
                {
                    unsigned int changes;

                    COPY_MOVED()
                    READ_BITS(changes, 7)
                    func_0012CAB8(out, pitch, &reader, changes, pixels);
                }
                break;
            case 5:
                dirty[offset >> 1] = 1;
                {
                    unsigned int quality;

                    coefficients[0] = NEXT_SHORT(intra_dc);
                    func_0012B9A0(coefficients, &reader);
                    READ_BITS(quality, 4)
                    func_0012DCA8(out, pitch, coefficients, quality);
                }
                break;
            }
            } else {
            switch (type) {
            case 6:
                {
                    unsigned int color;
                    unsigned int *to = (unsigned int *)out;
                    unsigned int *to_a, *to_b;

                    color = NEXT_BYTE(colors);
                    color |= color << 8;
                    color |= color << 16;
                    dirty[offset >> 1] = 1;
                    to[0] = color;
                    to[1] = color;
                    to_a = (unsigned int *)((unsigned char *)to + pitch);
                    to_b = (unsigned int *)((unsigned char *)to_a + pitch);
                    to_a[0] = color;
                    to_a[1] = color;
                    to_a = (unsigned int *)((unsigned char *)to_b + pitch);
                    to_b[0] = color;
                    to_b[1] = color;
                    to_b = (unsigned int *)((unsigned char *)to_a + pitch);
                    to_a[0] = color;
                    to_a[1] = color;
                    to_a = (unsigned int *)((unsigned char *)to_b + pitch);
                    to_b[0] = color;
                    to_b[1] = color;
                    to_b = (unsigned int *)((unsigned char *)to_a + pitch);
                    to_a[0] = color;
                    to_a[1] = color;
                    to_a = (unsigned int *)((unsigned char *)to_b + pitch);
                    to_b[0] = color;
                    to_b[1] = color;
                    to_a[0] = color;
                    to_a[1] = color;
                }
                break;
            case 7:
                dirty[offset >> 1] = 1;
                {
                    unsigned int quality;

                    COPY_MOVED()
                    coefficients[0] = NEXT_SHORT(inter_dc);
                    func_0012B9A0(coefficients, &reader);
                    READ_BITS(quality, 4)
                    func_0012D870(out, pitch, coefficients, quality, pixels);
                }
                break;
            case 8:
                {
                    unsigned int first, second_color;
                    unsigned int *to = (unsigned int *)out;
                    unsigned int *to_a, *to_b;
                    unsigned int mask;

#define MASKED_ROW(to)                                                 \
    mask = NEXT_BYTE(masks);                                           \
    to[0] = (first & D_001FC270[mask & 15]) | (second_color & D_001FC230[mask & 15]);\
    to[1] = (first & D_001FC270[mask >> 4]) | (second_color & D_001FC230[mask >> 4]);
                    first = NEXT_BYTE(colors);
                    second_color = NEXT_BYTE(colors);
                    first |= first << 8;
                    first |= first << 16;
                    second_color |= second_color << 8;
                    second_color |= second_color << 16;
                    dirty[offset >> 1] = 1;
                    MASKED_ROW(to)
                    to_a = (unsigned int *)((unsigned char *)to + pitch);
                    MASKED_ROW(to_a)
                    to_b = (unsigned int *)((unsigned char *)to_a + pitch);
                    MASKED_ROW(to_b)
                    to_a = (unsigned int *)((unsigned char *)to_b + pitch);
                    MASKED_ROW(to_a)
                    to_b = (unsigned int *)((unsigned char *)to_a + pitch);
                    MASKED_ROW(to_b)
                    to_a = (unsigned int *)((unsigned char *)to_b + pitch);
                    MASKED_ROW(to_a)
                    to_b = (unsigned int *)((unsigned char *)to_a + pitch);
                    MASKED_ROW(to_b)
                    to_a = (unsigned int *)((unsigned char *)to_b + pitch);
                    MASKED_ROW(to_a)
                }
                break;
            case 9:
                {
                    const unsigned char *from;
                    unsigned char *to_a, *to_b;

                    dirty[offset >> 1] = 1;
                    from = colors.cursor;
                    colors.cursor = (void *)(from + 64);
                    *(unsigned long *)out = load_unaligned(ROW(0));
                    to_a = out + pitch;
                    *(unsigned long *)to_a = load_unaligned(ROW(1));
                    to_b = to_a + pitch;
                    *(unsigned long *)to_b = load_unaligned(ROW(2));
                    to_a = to_b + pitch;
                    *(unsigned long *)to_a = load_unaligned(ROW(3));
                    to_b = to_a + pitch;
                    *(unsigned long *)to_b = load_unaligned(ROW(4));
                    to_a = to_b + pitch;
                    *(unsigned long *)to_a = load_unaligned(ROW(5));
                    to_b = to_a + pitch;
                    *(unsigned long *)to_b = load_unaligned(ROW(6));
                    to_a = to_b + pitch;
                    *(unsigned long *)to_a = load_unaligned(ROW(7));
                }
                break;
            }
            }
            out += 8;
            ref += 8;
            offset += step;
        }
        if (step == 1) {
            if (y & 8)
                dirty += scratch_offset;
        } else {
            dirty += scratch_offset;
        }
        out += row_advance;
        ref += row_advance;
        offset = 0;
    }
    *output_count = skipped;
    reader.count = 0;
    return (const unsigned char *)reader.next;
}
