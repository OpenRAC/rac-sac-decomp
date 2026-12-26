/* InvLength__5AMathRC5AQuat -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns one divided by the length of a quaternion. The retail code computes the quotient in one
 * instruction, as the compiler does for this expression with -ffast-math.
 */

typedef struct AQuat { float x, y, z, w; } AQuat;
extern float sqrtf(float value);

float InvLength__5AMathRC5AQuat(const AQuat *q)
{
    return 1.0f / sqrtf(q->x * q->x + q->y * q->y + q->z * q->z + q->w * q->w);
}
