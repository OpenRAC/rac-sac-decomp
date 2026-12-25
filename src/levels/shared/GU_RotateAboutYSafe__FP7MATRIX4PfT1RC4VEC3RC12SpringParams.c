/* GU_RotateAboutYSafe__FP7MATRIX4PfT1RC4VEC3RC12SpringParams -- 580 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns a matrix about the vertical axis towards a direction with a spring. A
 * direction behind it is replaced by its part at right angles to the forward row,
 * or by a quarter turn.
 */

typedef struct VEC2 {
    float x;
    float y;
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
    VEC4 right;    /* 0x00 */
    VEC4 up;       /* 0x10 */
    VEC4 forward;  /* 0x20 */
    VEC4 pos;      /* 0x30 */
} MATRIX4;

typedef struct SpringParams {
    float acceleration;  /* 0x00 */
    float deceleration;  /* 0x04 */
    float maxSpeed;      /* 0x08 */
} SpringParams;

extern float sqrtf(float x);
extern void GU_AccelDescelFrameCorrect__FPffT0fff(float *value, float target, float *speed,
                                                  float acceleration, float deceleration,
                                                  float maxSpeed);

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

static __inline__ void NormalizeFlat(VEC4 *v)
{
    float s = 1.0f / sqrtf(v->x * v->x + v->z * v->z);

    v->x = s * v->x;
    v->z = s * v->z;
}

static __inline__ float DotFlat(const VEC4 *a, const VEC3 *b)
{
    return a->x * b->x + a->z * b->z;
}

static __inline__ void QuarterTurn(VEC2 *out, const VEC4 *v)
{
    out->x = -v->z;
    out->y = v->x;
}

void GU_RotateAboutYSafe__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(MATRIX4 *m, float *speedX,
    float *speedZ, const VEC3 *dir, const SpringParams *spring)
{
    VEC4 *forward = &m->forward;
    float dot = DotFlat(forward, dir);

    if (dot < 0.0f) {
        VEC2 side;
        float back = -dot;

        side.x = dir->x + forward->x * back;
        side.y = dir->z + forward->z * back;
        if (!TryNormalize(&side))
            QuarterTurn(&side, forward);
        GU_AccelDescelFrameCorrect__FPffT0fff(&m->forward.x, side.x, speedX,
                                              spring->acceleration, spring->deceleration,
                                              spring->maxSpeed);
        m->forward.y = 0.0f;
        GU_AccelDescelFrameCorrect__FPffT0fff(&m->forward.z, side.y, speedZ,
                                              spring->acceleration, spring->deceleration,
                                              spring->maxSpeed);
    } else {
        GU_AccelDescelFrameCorrect__FPffT0fff(&m->forward.x, dir->x, speedX,
                                              spring->acceleration, spring->deceleration,
                                              spring->maxSpeed);
        m->forward.y = 0.0f;
        GU_AccelDescelFrameCorrect__FPffT0fff(&m->forward.z, dir->z, speedZ,
                                              spring->acceleration, spring->deceleration,
                                              spring->maxSpeed);
    }
    NormalizeFlat(forward);
    m->right.x = m->forward.z;
    m->right.y = 0.0f;
    m->right.z = -m->forward.x;
}
