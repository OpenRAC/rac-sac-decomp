/* Quat_Exponent__FP4QUATPC4QUATf -- 276 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Raises a unit quaternion to a power, which scales its angle. A quaternion that
 * hardly rotates is copied.
 */

typedef struct QUAT { float x, y, z, w; } QUAT;

extern float acosf(float x);
extern float fabsf(float x);
extern double sin(double x);
extern double cos(double x);

void Quat_Exponent__FP4QUATPC4QUATf(QUAT *out, const QUAT *q, float exponent)
{
    if (fabsf(q->w) < 0.99999f) {
        float angle = acosf(q->w);
        float newAngle = angle * exponent;
        float scale;

        out->w = cos(newAngle);
        scale = sin(newAngle) / sin(angle);
        out->x = q->x * scale;
        out->y = q->y * scale;
        out->z = q->z * scale;
    } else {
        *out = *q;
    }
}
