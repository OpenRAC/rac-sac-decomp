/* NavCollision_Rotate__FP12NavCollisionP7MATRIX4PC4VEC2PC12SpringParams -- 596 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Eases the local heading of the collision towards a direction and turns the matrix
 * to face it, keeping its up axis.
 */

typedef struct VEC2 {
    float x;
    float z;
} VEC2;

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

typedef struct MATRIX3 {
    VEC3 row[3];
} MATRIX3;

typedef struct SpringParams {
    float acceleration; /* 0x0 */
    float deceleration; /* 0x4 */
    float maxSpeed; /* 0x8 */
} SpringParams;

typedef struct NavCollision {
    MATRIX3 matrix; /* 0x00 */
    VEC2 direction; /* 0x24 */
    VEC2 velocity; /* 0x2C */
} NavCollision;

extern float sqrtf(float x);
extern void GU_AccelDescelFrameCorrect__FPffT0fff(float *value, float target, float *speed, float acceleration, float deceleration, float maxSpeed);
extern void VEC_MulMat3Vec2__FP4VEC3PC7MATRIX3PC4VEC2(VEC3 *out, const MATRIX3 *m, const VEC2 *v);

static __inline__ void Ease2(VEC2 *value, const VEC2 *target, VEC2 *velocity, const SpringParams *params)
{
    GU_AccelDescelFrameCorrect__FPffT0fff(&value->x, target->x, &velocity->x, params->acceleration, params->deceleration, params->maxSpeed);
    GU_AccelDescelFrameCorrect__FPffT0fff(&value->z, target->z, &velocity->z, params->acceleration, params->deceleration, params->maxSpeed);
}

static __inline__ void Normalize2(VEC2 *v)
{
    float scale;

    scale = v->x * v->x + v->z * v->z;
    if (scale < 9.5367431640625e-07f) {
        return;
    }
    scale = 1.0f / sqrtf(scale);
    v->x = scale * v->x;
    v->z = scale * v->z;
}

static __inline__ void Cross(VEC4 *out, const VEC4 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC4 *v)
{
    float len2;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 9.5367431640625e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

void NavCollision_Rotate__FP12NavCollisionP7MATRIX4PC4VEC2PC12SpringParams(NavCollision *self, MATRIX4 *matrix, const VEC2 *target, const SpringParams *params)
{
    VEC3 forward;

    Ease2(&self->direction, target, &self->velocity, params);
    Normalize2(&self->direction);
    VEC_MulMat3Vec2__FP4VEC3PC7MATRIX3PC4VEC2(&forward, &self->matrix, &self->direction);
    Cross(&matrix->right, &matrix->up, &forward);
    Normalize(&matrix->right);
    Cross(&matrix->forward, &matrix->right, (const VEC3 *)&matrix->up);
}
