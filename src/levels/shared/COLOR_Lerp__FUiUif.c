/* COLOR_Lerp__FUiUif -- 592 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Linearly blends two packed 8-bit-per-channel colors by a weight t.
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_195450.c (blend idiom).
 */
unsigned int COLOR_Lerp__FUiUif(unsigned int c0, unsigned int c1, float t)
{
    float iw;
    unsigned int r0, r1, r2, r3;
    unsigned int col;

    iw = 1.0f - t;
    r0 = (int)((float)(c0 & 0xFF) * iw + (float)(c1 & 0xFF) * t);
    r1 = (int)((float)((c0 >> 8) & 0xFF) * iw + (float)((c1 >> 8) & 0xFF) * t);
    r2 = (int)((float)((c0 >> 16) & 0xFF) * iw + (float)((c1 >> 16) & 0xFF) * t);
    r3 = (int)((float)((c0 >> 24) & 0xFF) * iw + (float)((c1 >> 24) & 0xFF) * t);
    col = r3 << 24 | r2 << 16;
    col |= r1 << 8;
    return col | r0;
}
