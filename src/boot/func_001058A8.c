/* func_001058A8 -- 276 bytes.
 *
 * Raises a unit quaternion to a power, which scales its angle. A quaternion that
 * hardly rotates is copied.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Quat_Exponent__FP4QUATPC4QUATf.c.
 */

typedef struct QUAT { float x, y, z, w; } QUAT;

extern float func_0017AC18(float x);   /* acosf */
extern float fabsf(float x);
extern double func_0017A8C0(double x);   /* sin */
extern double func_0017A7B8(double x);   /* cos */

void func_001058A8(QUAT *out, const QUAT *q, float exponent)
{
    if (fabsf(q->w) < 0.99999f) {
        float angle = func_0017AC18(q->w);
        float newAngle = angle * exponent;
        float scale;

        out->w = func_0017A7B8(newAngle);
        scale = func_0017A8C0(newAngle) / func_0017A8C0(angle);
        out->x = q->x * scale;
        out->y = q->y * scale;
        out->z = q->z * scale;
    } else {
        *out = *q;
    }
}
