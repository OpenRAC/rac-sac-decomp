/* GetSafeZoneHeight__C14DrawObjManager -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the safe-zone height, computed once from the bottom-edge constant
 * less twice the top Y and cached in a static float.
 */

extern float GetSafeZoneTopY__C14DrawObjManager(const void *self);
extern int D_FE_0013F73C;
extern unsigned short D_FE_00225356;
extern float D_FE_002567A8;

float GetSafeZoneHeight__C14DrawObjManager(const void *self)
{
    float top;

    if (D_FE_0013F73C == 0) {
        top = GetSafeZoneTopY__C14DrawObjManager(self);
        top = top + top;
        D_FE_0013F73C = 1;
        D_FE_002567A8 = (float)D_FE_00225356 - top;
    }
    return D_FE_002567A8;
}
