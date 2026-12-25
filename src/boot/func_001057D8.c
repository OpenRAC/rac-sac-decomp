/* func_001057D8 -- 100 bytes.
 *
 * A function of the boot executable at 0x001057D8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns the length of a quaternion, the square root of the sum of the squares
 * of its four components.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Quat_Magnitude__FPC4QUAT.c.
 */

typedef struct {
    float x, y, z, w;
} QUAT;

extern float sqrtf(float x);

float func_001057D8(const QUAT *q)
{
    return sqrtf(q->w * q->w + q->x * q->x + q->y * q->y + q->z * q->z);
}
