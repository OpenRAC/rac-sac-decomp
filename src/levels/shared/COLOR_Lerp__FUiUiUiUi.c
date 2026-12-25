/* COLOR_Lerp__FUiUiUiUi -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blends two packed 8-bit-per-channel colors by the integer weight t / range.
 */

unsigned int COLOR_Lerp__FUiUiUiUi(unsigned int c0, unsigned int c1, unsigned int t, unsigned int range)
{
    unsigned int iw;
    unsigned int r0, r1, r2, r3;
    unsigned int col;

    iw = range - t;
    r0 = ((c0 & 0xFF) * iw + (c1 & 0xFF) * t) / range;
    r1 = (((c0 >> 8) & 0xFF) * iw + ((c1 >> 8) & 0xFF) * t) / range;
    r2 = (((c0 >> 16) & 0xFF) * iw + ((c1 >> 16) & 0xFF) * t) / range;
    r3 = (((c0 >> 24) & 0xFF) * iw + ((c1 >> 24) & 0xFF) * t) / range;
    col = r3 << 24 | r2 << 16;
    col |= r1 << 8;
    return col | r0;
}
