/* func_0011B9F8 -- 396 bytes.
 *
 * Finds a key frame of a movie near a frame number: the last one before it,
 * the first one after it, or the nearest one, as the mode asks. Unless the high
 * bit of the mode is set, the frame itself is returned when it is a key frame.
 * The lowest bit of the offset of a frame marks a key frame. The search for the
 * last one before stops at the first frame and returns it without a look at its
 * mark. Returns 0 when there is no movie or when no key frame was found.
 */

typedef struct {
    unsigned char pad_00[8];
    unsigned int frames;               /* 0x08 */
    unsigned char pad_0C[0xE0];
    const unsigned int *frame_offsets; /* 0xEC */
} Movie;

int func_0011B9F8(Movie *movie, int frame, int mode)
{
    int previous;
    unsigned int next;

    if (!movie)
        return 0;
    if (!(mode & 0x80) && (movie->frame_offsets[frame - 1] & 1))
        return frame;

    switch (mode & 0x7F) {
    case 0:
        previous = frame - 2;
        while (previous > 0) {
            if (movie->frame_offsets[previous] & 1)
                break;
            previous--;
        }
        return previous + 1;
    case 1:
        next = frame;
        while (next < movie->frames) {
            if (movie->frame_offsets[next++] & 1)
                return next;
        }
        break;
    case 2:
        previous = frame - 2;
        next = frame;
        for (;;) {
            if (previous >= 0) {
                if (movie->frame_offsets[previous] & 1)
                    return previous + 1;
                if (next < movie->frames) {
                    if (movie->frame_offsets[next++] & 1)
                        return next;
                }
            } else {
                if (next >= movie->frames)
                    return 0;
                if (movie->frame_offsets[next++] & 1)
                    return next;
            }
            previous--;
        }
    }
    return 0;
}
