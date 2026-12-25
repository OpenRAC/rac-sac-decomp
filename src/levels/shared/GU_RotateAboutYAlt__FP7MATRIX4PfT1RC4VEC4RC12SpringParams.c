/* GU_RotateAboutYAlt__FP7MATRIX4PfT1RC4VEC4RC12SpringParams -- 432 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns a matrix about the vertical axis towards a direction with a spring, or by a
 * fixed angle while the direction lies nearly behind it.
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
extern void VEC_RotateVec3AroundY__FP4VEC3PC4VEC3f(VEC3 *out, const VEC3 *v, float angle);

static __inline__ float Dot(const VEC4 *a, const VEC4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ int IsNear(float a, float b, float tolerance)
{
    return __builtin_fabsf(a - b) <= tolerance;
}

static __inline__ void NormalizeFlat(VEC4 *v)
{
    float d = v->x * v->x + v->z * v->z;

    if (!(d < 9.53674316e-07f)) {
        d = sqrtf(d);
        d = 1.0f / d;
        v->x = d * v->x;
        v->z = d * v->z;
    }
}

void GU_RotateAboutYAlt__FP7MATRIX4PfT1RC4VEC4RC12SpringParams(MATRIX4 *m, float *speedX,
    float *speedZ, const VEC4 *dir, const SpringParams *spring)
{
    float dot = Dot(&m->forward, dir);

    if (dot < -0.7f || (unsigned char)IsNear(dot, -0.7f, 0.01f)) {
        VEC_RotateVec3AroundY__FP4VEC3PC4VEC3f((VEC3 *)&m->forward, (const VEC3 *)&m->forward,
                                               0.251327425f);
    } else {
        GU_AccelDescelFrameCorrect__FPffT0fff(&m->forward.x, dir->x, speedX,
                                              spring->acceleration, spring->deceleration,
                                              spring->maxSpeed);
        m->forward.y = 0.0f;
        GU_AccelDescelFrameCorrect__FPffT0fff(&m->forward.z, dir->z, speedZ,
                                              spring->acceleration, spring->deceleration,
                                              spring->maxSpeed);
        NormalizeFlat(&m->forward);
    }
    m->right.x = m->forward.z;
    m->right.y = 0.0f;
    m->right.z = -m->forward.x;
}
