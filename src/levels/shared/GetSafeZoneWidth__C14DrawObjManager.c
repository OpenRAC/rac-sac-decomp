/* GetSafeZoneWidth__C14DrawObjManager -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the safe-zone width, computed once from the right-side edge
 * constant less twice the left-side X and cached in a static float.
 */

extern float GetSafeZoneLeftX__C14DrawObjManager(const void *self);
extern int D_FE_0013F738;
extern unsigned short D_FE_00225354;
extern float D_FE_002567A4;

float GetSafeZoneWidth__C14DrawObjManager(const void *self)
{
    float left;

    if (D_FE_0013F738 == 0) {
        left = GetSafeZoneLeftX__C14DrawObjManager(self);
        left = left + left;
        D_FE_0013F738 = 1;
        D_FE_002567A4 = (float)D_FE_00225354 - left;
    }
    return D_FE_002567A4;
}
