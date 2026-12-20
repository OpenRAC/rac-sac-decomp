/* HUD_DrawRectangleSimple__FssUsUsUi -- 104 bytes. FE.REL 0x02C948 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x35; 4 of 26 words differ.
 * The arithmetic, sign extension and the call all match. The only
 * difference is the order of the four left-shift narrowing operations that
 * truncate the corner values to short for the call. Retail narrows the
 * bottom edge first and the right edge last; the compiled code does the
 * right edge first. Mismatch class is instruction scheduling.
 *
 * Draws a HUD rectangle given by its centre point and full width and
 * height. It halves the size, computes the four corner coordinates, and
 * forwards them with the colour value to the corner-based rectangle draw.
 *
 * Reopen with a source form that changes which corner value is computed or
 * consumed first, for example computing the bottom and top edges before the
 * right and left edges, or passing the corner expressions directly without
 * named intermediates, since the scheduler follows the order of the
 * pseudo-registers it sees.
 */
extern void HUD_DrawRectangleSimpleArea__FssssUi(short left, short top, short right, short bottom, unsigned int c);

void HUD_DrawRectangleSimple__FssUsUsUi(short x, short y, unsigned short width, unsigned short height, unsigned int c) {
    int xx = x;
    int yy = y;
    int hw = (unsigned short)width >> 1;
    int hh = (unsigned short)height >> 1;
    HUD_DrawRectangleSimpleArea__FssssUi(xx - hw, yy - hh, hw + xx, hh + yy, c);
}
