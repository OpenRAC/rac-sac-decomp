/* IKLEG_AdjustHeightOffset__FP12IK2LEG_StatePff -- 208 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Raises the height offset while both legs have positive extension and
 * lowers it while both are nearly zero.
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/shared/LEVEL_01_029340.c.
 */
typedef struct {
    char  pad0[0x58];
    float f58;          /* 0x58 */
    char  pad1[0x1E4 - 0x5C];
    float f1E4;         /* 0x1E4 */
} IK2LEG_State;

void IKLEG_AdjustHeightOffset__FP12IK2LEG_StatePff(IK2LEG_State *self, float *acc, float dt)
{
    float a = self->f58;
    float b;
    float k;

    if (a > 0.0f) {
        b = self->f1E4;
        if (b > 0.0f) {
            k = (a < b) ? a : b;
            *acc = *acc + k * 0.06f * dt;
        }
    }
    if (self->f58 < 0.0001f) {
        if (self->f1E4 < 0.0001f) {
            if (*acc > 0.0001f) {
                *acc = *acc - dt * 0.06f;
            }
        }
    }
}
