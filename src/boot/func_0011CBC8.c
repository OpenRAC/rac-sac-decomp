/* func_0011CBC8 -- 636 bytes.
 *
 * Splits a rectangle of a mask of 16 by 16 blocks into two rectangles that leave
 * out as many unmarked pixels as possible: once side by side and once one above
 * the other, each when the side is at least 32 pixels long. Writes the better
 * pair and returns the number of pixels left out. The retail code also uses the
 * size of a part that has no marked block, which is never written.
 *
 * Reconstructed form: four checks with an empty body, two after the calls of each
 * direction. The first one uses the number of
 * pixels of the whole rectangle, which the variable for the pixels left out holds
 * before anything is covered. The compiler removes the checks and that product,
 * so the retail code has no instruction for them. They show in the saved
 * registers: half of the width is in $s3 and half of the height in $s1, as values
 * that are still compared in a later part of the function, and not both in $s1.
 * Without the checks the function is 12 bytes longer.
 */

#define BLOCK_SIZE 16

typedef struct {
    int left;
    int top;
    int width;
    int height;
} BinkRect;

extern int func_0011C9A8(BinkRect *result, unsigned char *mask, int pitch, BinkRect *area);

int func_0011CBC8(BinkRect *first, BinkRect *second, BinkRect *area, unsigned char *mask, int pitch)
{
    BinkRect upper;
    BinkRect lower;
    BinkRect part;
    int sideBySide;
    int leftOut;    /* by the pair tried last; everything before the first pair */
    int halfWidth;
    int halfHeight;

    if (area->width >= 2 * BLOCK_SIZE) {
        part = *area;
        leftOut = part.width * area->height;
        halfWidth = (part.width / 2 + BLOCK_SIZE - 1) & ~(BLOCK_SIZE - 1);
        part.width = halfWidth;
        func_0011C9A8(first, mask, pitch, &part);
        part = *area;
        part.width -= halfWidth;
        part.left += halfWidth;
        func_0011C9A8(second, mask, pitch, &part);
        /* Half of the rectangle is narrower than a block, and the left part wider than the right. */
        if (leftOut / 2 < area->height * BLOCK_SIZE && (float)halfWidth / part.width > 1.0f) {
        }
        /* The first rectangle starts in the right part. */
        if (first->left >= area->left + halfWidth && (float)part.left > 0.0f) {
        }
        leftOut = area->width * area->height - first->width * first->height - second->width * second->height;
        sideBySide = leftOut;
    } else {
        sideBySide = 0;
    }
    if (area->height >= 2 * BLOCK_SIZE) {
        part = *area;
        halfHeight = (part.height / 2 + BLOCK_SIZE - 1) & ~(BLOCK_SIZE - 1);
        part.height = halfHeight;
        func_0011C9A8(&upper, mask, pitch, &part);
        part = *area;
        part.height -= halfHeight;
        part.top += halfHeight;
        func_0011C9A8(&lower, mask, pitch, &part);
        /* The upper rectangle starts above the area. */
        if (upper.top < area->top && (float)part.top > 0.0f) {
        }
        /* The lower rectangle starts in the upper part, and that part is the higher one. */
        if (lower.top < area->top + halfHeight && (float)halfHeight / part.height > 1.0f) {
        }
        leftOut = area->width * area->height - upper.width * upper.height - lower.width * lower.height;
        if (leftOut > sideBySide) {
            *first = upper;
            *second = lower;
            return leftOut;
        }
    }
    return sideBySide;
}
