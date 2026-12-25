/* func_00113880 -- 380 bytes.
 *
 * Turns the unit vector a towards the unit vector b by the fraction t of the
 * angle between them; vectors that are nearly equal give b itself.
 *
 * Adapted from rac-sac-decomp src/levels/shared/VEC_Slerp__FP4VEC2PC4VEC2T1f.c.
 */

typedef struct VEC2 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
} VEC2;

extern float func_0017AC18(float x);   /* acosf */
extern float func_0017A9B8(float x);   /* cosf */
extern float sqrtf(float x);

static __inline__ const float *Max(const float *a, const float *b)
{
    return *a > *b ? a : b;
}

static __inline__ void Rotate(VEC2 *out, const VEC2 *in, float sine, float cosine)
{
    float x = in->x * cosine + in->y * sine;
    float y = in->y * cosine - in->x * sine;

    out->x = x;
    out->y = y;
}

void func_00113880(VEC2 *out, const VEC2 *a, const VEC2 *b, float t)
{
    float dot = a->x * b->x + a->y * b->y;
    float low;
    float between;
    float angle;
    float sine;
    float cosine;

    if (dot >= 0.99999f) {
        *out = *b;
        return;
    }
    low = -1.0f;
    between = func_0017AC18(*Max(&dot, &low));
    if (a->y * b->x - a->x * b->y < 0.0f)
        between = -between;
    angle = between * t;
    cosine = func_0017A9B8(angle);
    sine = sqrtf(1.0f - cosine * cosine);
    if (angle < 0.0f)
        sine = -sine;
    Rotate(out, a, sine, cosine);
}
