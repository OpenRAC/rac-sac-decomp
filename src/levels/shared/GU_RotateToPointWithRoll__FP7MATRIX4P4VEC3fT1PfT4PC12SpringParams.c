/* GU_RotateToPointWithRoll__FP7MATRIX4P4VEC3fT1PfT4PC12SpringParams -- 872 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns a matrix toward a direction with a spring and banks it by an angle that
 * grows with the remaining turn. Nothing happens when the direction is square to
 * the facing in the horizontal plane, or when their dot product is above 1. The w
 * components are left alone.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right; /* 0x00 */
    VEC4 up; /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos; /* 0x30 */
} MATRIX4;

typedef struct SpringParams {
    float acceleration; /* 0x00 */
    float deceleration; /* 0x04 */
    float maxSpeed; /* 0x08 */
} SpringParams;

extern float sqrtf(float x);
extern void GU_AccelDescelFrameCorrect__FP4VEC3T0RC4VEC3RC12SpringParams(VEC4 *value, VEC3 *speed, const VEC3 *target,
    const SpringParams *spring);
extern void GU_AccelDescelFrameCorrect__FPffT0fff(float *value, float target, float *speed, float acceleration,
    float deceleration, float maxSpeed);
extern int GU_IsPointToLeft__H2Z4VEC4Z4VEC4_PCX01PCX11_b(const VEC4 *forward, const VEC3 *direction);
extern void VEC_RotateVec3AroundAxis__FP4VEC3PC4VEC3T0f(VEC4 *out, const VEC4 *v, VEC4 *axis, float angle);
extern float acosf(float x);
extern const VEC3 G_UpVector;

static __inline__ float DotXZ(const VEC4 *a, const VEC3 *b)
{
    return a->x * b->x + a->z * b->z;
}

static __inline__ void Normalize(VEC4 *v)
{
    float square;
    float scale;

    square = v->x * v->x + v->y * v->y + v->z * v->z;
    if (square < 9.5367431640625e-07f) {
        return;
    }
    scale = 1.0f / sqrtf(square);
    v->x = v->x * scale;
    v->y = v->y * scale;
    v->z = v->z * scale;
}

static __inline__ void CrossUp(VEC4 *out, const VEC3 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Cross(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

void GU_RotateToPointWithRoll__FP7MATRIX4P4VEC3fT1PfT4PC12SpringParams(MATRIX4 *matrix, VEC3 *direction,
    float rollScale, VEC3 *turnSpeed, float *roll, float *rollSpeed, const SpringParams *spring)
{
    float dot;
    float angle;

    dot = DotXZ(&matrix->forward, direction);
    if (__builtin_fabsf(dot) < 0.0001f || __builtin_fabsf(dot) > 1.0f) {
        return;
    }
    angle = acosf(dot) * rollScale;
    if (GU_IsPointToLeft__H2Z4VEC4Z4VEC4_PCX01PCX11_b(&matrix->forward, direction)) {
        angle = -angle;
    }
    GU_AccelDescelFrameCorrect__FP4VEC3T0RC4VEC3RC12SpringParams(&matrix->forward, turnSpeed, direction, spring);
    Normalize(&matrix->forward);
    CrossUp(&matrix->right, &G_UpVector, &matrix->forward);
    Normalize(&matrix->right);
    Cross(&matrix->up, &matrix->forward, &matrix->right);
    GU_AccelDescelFrameCorrect__FPffT0fff(roll, angle, rollSpeed, spring->acceleration, spring->deceleration,
        spring->maxSpeed);
    VEC_RotateVec3AroundAxis__FP4VEC3PC4VEC3T0f(&matrix->up, &matrix->up, &matrix->forward, *roll);
    Cross(&matrix->right, &matrix->up, &matrix->forward);
}
