/* GU_TiltFlyingHumanoid__FP7MATRIX4PC4VEC3P4VEC3PC12SpringParams -- 560 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Leans the up axis of a matrix toward a direction with a spring, then rebuilds
 * the forward and right axes around it.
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

static __inline__ void Cross(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

void GU_TiltFlyingHumanoid__FP7MATRIX4PC4VEC3P4VEC3PC12SpringParams(MATRIX4 *matrix, const VEC3 *up, VEC3 *speed,
    const SpringParams *spring)
{
    GU_AccelDescelFrameCorrect__FP4VEC3T0RC4VEC3RC12SpringParams(&matrix->up, speed, up, spring);
    Normalize(&matrix->up);
    Cross(&matrix->forward, &matrix->right, &matrix->up);
    Normalize(&matrix->forward);
    Cross(&matrix->right, &matrix->up, &matrix->forward);
}
