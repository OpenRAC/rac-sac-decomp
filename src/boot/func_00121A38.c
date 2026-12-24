/* func_00121A38 -- 592 bytes.
 *
 * A function of the boot executable at 0x00121A38; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Expands one Bink video frame. Switches to the other plane set when that set
 * exists, then decodes the optional alpha plane, the luma plane and, unless a
 * flag turns color off, the two chroma planes, each with the same plane of the
 * previous set as reference. Returns the count reported for the last plane, or
 * a quarter of the luma count without color. The retail code also clears the
 * count at the start, before the luma call and before the second chroma call,
 * and stores the quarter count before the first chroma call, although each
 * plane call overwrites it.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/ExpandBink.c.
 */

typedef struct {
    void *plane0;
    int pitch0;
    unsigned int reserved08;
    void *plane1;
    int pitch1;
    unsigned int reserved14;
    void *plane2;
    int pitch2;
    unsigned int reserved20;
    void *alpha;
    int alpha_pitch;
    unsigned int reserved2c;
} BinkPlaneSet;

typedef struct {
    unsigned int reserved00;
    unsigned int width;
    unsigned int height;
    unsigned int chroma_width;
    unsigned int chroma_height;
    unsigned int current;
    unsigned int reserved18;
    BinkPlaneSet sets[2];
} BinkExpandState;

typedef struct BinkExpandTables BinkExpandTables;

extern const unsigned char *func_00120250(void *dst, const void *reference,
    unsigned int width, unsigned int height, int pitch, const unsigned char *input,
    unsigned int key_frame, unsigned char *scratch, unsigned int scratch_offset,
    int plane, BinkExpandTables *tables, unsigned int flags, unsigned int *output_count);

unsigned int func_00121A38(BinkExpandState *state, unsigned char *scratch,
                        unsigned int scratch_offset, const unsigned char *input,
                        unsigned int key_frame, BinkExpandTables *tables,
                        unsigned int flags, unsigned int stream_flags)
{
    unsigned int previous = state->current;
    unsigned int new_index = previous ^ 1;
    unsigned int current;
    unsigned int output;
    const unsigned char *next;

    if (state->sets[new_index].plane0)
        state->current = new_index;
    current = state->current;
    output = 0;

    if (stream_flags & 0x100000) {
        if (flags & 0x100000) {
            func_00120250(state->sets[current].alpha, state->sets[previous].alpha,
                         state->width, state->height, state->sets[previous].alpha_pitch,
                         input + 4, key_frame, scratch, scratch_offset, 1, tables, flags, &output);
        }
        input += *(const unsigned int *)input;
    }
    if (!(flags & 0x8000))
        input += 4;

    output = 0;
    next = func_00120250(state->sets[current].plane0, state->sets[previous].plane0,
                        state->width, state->height, state->sets[previous].pitch0,
                        input, key_frame, scratch, scratch_offset, 1, tables, flags, &output);
    if (!(flags & 0x8000))
        next = input + *(const unsigned int *)(input - 4) - 4;

    output >>= 2;
    if (!(flags & 0x20000)) {
        next = func_00120250(state->sets[current].plane1, state->sets[previous].plane1,
                            state->chroma_width, state->chroma_height, state->sets[previous].pitch1,
                            next, key_frame, scratch, scratch_offset, 2, tables, flags, &output);
        output = 0;
        func_00120250(state->sets[current].plane2, state->sets[previous].plane2,
                     state->chroma_width, state->chroma_height, state->sets[previous].pitch2,
                     next, key_frame, scratch, scratch_offset, 2, tables, flags, &output);
    }
    return output;
}
