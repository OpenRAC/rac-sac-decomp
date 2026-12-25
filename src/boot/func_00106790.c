/* func_00106790 -- 316 bytes.
 *
 * A function of the boot executable at 0x00106790; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns the angle in radians between two vectors. Unless the caller says
 * that they are normalized, the dot product is divided by the product of the
 * lengths, and a vector of almost zero length gives 0. A cosine of at least
 * 0.999 gives 0 and one of at most -0.999 gives pi.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/VEC_AngleBetweenVectors__FPC4VEC3T0b.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

extern float func_0017AC18(float value);   /* arc cosine */
extern float sqrtf(float value);

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Sqrt(float value)
{
    return sqrtf(value);
}

float func_00106790(const VEC3 *a, const VEC3 *b, int normalized)
{
    float dot = Dot(a, b);

    if (!normalized) {
        float lengthA = Dot(a, a);
        float lengthB = Dot(b, b);
        float length;

        if (lengthA < 9.5367431640625e-7f || lengthB < 9.5367431640625e-7f)
            return 0.0f;
        length = Sqrt(lengthA * lengthB);
        dot *= 1.0f / length;
    }
    if (dot >= 0.9990234375f)
        return 0.0f;
    if (dot <= -0.9990234375f)
        return 3.1415927410125732f;
    return func_0017AC18(dot);
}
