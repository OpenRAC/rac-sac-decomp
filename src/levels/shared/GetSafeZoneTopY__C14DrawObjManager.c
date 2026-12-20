/* GetSafeZoneTopY__C14DrawObjManager -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the top edge of the safe zone, computed once from a 16-bit
 * screen value and cached in a static float.
 */

/* the function-local static flag and float; their symbol names are not C identifiers */
extern int D_FE_0013F730;
extern float D_FE_0025679C;
extern unsigned short D_FE_00225356;

float GetSafeZoneTopY__C14DrawObjManager(const void *self)
{
    if (D_FE_0013F730 == 0) {
        D_FE_0025679C = (float)D_FE_00225356 * 0.5f * 0.05f;
        D_FE_0013F730 = 1;
    }
    return D_FE_0025679C;
}
