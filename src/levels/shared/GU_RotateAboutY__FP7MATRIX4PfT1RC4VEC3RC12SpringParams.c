/* GU_RotateAboutY__FP7MATRIX4PfT1RC4VEC3RC12SpringParams -- 288 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns a matrix about the vertical axis towards a direction with a spring.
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

void GU_RotateAboutY__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(MATRIX4 *m, float *speedX,
    float *speedZ, const VEC3 *dir, const SpringParams *spring)
{
    GU_AccelDescelFrameCorrect__FPffT0fff(&m->forward.x, dir->x, speedX,
                                          spring->acceleration, spring->deceleration,
                                          spring->maxSpeed);
    m->forward.y = 0.0f;
    GU_AccelDescelFrameCorrect__FPffT0fff(&m->forward.z, dir->z, speedZ,
                                          spring->acceleration, spring->deceleration,
                                          spring->maxSpeed);
    NormalizeFlat(&m->forward);
    m->right.x = m->forward.z;
    m->right.y = 0.0f;
    m->right.z = -m->forward.x;
}
