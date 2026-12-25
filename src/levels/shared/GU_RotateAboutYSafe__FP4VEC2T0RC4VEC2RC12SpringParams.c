/* GU_RotateAboutYSafe__FP4VEC2T0RC4VEC2RC12SpringParams -- 432 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns a flat direction towards a target one with a spring. A target behind it is
 * replaced by its part at right angles to the direction, or by a quarter turn.
 */

typedef struct VEC2 {
    float x;
    float y;
} VEC2;

typedef struct SpringParams {
    float acceleration;  /* 0x00 */
    float deceleration;  /* 0x04 */
    float maxSpeed;      /* 0x08 */
} SpringParams;

extern float sqrtf(float x);
extern void GU_AccelDescelFrameCorrect__FP4VEC2T0RC4VEC2RC12SpringParams(VEC2 *value, VEC2 *speed,
    const VEC2 *target, const SpringParams *spring);

static __inline__ unsigned char TryNormalize(VEC2 *v)
{
    float d = v->x * v->x + v->y * v->y;
    float s;

    if (d < 9.53674316e-07f)
        return 0;
    d = sqrtf(d);
    s = 1.0f / d;
    v->x = s * v->x;
    v->y = s * v->y;
    return 1;
}

static __inline__ void Normalize2(VEC2 *v)
{
    float s = 1.0f / sqrtf(v->x * v->x + v->y * v->y);

    v->x = s * v->x;
    v->y = s * v->y;
}

static __inline__ void AddScaled(VEC2 *out, const VEC2 *a, const VEC2 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
}

void GU_RotateAboutYSafe__FP4VEC2T0RC4VEC2RC12SpringParams(VEC2 *dir, VEC2 *speed,
    const VEC2 *target, const SpringParams *spring)
{
    float dot = dir->x * target->x + dir->y * target->y;

    if (dot < 0.0f) {
        VEC2 side;

        AddScaled(&side, target, dir, -dot);
        if (!TryNormalize(&side)) {
            side.x = -dir->y;
            side.y = dir->x;
        }
        GU_AccelDescelFrameCorrect__FP4VEC2T0RC4VEC2RC12SpringParams(dir, speed, &side, spring);
    } else {
        GU_AccelDescelFrameCorrect__FP4VEC2T0RC4VEC2RC12SpringParams(dir, speed, target, spring);
    }
    Normalize2(dir);
}
