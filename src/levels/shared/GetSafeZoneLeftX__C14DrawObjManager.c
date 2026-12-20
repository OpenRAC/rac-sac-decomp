/* GetSafeZoneLeftX__C14DrawObjManager -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the left edge of the safe zone, computed once from a 16-bit
 * screen value and cached in a static float.
 */

/* the function-local static flag and float; their symbol names are not C identifiers */
extern int D_FE_0013F728;
extern float D_FE_00256794;
extern unsigned short D_FE_00225354;

float GetSafeZoneLeftX__C14DrawObjManager(const void *self)
{
    if (D_FE_0013F728 == 0) {
        D_FE_00256794 = (float)D_FE_00225354 * 0.5f * 0.05f;
        D_FE_0013F728 = 1;
    }
    return D_FE_00256794;
}
