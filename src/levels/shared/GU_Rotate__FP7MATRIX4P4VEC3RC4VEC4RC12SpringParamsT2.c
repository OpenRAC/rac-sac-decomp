/* GU_Rotate__FP7MATRIX4P4VEC3RC4VEC4RC12SpringParamsT2 -- 552 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the facing of a matrix toward a direction with a spring, then rebuilds
 * the other two axes around the given up vector.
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
extern void GU_AccelDescelFrameCorrect__FP4VEC3T0RC4VEC3RC12SpringParams(VEC4 *value, VEC3 *speed, const VEC4 *target,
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

void GU_Rotate__FP7MATRIX4P4VEC3RC4VEC4RC12SpringParamsT2(MATRIX4 *matrix, VEC3 *speed, const VEC4 *direction,
    const SpringParams *spring, const VEC4 *up)
{
    GU_AccelDescelFrameCorrect__FP4VEC3T0RC4VEC3RC12SpringParams(&matrix->forward, speed, direction, spring);
    Normalize(&matrix->forward);
    Cross(&matrix->right, up, &matrix->forward);
    matrix->right.w = 0.0f;
    Normalize(&matrix->right);
    Cross(&matrix->up, &matrix->forward, &matrix->right);
    matrix->up.w = 0.0f;
}
