/* COLOR_Scale__FUif -- 312 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Multiplies the four 8-bit channels of a packed color by a factor.
 *
 * Adapted from rac-sac-decomp src/levels/shared/COLOR_Lerp__FUiUif.c.
 */

unsigned int COLOR_Scale__FUif(unsigned int color, float scale)
{
    unsigned int r, g, b, a;

    r = (int)((float)(color & 0xFF) * scale);
    g = (int)((float)((color >> 8) & 0xFF) * scale);
    b = (int)((float)((color >> 16) & 0xFF) * scale);
    a = (int)((float)((color >> 24) & 0xFF) * scale);
    return a << 24 | b << 16 | g << 8 | r;
}
