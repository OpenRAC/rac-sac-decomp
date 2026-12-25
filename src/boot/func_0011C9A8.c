/* func_0011C9A8 -- 544 bytes.
 *
 * A function of the boot executable at 0x0011C9A8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Shrinks a rectangle to the blocks of 16 by 16 pixels that a mask marks as
 * changed. The mask holds one byte per block. Empty rows are cut off at the
 * top and the bottom, then empty columns at the left and the right. Returns 0
 * when no block in the rectangle is marked, else 1 with the result written.
 */

typedef struct {
    int left;
    int top;
    int width;
    int height;
} BinkRect;

int func_0011C9A8(BinkRect *result, unsigned char *mask, int pitch, BinkRect *area)
{
    unsigned char *cell;
    int columns, rows;
    int x, y;
    int last;

    mask = mask + area->left / 16 + area->top / 16 * pitch;
    rows = area->height / 16;
    columns = area->width / 16;

    cell = mask;
    for (y = 0; y < rows; y++) {
        for (x = 0; x < columns; x++) {
            if (cell[x])
                goto found_top;
        }
        cell += pitch;
    }
    return 0;

found_top:
    mask += pitch * y;
    rows -= y;
    y *= 16;
    result->top = y + area->top;
    result->height = area->height - y;
    if (result->height > 1) {
        cell = mask + (rows - 1) * pitch;
        for (y = 0; y < rows; y++) {
            for (x = 0; x < columns; x++) {
                if (cell[x])
                    goto found_bottom;
            }
            cell -= pitch;
        }
found_bottom:
        rows -= y;
        result->height -= y * 16;
    }

    for (x = 0; x < columns; x++) {
        cell = mask + x;
        for (y = 0; y < rows; y++) {
            if (*cell)
                goto found_left;
            cell += pitch;
        }
    }
found_left:
    columns -= x;
    mask += x;
    x *= 16;
    result->left = x + area->left;
    result->width = area->width - x;
    if (result->width > 1) {
        for (last = x = columns - 1; x >= 0; x--) {
            cell = mask + x;
            for (y = 0; y < rows; y++) {
                if (*cell)
                    goto found_right;
                cell += pitch;
            }
        }
found_right:
        result->width -= (last - x) * 16;
    }
    return 1;
}
