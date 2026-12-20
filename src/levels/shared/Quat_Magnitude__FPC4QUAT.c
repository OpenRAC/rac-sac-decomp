/* Quat_Magnitude__FPC4QUAT -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the length of a quaternion, the square root of the sum of the
 * squares of its four components.
 */

struct QUAT {
    float x, y, z, w;
};

extern float sqrtf(float x);

float Quat_Magnitude__FPC4QUAT(const struct QUAT *q)
{
    return sqrtf(q->w * q->w + q->x * q->x + q->y * q->y + q->z * q->z);
}
