/* GU_RotateSafe__FP7MATRIX4P4VEC3RC4VEC4RC12SpringParamsT2 -- 868 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns a matrix towards a direction with a spring and rebuilds its right and up
 * rows from the given up vector. A direction behind it is replaced by its part at
 * right angles to the forward row, or by the right row.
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
extern void GU_AccelDescelFrameCorrect__FP4VEC3T0RC4VEC3RC12SpringParams(VEC3 *value, VEC3 *speed,
    const VEC3 *target, const SpringParams *spring);

static __inline__ float LengthSquared(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ float Dot(const VEC4 *a, const VEC4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Cross(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ unsigned char TryNormalize(VEC3 *v)
{
    float d = LengthSquared(v);
    float s;

    if (d < 9.53674316e-07f)
        return 0;
    d = sqrtf(d);
    s = 1.0f / d;
    v->x = s * v->x;
    v->y = s * v->y;
    v->z = s * v->z;
    return 1;
}

static __inline__ void Normalize(VEC3 *v)
{
    float s = 1.0f / sqrtf(LengthSquared(v));

    v->x = s * v->x;
    v->y = s * v->y;
    v->z = s * v->z;
}

static __inline__ void SetLength(VEC3 *v, float length)
{
    float d = LengthSquared(v);

    if (!(d < 9.53674316e-07f)) {
        float s;

        d = sqrtf(d);
        s = length / d;
        v->x = v->x * s;
        v->y = v->y * s;
        v->z = v->z * s;
    }
}

void GU_RotateSafe__FP7MATRIX4P4VEC3RC4VEC4RC12SpringParamsT2(MATRIX4 *m, VEC3 *speed,
    const VEC4 *dir, const SpringParams *spring, const VEC4 *up)
{
    float dot = Dot(&m->forward, dir);

    if (dot < 0.0f) {
        VEC3 side;

        AddScaled(&side, (const VEC3 *)dir, (const VEC3 *)&m->forward, -dot);
        if (!TryNormalize(&side))
            Copy(&side, (const VEC3 *)&m->right);
        GU_AccelDescelFrameCorrect__FP4VEC3T0RC4VEC3RC12SpringParams((VEC3 *)&m->forward, speed,
                                                                     &side, spring);
    } else {
        GU_AccelDescelFrameCorrect__FP4VEC3T0RC4VEC3RC12SpringParams((VEC3 *)&m->forward, speed,
                                                                     (const VEC3 *)dir, spring);
    }
    Normalize((VEC3 *)&m->forward);
    Cross(&m->right, up, &m->forward);
    m->right.w = 0.0f;
    SetLength((VEC3 *)&m->right, 1.0f);
    Cross(&m->up, &m->forward, &m->right);
    m->up.w = 0.0f;
}
