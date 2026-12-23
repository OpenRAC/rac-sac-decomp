/* VEC_AngleBetweenVectors__FPC4VEC3T0b -- 316 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the angle between two vectors in radians. Unless the caller says
 * that they are normalized, it divides the dot product by the lengths and
 * returns 0 when either squared length is almost zero. Cosines within 1/2048
 * of 1 or -1 give exactly 0 or pi.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/shared/LEVEL_01_123A08.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

extern float sqrtf(float x);
extern float acosf(float x);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

float VEC_AngleBetweenVectors__FPC4VEC3T0b(const Vec3 *a, const Vec3 *b, int normalized)
{
    float dot = Dot(a, b);

    if (!normalized) {
        float length_a = Dot(a, a);
        float length_b = Dot(b, b);

        if (length_a < 9.5367431640625e-07f || length_b < 9.5367431640625e-07f)
            return 0.0f;
        dot *= 1.0f / Sqrt(length_a * length_b);
    }
    if (dot >= 0.9990234375f)
        return 0.0f;
    if (dot <= -0.9990234375f)
        return 3.1415927f;
    return acosf(dot);
}
