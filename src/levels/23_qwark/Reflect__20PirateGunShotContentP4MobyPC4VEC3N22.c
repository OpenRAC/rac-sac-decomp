/* Reflect__20PirateGunShotContentP4MobyPC4VEC3N22 -- 624 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns a pirate gun shot back the way it came, with a small random spread,
 * and rebuilds its matrix around the new direction. The content object and
 * the three vectors of the call are not used. The w components
 * of the right and forward rows are written twice.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                         /* 0x00 */
    VEC4 up;                            /* 0x10 */
    VEC4 forward;                       /* 0x20 */
    VEC4 pos;                           /* 0x30 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                     /* 0x00 */
} Moby;

struct PirateGunShotContent;

extern int rand(void);
extern float sqrtf(float x);
extern void VEC_RotateVec3AroundAxis__FP4VEC3PC4VEC3T0f(VEC3 *out, const VEC3 *v, VEC3 *axis, float angle);

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return low + (float)rand() * (1.0f / 2147483648.0f) * range;
}

static __inline__ void Negate(VEC4 *out, const VEC4 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

static __inline__ void AddScaled(VEC4 *out, const VEC3 *v, float scale)
{
    out->x += v->x * scale;
    out->y += v->y * scale;
    out->z += v->z * scale;
}

static __inline__ void CopyVec4(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void Cross(VEC4 *out, const VEC4 *a, const VEC4 *b)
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

static __inline__ void BuildBasis(MATRIX4 *m, const VEC4 *up)
{
    Cross(&m->right, up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, &m->forward, &m->right);
}

static __inline__ void SetAffine(MATRIX4 *m)
{
    m->right.w = 0.0f;
    m->up.w = 0.0f;
    m->forward.w = 0.0f;
    m->pos.w = 1.0f;
}

void Reflect__20PirateGunShotContentP4MobyPC4VEC3N22(struct PirateGunShotContent *self, Moby *moby,
    const VEC3 *point, const VEC3 *normal, const VEC3 *direction)
{
    VEC4 forward;
    VEC3 spread;
    float angle;

    forward.w = 0.0f;
    Negate(&forward, &moby->matrix.forward);
    angle = RandomRange(-3.14159265f, 3.14159265f);
    VEC_RotateVec3AroundAxis__FP4VEC3PC4VEC3T0f(&spread, (const VEC3 *)&moby->matrix.up,
        (VEC3 *)&moby->matrix.forward, angle);
    AddScaled(&forward, &spread, 0.1f);
    CopyVec4(&moby->matrix.forward, &forward);
    BuildBasis(&moby->matrix, &moby->matrix.up);
    SetAffine(&moby->matrix);
}
