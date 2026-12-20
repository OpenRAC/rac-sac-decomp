/* Ps2BinkBufferOpen__8AglMovieR13PS2BINKBUFFERUiUiUi -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears a movie buffer, allocates its pixel storage for the given size
 * and bit depth, and records the size and the pixel format code.
 */

struct PS2BINKBUFFER {
    void *storage;         /* 0x00 */
    unsigned int pitch;    /* 0x04 */
    unsigned int width;    /* 0x08 */
    unsigned int height;   /* 0x0C */
    unsigned int format;   /* 0x10 */
    char pad_14[0x8];
};

extern void *memset(void *dest, int value, unsigned int size);
extern void *aglPs2MovieMalloc__FUi(unsigned int size);

struct PS2BINKBUFFER *Ps2BinkBufferOpen__8AglMovieR13PS2BINKBUFFERUiUiUi(
    struct PS2BINKBUFFER *buffer, unsigned int width, unsigned int height, unsigned int bpp)
{
    unsigned int pitch;

    memset(buffer, 0, sizeof(struct PS2BINKBUFFER));
    pitch = (width * bpp) >> 3;
    buffer->pitch = pitch;
    buffer->storage = aglPs2MovieMalloc__FUi(pitch * height);
    buffer->width = width;
    buffer->height = height;
    if (bpp == 16) {
        buffer->format = 8;
    } else if (bpp == 24) {
        buffer->format = 1;
    } else {
        buffer->format = 3;
    }
    return buffer;
}
