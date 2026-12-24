/* MU_DampedSpringSlerp2D__FP4VEC2PfPC4VEC2ff -- 448 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns a 2D direction towards a target direction with a damped spring; the
 * angular speed is kept by the caller.
 */

typedef struct VEC2 {
    float x;
    float y;
} VEC2;

extern float acosf(float);
extern float cosf(float x);
extern float sqrtf(float x);

static __inline__ const float *Max(const float *a, const float *b)
{
    return *b < *a ? a : b;
}

static __inline__ float SinFromCos(float angle, float c)
{
    float s = sqrtf(1.0f - c * c);

    if (angle < 0.0f)
        s = -s;
    return s;
}

static __inline__ float StepSpring(float *speed, float x, float stiffness, float decay)
{
    float v = (*speed + x * stiffness) * decay;
    float next = v + x * decay;

    *speed = v - next * stiffness;
    return next;
}

void MU_DampedSpringSlerp2D__FP4VEC2PfPC4VEC2ff(
    VEC2 *dir, float *speed, const VEC2 *target, float stiffness, float decay)
{
    float dot = target->x * dir->x + target->y * dir->y;
    float angle;
    float c;
    float s;
    float x;
    float y;

    if (dot >= 0.99999f) {
        *speed = 0.0f;
        *dir = *target;
        return;
    }
    {
        float limit = -1.0f;

        angle = acosf(*Max(&dot, &limit));
    }
    angle = StepSpring(speed, angle, stiffness, decay);
    if (angle < 0.0f) {
        *speed = 0.0f;
        *dir = *target;
        return;
    }
    if (target->y * dir->x - target->x * dir->y < 0.0f)
        angle = -angle;
    c = cosf(angle);
    s = SinFromCos(angle, c);
    x = target->x * c + target->y * s;
    y = target->y * c - target->x * s;
    dir->x = x;
    dir->y = y;
}
