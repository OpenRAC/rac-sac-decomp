/* inflateEnd -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Releases the inflate state of a zlib-style stream: frees the sliding
 * window when present, frees the state itself, clears the state pointer
 * and returns 0. Returns -2 (stream error) when the stream, its state or
 * its free callback is missing.
 */

struct inflate_state {
    char pad_00[0x3C];          /* 0x00 */
    void *window;               /* 0x3C */
};

struct z_stream_lite {
    char pad_00[0x24];                              /* 0x00 */
    struct inflate_state *state;                    /* 0x24 */
    char pad_28[4];                                 /* 0x28 */
    void (*zfree)(void *opaque, void *address);     /* 0x2C */
    void *opaque;                                   /* 0x30 */
};

int inflateEnd(struct z_stream_lite *strm)
{
    struct inflate_state *state;

    if (strm == 0) {
        return -2;
    }
    state = strm->state;
    if (state == 0) {
        return -2;
    }
    if (strm->zfree == 0) {
        return -2;
    }
    if (state->window != 0) {
        strm->zfree(strm->opaque, state->window);
    }
    strm->zfree(strm->opaque, strm->state);
    strm->state = 0;
    return 0;
}
