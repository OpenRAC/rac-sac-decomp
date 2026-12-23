/* GAMEMAP_GetFogPixel__FUsUs -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns one bit of the 512 pixel wide fog bitmap, or 0 without a valid map
 * or outside the limits.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_0A7B30.c.
 */

extern int GAMEMAP_IsMapValid__Fv(void);
extern unsigned char D_FE_001B2AC0[];

int GAMEMAP_GetFogPixel__FUsUs(unsigned short x, unsigned short y)
{
    int flip, shift, index;
    unsigned char *grid;
    unsigned char mask, bits;
    if (GAMEMAP_IsMapValid__Fv() == 0 || x > 512 || y > 512)
        return 0;
    flip = ~x;
    y <<= 6;
    shift = flip & 7;
    grid = D_FE_001B2AC0;
    x >>= 3;
    index = y + x;
    grid += index;
    mask = (unsigned char)(1u << shift);
    bits = *grid;
    return (bits & mask) >> shift;
}
