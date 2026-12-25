/* func_00105840 -- 104 bytes.
 *
 *
 * Adapted from rac-sac-decomp src/levels/shared/Quat_Normalize__FP4QUAT.c.
 */

typedef struct {
    float f0;
    float f4;
    float f8;
    float fC;
} S;

extern float func_001057D8(S *source);

void func_00105840(S *s0)
{
    float k = 1.0f / func_001057D8(s0);

    s0->fC = s0->fC * k;
    s0->f0 = s0->f0 * k;
    s0->f4 = s0->f4 * k;
    s0->f8 = s0->f8 * k;
}
