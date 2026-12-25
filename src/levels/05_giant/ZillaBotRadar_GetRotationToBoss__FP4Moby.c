/* ZillaBotRadar_GetRotationToBoss__FP4Moby -- 344 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the signed angle by which the radar must turn to face the boss.
 * The clamped cosine is also written back to memory, where nothing reads it again.
 */

typedef struct VEC2 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
} VEC2;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
} Moby;

extern float sqrtf(float x);
extern float acosf(float x);
extern Moby *ZillaBot_GetInstance__Fv(void);
extern int GU_IsPointToLeft__H2Z4VEC4Z4VEC2_PCX01PCX11_b(const VEC4 *forward, const VEC2 *point);

/* Scales a vector to a new length. */
static __inline__ void SetLength(VEC2 *v, float length)
{
    float scale = v->x * v->x + v->y * v->y;

    if (scale < 9.5367431640625e-07f)
        return;
    scale = length / sqrtf(scale);
    v->x = scale * v->x;
    v->y = scale * v->y;
}

static __inline__ float DotXZ(const VEC4 *a, const VEC2 *b)
{
    return a->x * b->x + a->z * b->y;
}

static __inline__ const float *Clamp(const float *v, const float *lo, const float *hi)
{
    return *v < *lo ? lo : *hi < *v ? hi : v;
}

/* Arc cosine of a value that rounding may have moved past one. */
static __inline__ float SafeAcos(float v)
{
    float lo = -1.0f;
    float hi = 1.0f;

    v = *Clamp(&v, &lo, &hi);
    return acosf(v);
}

float ZillaBotRadar_GetRotationToBoss__FP4Moby(Moby *self)
{
    Moby *boss = ZillaBot_GetInstance__Fv();
    VEC2 direction;
    float angle;

    direction.x = boss->matrix.pos.x - self->matrix.pos.x;
    direction.y = boss->matrix.pos.z - self->matrix.pos.z;
    SetLength(&direction, 1.0f);
    angle = SafeAcos(DotXZ(&self->matrix.forward, &direction));
    if (!GU_IsPointToLeft__H2Z4VEC4Z4VEC2_PCX01PCX11_b(&self->matrix.forward, &direction)) {
        angle = -angle;
    }
    return angle;
}
