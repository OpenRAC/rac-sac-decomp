/* func_0011CE48 -- 888 bytes.
 *
 * A function of the boot executable at 0x0011CE48; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Builds the list of picture areas that changed in the current frame of a
 * movie and returns its length, at most eight. Returns 0 when a flag asks for
 * no list, or when the frame was skipped and flag 0x00080000 is set neither in
 * the argument nor in the movie. An existing list is kept. The changed area is
 * split again and again where that saves most, unless a flag forbids it. The
 * areas are stored from top to bottom and left to right, cut at the picture's
 * edge.
 */

typedef struct {
    int left;
    int top;
    int width;
    int height;
} BinkRect;

typedef struct {
    unsigned int width;                         /* 0x000 */
    unsigned int height;                        /* 0x004 */
    unsigned char fields008[0x18];
    unsigned int open_flags;                    /* 0x020 */
    unsigned char fields024[0x10];
    BinkRect rects[8];                          /* 0x034 */
    int rect_count;                             /* 0x0b4 */
    unsigned char fields0b8[4];
    unsigned char *mask;                        /* 0x0bc */
    int mask_pitch;                             /* 0x0c0 */
    unsigned char fields0c4[0x234];
    unsigned int skipped;                       /* 0x2f8 */
} Bink;

extern int func_0011C9A8(BinkRect *result, unsigned char *mask, int pitch, BinkRect *area);
extern int func_0011CBC8(BinkRect *first, BinkRect *second, BinkRect *area, unsigned char *mask, int pitch);

int func_0011CE48(Bink *bink, unsigned int flags)
{
    BinkRect rects[8];
    BinkRect first[8];
    BinkRect second[8];
    int saved[8];
    int i, j;
    int best;

    if ((flags & 0x04000000) || (!(flags & 0x00080000) && !(bink->open_flags & 0x00080000) && bink->skipped))
        return 0;

    if (bink->rect_count == -1) {
        rects[0].top = 0;
        rects[0].left = 0;
        rects[0].width = (bink->width + 15) & ~15;
        rects[0].height = (bink->height + 7) & ~7;
        bink->rect_count = func_0011C9A8(&bink->rects[0], bink->mask, bink->mask_pitch, &rects[0]);

        if (!(flags & 0x08000000) && bink->rect_count) {
            rects[0] = bink->rects[0];
            saved[0] = func_0011CBC8(&first[0], &second[0], &rects[0], bink->mask, bink->mask_pitch);
            while (1) {
                int most;

                best = -1;
                most = 0;
                for (i = 0; i < bink->rect_count; i++) {
                    if (saved[i] > most) {
                        most = saved[i];
                        best = i;
                    }
                }
                if (best == -1)
                    break;
                rects[best] = first[best];
                rects[bink->rect_count] = second[best];
                bink->rect_count++;
                if (bink->rect_count == 8)
                    break;
                saved[best] = func_0011CBC8(&first[best], &second[best], &rects[best], bink->mask, bink->mask_pitch);
                best = bink->rect_count - 1;
                saved[best] = func_0011CBC8(&first[best], &second[best], &rects[best], bink->mask, bink->mask_pitch);
            }
        }

        for (i = 0; i < bink->rect_count; i++) {
            unsigned int lowest = 0x7fff0000;
            int next = 0;
            unsigned int end;

            for (j = 0; j < bink->rect_count; j++) {
                unsigned int position = ((unsigned int)rects[j].top << 16) + rects[j].left;

                if (position < lowest) {
                    lowest = position;
                    next = j;
                }
            }
            end = rects[next].left + rects[next].width;
            if (end > bink->width)
                rects[next].width -= end - bink->width;
            end = rects[next].top + rects[next].height;
            if (end > bink->height)
                rects[next].height -= end - bink->height;
            bink->rects[i] = rects[next];
            rects[next].left = 0;
            rects[next].top = 0x7fffffff;
        }
    }
    return bink->rect_count;
}
